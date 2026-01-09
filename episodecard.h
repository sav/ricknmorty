/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef EPISODECARD_H
#define EPISODECARD_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QTextBrowser>
#include <QLabel>
#include <QFrame>
#include "episode.h"
#include "charactercard.h"

class EpisodeCard : public QWidget {
    Q_OBJECT

public:
    explicit EpisodeCard(const Episode &episode, QWidget *parent = nullptr);

    void addCharacter(const Character &character);
    void setCharacterImage(int characterId, const QPixmap &image);
    const Episode& episode() const { return m_episode; }
    void setExpanded(bool expanded);
    bool isExpanded() const { return m_expanded; }

    QList<CharacterCard*> characterCards() const { return m_characterCards; }

signals:
    void requestCharacters(const QStringList &urls);

private slots:
    void toggleExpanded();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    void updateHeaderText();

    Episode m_episode;
    bool m_expanded;
    QFrame *m_headerFrame;
    QLabel *m_headerLabel;
    QWidget *m_characterContainer;
    QVBoxLayout *m_characterLayout;
    QList<CharacterCard*> m_characterCards;
    bool m_charactersRequested;
};

#endif // EPISODECARD_H
