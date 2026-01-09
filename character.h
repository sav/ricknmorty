/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef CHARACTER_H
#define CHARACTER_H

#include <QString>
#include <QJsonObject>
#include <QPixmap>

class Character {
public:
    Character();
    Character(const QJsonObject &json);

    int id() const { return m_id; }
    QString name() const { return m_name; }
    QString status() const { return m_status; }
    QString species() const { return m_species; }
    QString type() const { return m_type; }
    QString gender() const { return m_gender; }
    QString originName() const { return m_originName; }
    QString locationName() const { return m_locationName; }
    QString imageUrl() const { return m_imageUrl; }
    QPixmap image() const { return m_image; }

    void setId(int id) { m_id = id; }
    void setName(const QString &name) { m_name = name; }
    void setStatus(const QString &status) { m_status = status; }
    void setSpecies(const QString &species) { m_species = species; }
    void setType(const QString &type) { m_type = type; }
    void setGender(const QString &gender) { m_gender = gender; }
    void setOriginName(const QString &origin) { m_originName = origin; }
    void setLocationName(const QString &location) { m_locationName = location; }
    void setImageUrl(const QString &url) { m_imageUrl = url; }
    void setImage(const QPixmap &image) { m_image = image; }

private:
    int m_id;
    QString m_name;
    QString m_status;
    QString m_species;
    QString m_type;
    QString m_gender;
    QString m_originName;
    QString m_locationName;
    QString m_imageUrl;
    QPixmap m_image;
};

#endif // CHARACTER_H
