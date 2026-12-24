// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#include "library_model.h"
#include "cover_store.h"
#include "platform/android_storage.h"
#include "settings/settings_manager.h"
extern "C"
{
#include "media.h"
#include "validate.h"
}
#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QHash>
#include <QMutex>
#include <QPointer>
#include <QSet>
#include <QThreadPool>
#include <algorithm>
#include <functional>
#include <utility>

namespace
{
/* What a scan needs from the settings, copied so the worker never touches them. */
struct ScanParams
{
	QVector<Console> consoles;
	QHash<int, QStringList> folders;
	bool recursive	  = false;
	bool onlyKnown	  = true;
	bool binNextToCue = false;
};

struct ScanResult
{
	QVector<GameEntry> found;
	QVector<GameEntry> archives; /* checked last: one that has to be unpacked takes seconds */
};

/* One answer per file and version of it, for the whole session. Disc images are
 * the slow part, and the four tabs look at the same folders. The lock is held
 * while a file is hashed, so a second tab asking about the same file waits and
 * then finds the answer instead of hashing it again. */
QMutex s_hashLock;
QHash<QString, bool> s_listed;

bool IsListed(Console console, const QFileInfo& info)
{
	const QString key = QString::number(console) + '|' + info.absoluteFilePath() + '|' + QString::number(info.size()) +
						'|' + QString::number(info.lastModified().toMSecsSinceEpoch());
	const QMutexLocker guard(&s_hashLock);
	const auto it = s_listed.constFind(key);

	if (it != s_listed.constEnd())
		return (it.value());

	Media_UseScanFolder(true);
	const bool listed = Validate_GameCrc(console, info.absoluteFilePath().toUtf8().constData()) == VALIDATE_OK;
	Media_UseScanFolder(false);

	s_listed.insert(key, listed);
	return (listed);
}

/* V.Smile Baby cartridges are often kept among the V.Smile ones: such a file is shown as what it is. */
bool Recognise(GameEntry& entry, const QFileInfo& info)
{
	if (IsListed(entry.console, info))
		return (true);
	if (entry.console != CONSOLE_VSMILE || !IsListed(CONSOLE_VSMILEBABY, info))
		return (false);
	entry.console = CONSOLE_VSMILEBABY;
	return (true);
}

bool IsArchive(const QFileInfo& info)
{
	return (Media_IsArchive(info.absoluteFilePath().toUtf8().constData()));
}

QString TitleOf(const QFileInfo& info)
{
	QString title = info.completeBaseName();

	if (title.endsWith(".tar", Qt::CaseInsensitive)) /* Game.tar.gz */
		title.chop(4);
	return (title);
}

/* V.Smile family ROMs are flat cartridge dumps; V.Flash "ROMs" are CD images.
 * Both use .bin, which is why each console has a folder of its own instead of
 * the extension deciding. */
void ScanFolders(Console console, const ScanParams& params, const std::atomic_bool& cancel, ScanResult& out,
				 QSet<QString>& seen, const std::function<void(int)>& tick)
{
	/* What the console can start (.bin .rom .vsm / .cue .bin .iso .chd), also
	 * when it sits inside an archive. */
	QStringList filters = QString::fromUtf8(Media_GameExtensions(console)).split(' ', Qt::SkipEmptyParts);

	filters += QString::fromUtf8(Media_ArchiveExtensions()).split(' ', Qt::SkipEmptyParts);

	/* Only a game whose CRC-32 is in the embedded No-Intro / Redump lists is shown. V.Smile
	 * Baby is exempt: its list is incomplete (no No-Intro set exists), so filtering would
	 * hide real cartridges. */
	const bool check = params.onlyKnown && console != CONSOLE_VSMILEBABY;
	QVector<GameEntry> mine;

	for (const QString& folder : params.folders.value(console))
	{
		if (AndroidStorage::IsContent(folder))
		{
			/* A folder the program cannot see as a path (an external drive on Android) is listed through the
			 * system. Its files are not hashed here: that needs them copied, so every one of them is listed and
			 * the file is copied when the game is started. */
			QStringList suffixes;

			for (const QString& pattern : filters)
				suffixes << (pattern.startsWith(QLatin1String("*.")) ? pattern.mid(2) : pattern).toLower();

			const QList<AndroidStorage::Document> documents =
				AndroidStorage::ListTree(folder, params.recursive, suffixes, [&cancel]() { return (bool)cancel; });

			for (const AndroidStorage::Document& document : documents)
			{
				if (cancel)
					break;
				if (seen.contains(document.uri))
					continue;
				seen.insert(document.uri);

				GameEntry entry;

				entry.fileTitle = TitleOf(QFileInfo(document.name));
				entry.title		= entry.fileTitle;
				entry.fileName	= document.name;
				entry.filePath	= document.uri;
				entry.console	= console;
				entry.sizeBytes = document.size;
				mine.append(entry);
				tick(0);
			}
			continue;
		}
		if (!QDir(folder).exists())
			continue;

		QDirIterator it(folder, filters, QDir::Files,
						params.recursive ? QDirIterator::Subdirectories : QDirIterator::NoIteratorFlags);

		while (it.hasNext() && !cancel)
		{
			const QFileInfo info(it.next());
			const QString canonical = info.canonicalFilePath();

			if (seen.contains(canonical))
				continue;
			seen.insert(canonical);

			GameEntry entry;

			entry.fileTitle = TitleOf(info);
			entry.title		= entry.fileTitle;
			entry.fileName	= info.fileName();
			entry.filePath	= info.absoluteFilePath();
			entry.console	= console;
			entry.sizeBytes = info.size();
			if (check && IsArchive(info))
			{
				out.archives.append(entry);
				continue;
			}
			if (check && !Recognise(entry, info))
			{
				tick(0);
				continue;
			}
			mine.append(entry);
			tick(0);
		}
	}
	/* A V.Flash disc is a .cue sheet plus its .bin: list the .cue only, unless the
	 * setting asks for the .bin files as well. */
	if (console == CONSOLE_VFLASH && !params.binNextToCue)
	{
		/* the name of a disc without its extension, in the folder it is in */
		auto discKey = [](const GameEntry& e)
		{
			if (AndroidStorage::IsContent(e.filePath))
				return (e.filePath.left(e.filePath.lastIndexOf(QLatin1Char('.'))).toLower());
			const QFileInfo info(e.filePath);

			return (info.dir().absoluteFilePath(info.completeBaseName()).toLower());
		};
		QSet<QString> cues;

		for (const GameEntry& e : mine)
			if (e.fileName.endsWith(".cue", Qt::CaseInsensitive))
				cues.insert(discKey(e));
		mine.erase(std::remove_if(mine.begin(), mine.end(),
								  [&](const GameEntry& e)
								  { return (e.fileName.endsWith(".bin", Qt::CaseInsensitive) && cues.contains(discKey(e))); }),
				   mine.end());
	}
	out.found += mine;
}

bool TitleLess(const GameEntry& a, const GameEntry& b)
{
	return (a.title.compare(b.title, Qt::CaseInsensitive) < 0);
}
} // namespace

