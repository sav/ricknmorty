/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "cachemanager.h"
#include <QBuffer>
#include <QDebug>
#include <QDir>
#include <QJsonDocument>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>

CacheManager::CacheManager(QObject *parent) : QObject(parent) {

    // Use app cache location
    QString cacheDir =
        QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir().mkpath(cacheDir);
    m_dbPath = cacheDir + "/ricknmorty_cache.db";
}

CacheManager::~CacheManager() {
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool CacheManager::init() {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(m_dbPath);

    if (!m_db.open()) {
        qWarning() << "Failed to open cache database:"
                   << m_db.lastError().text();
        return false;
    }

    QSqlQuery query(m_db);

    // Create episodes table
    if (!query.exec("CREATE TABLE IF NOT EXISTS episodes ("
                    "id INTEGER PRIMARY KEY, "
                    "data TEXT NOT NULL, "
                    "timestamp INTEGER NOT NULL"
                    ")")) {
        qWarning() << "Failed to create episodes table:"
                   << query.lastError().text();
        return false;
    }

    // Create characters table
    if (!query.exec("CREATE TABLE IF NOT EXISTS characters ("
                    "id INTEGER PRIMARY KEY, "
                    "data TEXT NOT NULL, "
                    "timestamp INTEGER NOT NULL"
                    ")")) {
        qWarning() << "Failed to create characters table:"
                   << query.lastError().text();
        return false;
    }

    // Create images table
    if (!query.exec("CREATE TABLE IF NOT EXISTS images ("
                    "url TEXT PRIMARY KEY, "
                    "data BLOB NOT NULL, "
                    "timestamp INTEGER NOT NULL"
                    ")")) {
        qWarning() << "Failed to create images table:"
                   << query.lastError().text();
        return false;
    }

    return true;
}

void CacheManager::clearCache() {
    QSqlQuery query(m_db);
    query.exec("DELETE FROM episodes");
    query.exec("DELETE FROM characters");
    query.exec("DELETE FROM images");
}

bool CacheManager::hasEpisode(int id) const {
    QSqlQuery query(m_db);
    query.prepare("SELECT COUNT(*) FROM episodes WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

QJsonObject CacheManager::getEpisode(int id) const {
    QSqlQuery query(m_db);
    query.prepare("SELECT data FROM episodes WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        QString jsonStr = query.value(0).toString();
        QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());
        return doc.object();
    }
    return QJsonObject();
}

void CacheManager::cacheEpisode(int id, const QJsonObject &data) {
    QSqlQuery query(m_db);
    query.prepare("INSERT OR REPLACE INTO episodes (id, data, timestamp) "
                  "VALUES (?, ?, ?)");
    query.addBindValue(id);
    query.addBindValue(
        QString(QJsonDocument(data).toJson(QJsonDocument::Compact)));
    query.addBindValue(QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qWarning() << "Failed to cache episode:" << query.lastError().text();
    }
}

bool CacheManager::hasCharacter(int id) const {
    QSqlQuery query(m_db);
    query.prepare("SELECT COUNT(*) FROM characters WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

QJsonObject CacheManager::getCharacter(int id) const {
    QSqlQuery query(m_db);
    query.prepare("SELECT data FROM characters WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        QString jsonStr = query.value(0).toString();
        QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());
        return doc.object();
    }
    return QJsonObject();
}

void CacheManager::cacheCharacter(int id, const QJsonObject &data) {
    QSqlQuery query(m_db);
    query.prepare("INSERT OR REPLACE INTO characters (id, data, timestamp) "
                  "VALUES (?, ?, ?)");
    query.addBindValue(id);
    query.addBindValue(
        QString(QJsonDocument(data).toJson(QJsonDocument::Compact)));
    query.addBindValue(QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qWarning() << "Failed to cache character:" << query.lastError().text();
    }
}

bool CacheManager::hasImage(const QString &url) const {
    QSqlQuery query(m_db);
    query.prepare("SELECT COUNT(*) FROM images WHERE url = ?");
    query.addBindValue(url);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

QPixmap CacheManager::getImage(const QString &url) const {
    QSqlQuery query(m_db);
    query.prepare("SELECT data FROM images WHERE url = ?");
    query.addBindValue(url);

    if (query.exec() && query.next()) {
        QByteArray data = query.value(0).toByteArray();
        QPixmap pixmap;
        pixmap.loadFromData(data);
        return pixmap;
    }
    return QPixmap();
}

void CacheManager::cacheImage(const QString &url, const QPixmap &image) {
    QByteArray data;
    QBuffer buffer(&data);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");

    QSqlQuery query(m_db);
    query.prepare("INSERT OR REPLACE INTO images (url, data, timestamp) VALUES "
                  "(?, ?, ?)");
    query.addBindValue(url);
    query.addBindValue(data);
    query.addBindValue(QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qWarning() << "Failed to cache image:" << query.lastError().text();
    }
}
