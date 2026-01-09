/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QMap>
#include <QTimer>
#include "cachemanager.h"
#include "networkmanager.h"
#include "episodecard.h"
#include "character.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(int pageSize = 50, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onFetchMore();
    void onEpisodeFetched(const Episode &episode);
    void onCharacterFetched(const Character &character);
    void onCharacterImageFetched(int id, const QPixmap &image);
    void onSearchTextChanged(const QString &text);
    void onRequestCharacters(const QStringList &urls);
    void onExpandAll();
    void onCollapseAll();
    void onClearCache();
    void showAbout();

private:
    void createMenuBar();
    void createUI();
    void fetchNextBatch();
    void applyFilter(const QString &filter);
    int extractCharacterId(const QString &url);

    int m_pageSize;
    int m_currentEpisodeId;
    CacheManager *m_cacheManager;
    NetworkManager *m_networkManager;
    QScrollArea *m_scrollArea;
    QWidget *m_contentWidget;
    QVBoxLayout *m_episodesLayout;
    QLineEdit *m_searchEdit;
    QPushButton *m_fetchMoreButton;
    QTimer *m_searchDebounceTimer;
    QString m_pendingSearchText;
    QList<EpisodeCard*> m_episodeCards;
    QMap<int, Character> m_characters;
};

#endif // MAINWINDOW_H