LibraryModel::LibraryModel(Console console, QObject* parent) : QAbstractListModel(parent), m_console(console)
{
	Rescan();
}

LibraryModel::~LibraryModel()
{
	if (m_cancel)
		*m_cancel = true;
}

int LibraryModel::rowCount(const QModelIndex& parent) const
{
	return (parent.isValid() ? 0 : m_entries.size());
}

QVariant LibraryModel::data(const QModelIndex& index, int role) const
{
	if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size())
		return (QVariant());

	const GameEntry& entry = m_entries.at(index.row());

	switch (role)
	{
		case Qt::DisplayRole:
			return (entry.title);
		case Qt::ToolTipRole:
			return (entry.filePath);
		case ConsoleRole:
			return (static_cast<int>(entry.console));
		case PathRole:
			return (entry.filePath);
		case SizeRole:
			return (entry.sizeBytes);
		case FileNameRole:
			return (entry.fileName);
		case CoverRole:
			return (CoverStore::Instance().Cover(entry, CoverStore::Square));
		default:
			return (QVariant());
	}
}

const GameEntry& LibraryModel::EntryAt(int row) const
{
	static GameEntry empty;

	return (row < 0 || row >= m_entries.size() ? empty : m_entries.at(row));
}

QString LibraryModel::FolderSummary() const
{
	if (m_console != CONSOLE_NONE)
		return (SettingsManager::Instance().RomFolders(m_console).join("\n"));

	QStringList folders;

	for (Console c : {CONSOLE_VSMILE, CONSOLE_VSMILEBABY, CONSOLE_VFLASH})
		folders << SettingsManager::Instance().RomFolders(c);
	return (folders.join("\n"));
}

