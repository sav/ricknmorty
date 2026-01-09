/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef CACHEMANAGER_H
#define CACHEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QString>
#include <QPixmap>
#include <QJsonObject>

class CacheManager : public QObject {
    Q_OBJECT

public:
    explicit CacheManager(QObject *parent = nullptr);
    ~CacheManager();

    bool init();
    void clearCache();

    // Episode cache
    bool hasEpisode(int id) const;
    QJsonObject getEpisode(int id) const;
    void cacheEpisode(int id, const QJsonObject &data);

    // Character cache
    bool hasCharacter(int id) const;
    QJsonObject getCharacter(int id) const;
    void cacheCharacter(int id, const QJsonObject &data);

    // Image cache
    bool hasImage(const QString &url) const;
    QPixmap getImage(const QString &url) const;
    void cacheImage(const QString &url, const QPixmap &image);

private:
    QSqlDatabase m_db;
    QString m_dbPath;
};

#endif // CACHEMANAGER_H
