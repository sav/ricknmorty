/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "episode.h"
#include <QJsonArray>

Episode::Episode()
    : m_id(0) {
}

Episode::Episode(const QJsonObject &json)
    : m_id(json["id"].toInt())
    , m_name(json["name"].toString())
    , m_airDate(json["air_date"].toString())
    , m_episode(json["episode"].toString()) {

    QJsonArray chars = json["characters"].toArray();
    for (const auto &charUrl : chars) {
        m_characterUrls.append(charUrl.toString());
    }
}