void LibraryModel::Rescan()
{
	const SettingsManager& settings = SettingsManager::Instance();
	ScanParams params;

	if (m_cancel)
		*m_cancel = true; /* the scan in flight is out of date */
	m_cancel = std::make_shared<std::atomic_bool>(false);
	++m_generation;
	CoverStore::Instance().ForgetFiles();
	m_onlyKnown = !settings.ShowAllGames();
	m_done		= 0;
	m_total		= 0;
	m_scanning	= true;

	if (m_console == CONSOLE_NONE)
		params.consoles = {CONSOLE_VSMILE, CONSOLE_VSMILEBABY, CONSOLE_VFLASH};
	else
		params.consoles = {m_console};
	for (Console c : params.consoles)
		params.folders.insert(static_cast<int>(c), settings.RomFolders(c));
	params.recursive	= settings.RecursiveScan();
	params.onlyKnown	= m_onlyKnown;
	params.binNextToCue = settings.ShowBinNextToCue();
	emit ScanStateChanged();

	const quint64 generation							= m_generation;
	const std::shared_ptr<std::atomic_bool> cancel		= m_cancel;
	const QPointer<LibraryModel> self(this);

	/* One at a time: the tabs look at the same folders, and a small PC has other things to do. */
	static QThreadPool* const pool = []()
	{
		QThreadPool* p = new QThreadPool(qApp);

		p->setMaxThreadCount(1);
		return (p);
	}();

	pool->start(
		[params, cancel, generation, self]()
		{
			ScanResult result;
			QSet<QString> seen; /* folders may overlap (one root for everything): a file is listed once */
			QElapsedTimer clock;
			int done = 0;

			clock.start();
			/* Progress is reported as files looked at; the total is not known before the folders are
			 * walked, so it counts up and the label only says how far it got. */
			auto tick = [&](int)
			{
				++done;
				if (clock.elapsed() < 150)
					return;
				clock.restart();
				QMetaObject::invokeMethod(qApp, [self, generation, done]()
										  {
											  if (self)
												  self->Progress(generation, done, 0);
										  },
										  Qt::QueuedConnection);
			};

			for (Console c : params.consoles)
			{
				if (*cancel)
					return;
				ScanFolders(c, params, *cancel, result, seen, tick);
			}
			if (*cancel)
				return;

			/* The list is shown once, complete, unless some archives take long: those are added one by one. */
			auto show = [&](bool last)
			{
				QMetaObject::invokeMethod(qApp, [self, generation, found = result.found, last]()
										  {
											  if (self)
												  self->Finish(generation, found, last);
										  },
										  Qt::QueuedConnection);
			};
			QElapsedTimer waited;
			bool shown = false;

			waited.start();
			for (GameEntry entry : std::as_const(result.archives))
			{
				if (*cancel)
					return;
				if (!shown && waited.elapsed() > 300)
				{
					show(false);
					shown = true;
				}

				const bool listed = Recognise(entry, QFileInfo(entry.filePath));

				if (listed && !shown)
					result.found.append(entry);
				else if (listed)
					QMetaObject::invokeMethod(qApp, [self, generation, entry]()
											  {
												  if (self && generation == self->m_generation)
													  self->Insert(entry);
											  },
											  Qt::QueuedConnection);
				tick(0);
			}
			if (!shown)
				show(true);
			else
				QMetaObject::invokeMethod(qApp, [self, generation]()
										  {
											  if (self)
												  self->Done(generation);
										  },
										  Qt::QueuedConnection);
		});
}

void LibraryModel::Progress(quint64 generation, int done, int total)
{
	if (generation != m_generation)
		return;
	m_done	= done;
	m_total = total;
	emit ScanStateChanged();
}

void LibraryModel::Finish(quint64 generation, const QVector<GameEntry>& found, bool last)
{
	if (generation != m_generation)
		return;
	QVector<GameEntry> entries;
	QSet<QString> paths;

	/* The same file may come from two consoles' folders (one root for everything). */
	for (GameEntry e : found)
	{
		if (paths.contains(e.filePath))
			continue;
		paths.insert(e.filePath);
		ApplyTitle(e);
		entries.append(e);
	}
	std::sort(entries.begin(), entries.end(), TitleLess);
	beginResetModel();
	m_entries = entries;
	endResetModel();
	m_scanning = !last;
	emit ScanStateChanged();
}

void LibraryModel::Done(quint64 generation)
{
	if (generation != m_generation)
		return;
	m_scanning = false;
	emit ScanStateChanged();
}

void LibraryModel::ApplyTitle(GameEntry& entry)
{
	const QString custom = SettingsManager::Instance().GameTitle(entry.filePath);

	if (!custom.isEmpty())
		entry.title = custom;
}

void LibraryModel::ReloadTitles()
{
	beginResetModel();
	for (GameEntry& e : m_entries)
	{
		e.title = e.fileTitle;
		ApplyTitle(e);
	}
	std::sort(m_entries.begin(), m_entries.end(), TitleLess);
	endResetModel();
}

void LibraryModel::Insert(GameEntry entry)
{
	ApplyTitle(entry);

	const auto where = std::upper_bound(m_entries.begin(), m_entries.end(), entry, TitleLess);
	const int row	 = static_cast<int>(where - m_entries.begin());

	/* The same file may come from two consoles' folders (one root for everything). */
	for (const GameEntry& e : std::as_const(m_entries))
		if (e.filePath == entry.filePath)
			return;
	beginInsertRows(QModelIndex(), row, row);
	m_entries.insert(row, entry);
	endInsertRows();
}
