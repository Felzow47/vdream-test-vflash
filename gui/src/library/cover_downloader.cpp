// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#include "cover_downloader.h"
#include "settings/settings_manager.h"
#include <QBuffer>
#include <QImageReader>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLinearGradient>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QSettings>
#include <QThreadPool>

namespace
{
constexpr qint64 kMaxDownload = 16 * 1024 * 1024;
constexpr int kLongSide		  = 640;
const char* const kBoxIndex	  = "https://api.github.com/repos/libretro-thumbnails/VTech_-_V.Smile/git/trees/master?recursive=1";
const char* const kBoxFolder  = "https://raw.githubusercontent.com/libretro-thumbnails/VTech_-_V.Smile/master/";
const char* const kScanFolder = "https://archive.org/download/VTechVFlashManuals_201710/";

/* A word of the title in each language, the V.Flash disc (USA, UK) and the V.Smile Pro disc (the rest of
 * Europe; only the German ones were scanned). */
const struct
{
	const char* words;
	const char* flash;
	const char* pro;
} kScans[] = {
	{"bratz", "Bratz.jpg", ""},
	{"cars", "Cars.jpg", "Cars-AufDerberholspurgermany.jpg"},
	{"incredibles|increibles|indestructibles|unglaublichen", "", "DieUnglaublichen-InUnglaublicherMissiongermany.jpg"},
	{"disney princess|disney princesses", "DisneyPrincess.jpg", "DisneyPrincess-DasZauberhafteMrchen-abenteuergermany.jpg"},
	{"multisports|defis sports", "", "Multisportsgermany.jpg"},
	{"scooby", "ScoobyDoo.jpg", ""},
	{"shrek", "ShrekTheThird.jpg", "ShrekDerDritte-DieSucheNachArthusgermany.jpg"},
	{"spider", "Spider-Man.jpg", "Spider-man-AngriffDerSuper-schurkengermany.jpg"},
	{"spongebob|bob l'eponge|bob esponja", "SpongebobSquarepants.jpg", "SpongebobSchwammkopfEinSchwammVollerIdeen.jpg"},
	{"wacky race|dingo rallye|vainas fritas|huepf", "WhackyRaceOnJumpinBeanIsland.jpg",
	 "DasVerrckteRennenDerHpf-bohnenInselgermany.jpg"},
};

/* "Up (Europe) (Rev 1)" -> "up": what the versions of a game have in common. */
QString Plain(QString title)
{
	static const QRegularExpression groups("\\([^)]*\\)|\\[[^\\]]*\\]"), others("[^a-z0-9]");

	return (title.remove(groups).normalized(QString::NormalizationForm_D).toLower().remove(others));
}

QString Region(const QString& title)
{
	return (title.section('(', 1, 1).section(')', 0, 0));
}

/* The picture as the library shows it: as it is when it nearly has the shape of the box, whole on a plain
 * background otherwise (the library crops what does not fit). */
QImage Compose(const QImage& picture, bool disc, CoverStore::Shape shape)
{
	const QSize box(shape == CoverStore::Square ? kLongSide : kLongSide * 10 / 14, kLongSide);
	const double stretch = (double)picture.width() / picture.height() * box.height() / box.width();

	if (!disc && stretch > 0.85 && stretch < 1.18)
		return (picture.scaled(box, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));

	QImage out(box, QImage::Format_RGB32);
	QPainter painter(&out);
	QLinearGradient back(0, 0, box.width(), box.height());
	const int margin = disc ? 24 : 0;
	const QSize size = picture.size().scaled(box - QSize(margin, margin), Qt::KeepAspectRatio);
	const QRect place(QPoint((box.width() - size.width()) / 2, (box.height() - size.height()) / 2), size);

	back.setColorAt(0, QColor(30, 92, 160));
	back.setColorAt(1, QColor(16, 44, 88));
	painter.fillRect(out.rect(), back);
	painter.setRenderHint(QPainter::Antialiasing);
	if (disc)
	{
		QPainterPath edge;

		edge.addEllipse(QRectF(place).adjusted(4, 4, -4, -4)); /* the white of the scanner around it */
		painter.setClipPath(edge);
	}
	painter.drawImage(place, picture.scaled(size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
	return (out);
}

QString LookedUpFile()
{
	return (CoverStore::Folder(CoverStore::Vertical) + "/../looked_up.ini");
}
} // namespace

CoverDownloader& CoverDownloader::Instance()
{
	static CoverDownloader* instance = new CoverDownloader(); /* never destroyed: a worker may still answer */
	return (*instance);
}

CoverDownloader::CoverDownloader() : m_net(new QNetworkAccessManager(this))
{
}

QString CoverDownloader::DiscScan(const QString& title)
{
	const QString name = title.toLower();
	const bool flash   = name.contains("(usa") || name.contains("(uk");

	for (const auto& scan : kScans)
		for (const QString& word : QString(scan.words).split('|'))
			if (name.contains(word))
			{
				const QString first = flash ? scan.flash : scan.pro;

				return (first.isEmpty() ? QString(flash ? scan.pro : scan.flash) : first);
			}
	return (QString());
}

QString CoverDownloader::BestMatch(const QString& title, const QStringList& names)
{
	const QString plain = Plain(title);
	QString best;
	int bestScore = 0;

	for (const QString& name : names)
	{
		const QString other = name.section('/', -1).chopped(4); /* ".png" */
		int score			= 1;

		if (plain.isEmpty() || Plain(other) != plain)
			continue;
		if (other == title)
			score = 3;
		else if (Region(other) == Region(title))
			score = 2;
		if (score > bestScore)
		{
			bestScore = score;
			best	  = name;
		}
	}
	return (best);
}

void CoverDownloader::Request(const QVector<GameEntry>& games)
{
	const CoverStore& store = CoverStore::Instance();
	const QSettings lookedUp(LookedUpFile(), QSettings::IniFormat);

	for (const GameEntry& game : games)
	{
		if (game.console == CONSOLE_VSMILEBABY || m_asked.contains(game.filePath))
			continue;
		if (lookedUp.contains(CoverStore::GameKey(game)))
			continue;
		if (!store.FindFile(game, CoverStore::Vertical).isEmpty() && !store.FindFile(game, CoverStore::Square).isEmpty())
			continue;
		m_asked.insert(game.filePath);
		m_queue.enqueue(game);
	}
	if (!m_busy)
		Next();
}

void CoverDownloader::Stop()
{
	m_queue.clear();
	m_asked.clear();
	for (QNetworkReply* reply : m_net->findChildren<QNetworkReply*>())
		reply->abort();
}

void CoverDownloader::Next()
{
	m_busy = !m_queue.isEmpty();
	if (!m_busy)
	{
		m_fetched.clear();
		return;
	}
	if (m_queue.head().console == CONSOLE_VSMILE && m_boxes.isEmpty())
	{
		FetchIndex();
		return;
	}

	const GameEntry game = m_queue.dequeue();
	const bool disc		 = game.console == CONSOLE_VFLASH;
	const QString file	 = disc ? DiscScan(game.fileTitle) : BestMatch(game.fileTitle, m_boxes);

	if (file.isEmpty())
	{
		MarkLookedUp(game);
		QMetaObject::invokeMethod(this, &CoverDownloader::Next, Qt::QueuedConnection);
		return;
	}
	FetchPicture(game, QUrl(disc ? kScanFolder : kBoxFolder).resolved(QUrl(QString::fromLatin1(QUrl::toPercentEncoding(file, "/")))));
}

/* `missing`: the server answered that there is no such file, which is worth remembering. */
void CoverDownloader::Fetch(const QUrl& url, const std::function<void(const QByteArray& data, bool missing)>& done)
{
	QNetworkRequest request(url);

	request.setHeader(QNetworkRequest::UserAgentHeader, "VDream Reborn");
	request.setTransferTimeout(30000);

	QNetworkReply* reply = m_net->get(request);

	connect(reply, &QNetworkReply::downloadProgress, reply,
			[reply](qint64 got, qint64)
			{
				if (got > kMaxDownload)
					reply->abort();
			});
	connect(reply, &QNetworkReply::finished, this,
			[reply, done]()
			{
				const bool ok = reply->error() == QNetworkReply::NoError;

				reply->deleteLater();
				done(ok ? reply->readAll() : QByteArray(), reply->error() == QNetworkReply::ContentNotFoundError);
			});
}

void CoverDownloader::FetchIndex()
{
	Fetch(QUrl(kBoxIndex),
		  [this](const QByteArray& data, bool)
		  {
			  for (const QJsonValue& entry : QJsonDocument::fromJson(data).object().value("tree").toArray())
			  {
				  const QString path = entry.toObject().value("path").toString();

				  if (path.startsWith("Named_Boxarts/") && path.endsWith(".png"))
					  m_boxes << path;
			  }
			  if (m_boxes.isEmpty()) /* offline: the V.Smile games are tried again next time */
				  m_queue.removeIf([](const GameEntry& game) { return (game.console == CONSOLE_VSMILE); });
			  Next();
		  });
}

void CoverDownloader::FetchPicture(const GameEntry& game, const QUrl& url)
{
	if (m_fetched.contains(url))
	{
		Store(game, m_fetched.value(url));
		return;
	}
	Fetch(url,
		  [this, game, url](const QByteArray& data, bool missing)
		  {
			  if (data.isEmpty())
			  {
				  if (missing)
					  MarkLookedUp(game);
				  Next();
				  return;
			  }
			  m_fetched.insert(url, data);
			  Store(game, data);
		  });
}

/* Decoding and drawing take a while on a slow computer: only the result comes back to the window's thread. */
void CoverDownloader::Store(const GameEntry& game, const QByteArray& data)
{
	QThreadPool::globalInstance()->start(
		[this, game, data]()
		{
			QBuffer buffer;

			buffer.setData(data);
			buffer.open(QIODevice::ReadOnly);

			QImageReader reader(&buffer);
			const QSize size   = reader.size();
			const bool fits	   = size.isValid() && size.width() <= 8192 && size.height() <= 8192;
			const QImage image = fits ? reader.read() : QImage();
			QByteArray made[2]; /* PNG */

			for (int shape = 0; shape < 2 && !image.isNull(); shape++)
			{
				QBuffer out(&made[shape]);

				Compose(image, game.console == CONSOLE_VFLASH, (CoverStore::Shape)shape).save(&out, "PNG");
			}
			QMetaObject::invokeMethod(
				this,
				[this, game, vertical = made[CoverStore::Vertical], square = made[CoverStore::Square]]()
				{
					CoverStore& store = CoverStore::Instance();

					if (!SettingsManager::Instance().DownloadCovers()) /* turned off while it was being drawn */
					{
						Next();
						return;
					}
					/* checked again: the user may have set one meanwhile */
					if (!vertical.isEmpty() && store.FindFile(game, CoverStore::Vertical).isEmpty())
						store.SetCover(game, CoverStore::Vertical, vertical, nullptr);
					if (!square.isEmpty() && store.FindFile(game, CoverStore::Square).isEmpty())
						store.SetCover(game, CoverStore::Square, square, nullptr);
					if (vertical.isEmpty()) /* an error page instead of a picture: not kept, tried again next time */
						m_fetched.clear();
					else if (!store.FindFile(game, CoverStore::Vertical).isEmpty())
						MarkLookedUp(game);
					Next();
				},
				Qt::QueuedConnection);
		});
}

void CoverDownloader::MarkLookedUp(const GameEntry& game)
{
	QSettings(LookedUpFile(), QSettings::IniFormat).setValue(CoverStore::GameKey(game), true);
}
