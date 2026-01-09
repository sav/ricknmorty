/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "episodecard.h"
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QTextBrowser>

EpisodeCard::EpisodeCard(const Episode &episode, QWidget *parent)
    : QWidget(parent), m_episode(episode), m_expanded(false),
      m_charactersRequested(false) {

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 10);

    // Header frame with styled label
    m_headerFrame = new QFrame(this);
    m_headerFrame->setCursor(Qt::PointingHandCursor);

    m_headerFrame->setStyleSheet("QFrame {"
                                 "   background: #ffffff;"
                                 "   border-left: 4px solid #ffffff;"
                                 "   border-radius: 6px;"
                                 "   padding: 18px 20px;"
                                 "}"
                                 "QFrame:hover {"
                                 "   background: #ffffff;"
                                 "   border-left: 4px solid #c8c8c8;"
                                 "}");

    QHBoxLayout *headerLayout = new QHBoxLayout(m_headerFrame);
    headerLayout->setContentsMargins(0, 0, 0, 0);

    m_headerLabel = new QLabel(this);
    m_headerLabel->setTextFormat(Qt::RichText);
    m_headerLabel->setWordWrap(true);
    headerLayout->addWidget(m_headerLabel);

    updateHeaderText();

    mainLayout->addWidget(m_headerFrame);

    // Character container (initially hidden)
    m_characterContainer = new QWidget(this);
    m_characterLayout = new QVBoxLayout(m_characterContainer);
    m_characterLayout->setSpacing(10);
    m_characterLayout->setContentsMargins(20, 10, 20, 10);
    m_characterContainer->setVisible(false);

    mainLayout->addWidget(m_characterContainer);
}

void EpisodeCard::toggleExpanded() { setExpanded(!m_expanded); }

void EpisodeCard::setExpanded(bool expanded) {
    m_expanded = expanded;
    m_characterContainer->setVisible(m_expanded);
    updateHeaderText();

    if (m_expanded && !m_charactersRequested) {
        m_charactersRequested = true;
        emit requestCharacters(m_episode.characterUrls());
    }
}

void EpisodeCard::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        QPoint pos = event->pos();
        if (m_headerFrame->geometry().contains(pos)) {
            toggleExpanded();
            event->accept();
            return;
        }
    }
    QWidget::mousePressEvent(event);
}

void EpisodeCard::updateHeaderText() {
    QString arrow = m_expanded ? "▼" : "▶";
    QString headerText =
        QString("<div style='line-height: 1.4;'>"
                "<span style='color: #495057; font-size: 11pt;'>%1 %2:</span> "
                "<b style='font-size: 13pt; color: #212529;'>%3</b><br>"
                "<span style='color: #6c757d; font-size: 9pt; margin-left: "
                "20px;'>Aired: %4</span>"
                "</div>")
            .arg(arrow)
            .arg(m_episode.episode())
            .arg(m_episode.name())
            .arg(m_episode.airDate());

    m_headerLabel->setText(headerText);
}

void EpisodeCard::addCharacter(const Character &character) {
    CharacterCard *card = new CharacterCard(character, this);
    m_characterCards.append(card);
    m_characterLayout->addWidget(card);
}

void EpisodeCard::setCharacterImage(int characterId, const QPixmap &image) {
    for (CharacterCard *card : m_characterCards) {
        if (card->character().id() == characterId) {
            card->setCharacterImage(image);
            break;
        }
    }
}
