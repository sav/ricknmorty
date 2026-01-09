/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "charactercard.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

CharacterCard::CharacterCard(const Character &character, QWidget *parent)
    : QFrame(parent), m_character(character) {

    setFrameStyle(QFrame::StyledPanel | QFrame::Raised);
    setLineWidth(2);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    // Image on the left
    m_imageLabel = new QLabel(this);
    m_imageLabel->setFixedSize(100, 100);
    m_imageLabel->setScaledContents(true);
    m_imageLabel->setStyleSheet("border: 2px solid #666; border-radius: 8px;");
    mainLayout->addWidget(m_imageLabel);

    // Info on the right
    m_infoBrowser = new QTextBrowser(this);
    m_infoBrowser->setOpenExternalLinks(false);
    m_infoBrowser->setMaximumHeight(110);
    m_infoBrowser->setStyleSheet("border: none; background: transparent;");

    QString html =
        QString("<html><body style='font-family: Arial; margin: 5px;'>"
                "<h3 style='color: #445ca7; margin: 2px;'>%1</h3>"
                "<p style='margin: 2px; font-size: 11pt;'>"
                "<b>Status:</b> %2 | <b>Species:</b> %3<br>"
                "<b>Gender:</b> %4<br>"
                "<b>Origin:</b> %5<br>"
                "<b>Location:</b> %6"
                "</p>"
                "</body></html>")
            .arg(m_character.name())
            .arg(m_character.status())
            .arg(m_character.species())
            .arg(m_character.gender())
            .arg(m_character.originName())
            .arg(m_character.locationName());

    m_infoBrowser->setHtml(html);
    mainLayout->addWidget(m_infoBrowser, 1);
}

void CharacterCard::setCharacterImage(const QPixmap &image) {
    m_imageLabel->setPixmap(image);
}
