/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef EPISODE_H
#define EPISODE_H

#include <QString>
#include <QStringList>
#include <QJsonObject>

class Episode {
public:
    Episode();
    Episode(const QJsonObject &json);

    int id() const { return m_id; }
    QString name() const { return m_name; }
    QString airDate() const { return m_airDate; }
    QString episode() const { return m_episode; }
    QStringList characterUrls() const { return m_characterUrls; }

    void setId(int id) { m_id = id; }
    void setName(const QString &name) { m_name = name; }
    void setAirDate(const QString &date) { m_airDate = date; }
    void setEpisode(const QString &episode) { m_episode = episode; }
    void setCharacterUrls(const QStringList &urls) { m_characterUrls = urls; }

private:
    int m_id;
    QString m_name;
    QString m_airDate;
    QString m_episode;
    QStringList m_characterUrls;
};

#endif // EPISODE_H
