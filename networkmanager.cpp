/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "networkmanager.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QBuffer>
#include <QTimer>

NetworkManager::NetworkManager(CacheManager *cache, QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_cache(cache) {
}

void NetworkManager::fetchEpisodes(int startId, int count) {
    for (int i = 0; i < count; ++i) {
        int id = startId + i;

        // Check cache first
        if (m_cache && m_cache->hasEpisode(id)) {
            QJsonObject cachedData = m_cache->getEpisode(id);
            Episode episode(cachedData);
            // Emit on next event loop to avoid blocking
            QTimer::singleShot(0, this, [this, episode]() {
                emit episodeFetched(episode);
            });
        } else {
            // Fetch from network
            QString url = QString("https://rickandmortyapi.com/api/episode/%1").arg(id);
            QNetworkRequest request(url);
            QNetworkReply *reply = m_networkManager->get(request);
            m_replyToId[reply] = id;
            connect(reply, &QNetworkReply::finished, this, &NetworkManager::onEpisodeReplyFinished);
        }
    }
}

void NetworkManager::fetchCharacter(int id) {
    // Check cache first
    if (m_cache && m_cache->hasCharacter(id)) {
        QJsonObject cachedData = m_cache->getCharacter(id);
        Character character(cachedData);
        // Emit on next event loop to avoid blocking
        QTimer::singleShot(0, this, [this, character]() {
            emit characterFetched(character);
        });
    } else {
        // Fetch from network
        QString url = QString("https://rickandmortyapi.com/api/character/%1").arg(id);
        QNetworkRequest request(url);
        QNetworkReply *reply = m_networkManager->get(request);
        m_replyToId[reply] = id;
        connect(reply, &QNetworkReply::finished, this, &NetworkManager::onCharacterReplyFinished);
    }
}

void NetworkManager::fetchCharacterImage(int id, const QString &url) {
    // Check cache first
    if (m_cache && m_cache->hasImage(url)) {
        QPixmap cachedImage = m_cache->getImage(url);
        // Emit on next event loop to avoid blocking
        QTimer::singleShot(0, this, [this, id, cachedImage]() {
            emit characterImageFetched(id, cachedImage);
        });
    } else {
        // Fetch from network
        QNetworkRequest request(url);
        QNetworkReply *reply = m_networkManager->get(request);
        m_replyToId[reply] = id;
        m_replyToUrl[reply] = url;
        connect(reply, &QNetworkReply::finished, this, &NetworkManager::onImageReplyFinished);
    }
}

void NetworkManager::onEpisodeReplyFinished() {
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    int id = m_replyToId.value(reply, -1);

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject()) {
            QJsonObject jsonObj = doc.object();
            Episode episode(jsonObj);

            // Cache the result
            if (m_cache && id > 0) {
                m_cache->cacheEpisode(id, jsonObj);
            }

            emit episodeFetched(episode);
        }
    } else {
        // Silently ignore 404s (end of episodes)
        if (reply->error() != QNetworkReply::ContentNotFoundError) {
            emit fetchError(reply->errorString());
        }
    }

    m_replyToId.remove(reply);
    reply->deleteLater();
}

void NetworkManager::onCharacterReplyFinished() {
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    int id = m_replyToId.value(reply, -1);

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject()) {
            QJsonObject jsonObj = doc.object();
            Character character(jsonObj);

            // Cache the result
            if (m_cache && id > 0) {
                m_cache->cacheCharacter(id, jsonObj);
            }

            emit characterFetched(character);
        }
    } else {
        emit fetchError(reply->errorString());
    }

    m_replyToId.remove(reply);
    reply->deleteLater();
}

void NetworkManager::onImageReplyFinished() {
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    int id = m_replyToId.value(reply, -1);
    QString url = m_replyToUrl.value(reply, QString());

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QPixmap pixmap;
        if (pixmap.loadFromData(data)) {
            // Cache the result
            if (m_cache && !url.isEmpty()) {
                m_cache->cacheImage(url, pixmap);
            }

            emit characterImageFetched(id, pixmap);
        }
    }

    m_replyToId.remove(reply);
    m_replyToUrl.remove(reply);
    reply->deleteLater();
}
