/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QMap>
#include "episode.h"
#include "character.h"
#include "cachemanager.h"

class NetworkManager : public QObject {
    Q_OBJECT

public:
    explicit NetworkManager(CacheManager *cache, QObject *parent = nullptr);
    void fetchEpisodes(int startId, int count);
    void fetchCharacter(int id);
    void fetchCharacterImage(int id, const QString &url);

signals:
    void episodeFetched(const Episode &episode);
    void characterFetched(const Character &character);
    void characterImageFetched(int id, const QPixmap &image);
    void fetchError(const QString &error);

private slots:
    void onEpisodeReplyFinished();
    void onCharacterReplyFinished();
    void onImageReplyFinished();

private:
    QNetworkAccessManager *m_networkManager;
    QMap<QNetworkReply*, int> m_replyToId;
    QMap<QNetworkReply*, QString> m_replyToUrl;
    CacheManager *m_cache;
};

#endif // NETWORKMANAGER_H
