/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "character.h"

Character::Character()
    : m_id(0) {
}

Character::Character(const QJsonObject &json)
    : m_id(json["id"].toInt())
    , m_name(json["name"].toString())
    , m_status(json["status"].toString())
    , m_species(json["species"].toString())
    , m_type(json["type"].toString())
    , m_gender(json["gender"].toString())
    , m_imageUrl(json["image"].toString()) {

    QJsonObject origin = json["origin"].toObject();
    m_originName = origin["name"].toString();

    QJsonObject location = json["location"].toObject();
    m_locationName = location["name"].toString();
}
