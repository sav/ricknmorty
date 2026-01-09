/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef CHARACTERCARD_H
#define CHARACTERCARD_H

#include <QFrame>
#include <QLabel>
#include <QTextBrowser>
#include "character.h"

class CharacterCard : public QFrame {
    Q_OBJECT

public:
    explicit CharacterCard(const Character &character, QWidget *parent = nullptr);
    void setCharacterImage(const QPixmap &image);
    const Character& character() const { return m_character; }

private:
    Character m_character;
    QLabel *m_imageLabel;
    QTextBrowser *m_infoBrowser;
};

#endif // CHARACTERCARD_H
