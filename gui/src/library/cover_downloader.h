// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#ifndef VDREAM_COVER_DOWNLOADER_H
#define VDREAM_COVER_DOWNLOADER_H

#include "cover_store.h"
#include "library_model.h"
#include <QByteArray>
#include <QHash>
#include <QObject>
#include <QQueue>
#include <QSet>
#include <QStringList>
#include <QUrl>
#include <functional>

class QNetworkAccessManager;

/*
 * Fills in the covers the library is missing, one game at a time and without holding the window.
 *
 * V.Smile box art comes from the libretro-thumbnails project. Nobody publishes the V.Flash boxes, so those
 * games get the scan of their disc kept by the Internet Archive. V.Smile Baby has no known source.
 *
 * Each game is looked up once (covers/looked_up.ini), so a cover the user removes does not come back; a
 * network error is not counted. Covers the user chose are never replaced.
 */
class CoverDownloader : public QObject
{
	Q_OBJECT

  public:
	static CoverDownloader& Instance();

	void Request(const QVector<GameEntry>& games);
	/* Drops what is waiting and the transfer under way; a later Request() starts over. */
	void Stop();

	/* The scan for a V.Flash game, or an empty string. */
	static QString DiscScan(const QString& title);
	/* The file of `names` that shows the game: the same version first, then the same region, then any. */
	static QString BestMatch(const QString& title, const QStringList& names);

  private:
	CoverDownloader();

	void Next();
	void Fetch(const QUrl& url, const std::function<void(const QByteArray& data, bool missing)>& done);
	void FetchIndex();
	void FetchPicture(const GameEntry& game, const QUrl& url);
	void Store(const GameEntry& game, const QByteArray& data);
	void MarkLookedUp(const GameEntry& game);

	QNetworkAccessManager* m_net = nullptr;
	QQueue<GameEntry> m_queue;
	QSet<QString> m_asked;	 /* paths queued this session */
	QStringList m_boxes;	 /* the V.Smile files, asked for once */
	QHash<QUrl, QByteArray> m_fetched; /* several versions of a game share a scan; emptied with the queue */
	bool m_busy = false;
};

#endif
