/*
 * Rick & Morty Episode Browser
 * Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "mainwindow.h"
#include <QAction>
#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QToolBar>

MainWindow::MainWindow(int pageSize, QWidget *parent)
    : QMainWindow(parent), m_pageSize(pageSize), m_currentEpisodeId(1),
      m_cacheManager(new CacheManager(this)), m_networkManager(nullptr) {

    setWindowTitle("Rick & Morty Episode Browser");
    resize(1000, 700);

    // Initialize cache
    if (!m_cacheManager->init()) {
        QMessageBox::warning(this, "Cache Error",
                             "Failed to initialize cache. The application will "
                             "continue without caching.");
    }

    // Create network manager with cache
    m_networkManager = new NetworkManager(m_cacheManager, this);

    // Setup search debounce timer
    m_searchDebounceTimer = new QTimer(this);
    m_searchDebounceTimer->setSingleShot(true);
    m_searchDebounceTimer->setInterval(300); // 300ms delay
    connect(m_searchDebounceTimer, &QTimer::timeout, this,
            [this]() { applyFilter(m_pendingSearchText); });

    createMenuBar();
    createUI();

    // Connect network manager signals
    connect(m_networkManager, &NetworkManager::episodeFetched, this,
            &MainWindow::onEpisodeFetched);
    connect(m_networkManager, &NetworkManager::characterFetched, this,
            &MainWindow::onCharacterFetched);
    connect(m_networkManager, &NetworkManager::characterImageFetched, this,
            &MainWindow::onCharacterImageFetched);

    // Fetch initial batch
    fetchNextBatch();
}

MainWindow::~MainWindow() {}

void MainWindow::createMenuBar() {
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    // File menu
    QMenu *fileMenu = menuBar->addMenu("&File");

    QAction *fetchAction = new QAction("Fetch &More...", this);
    connect(fetchAction, &QAction::triggered, this, &MainWindow::onFetchMore);
    fileMenu->addAction(fetchAction);

    fileMenu->addSeparator();

    QAction *clearCacheAction = new QAction("&Clear Cache", this);
    connect(clearCacheAction, &QAction::triggered, this,
            &MainWindow::onClearCache);
    fileMenu->addAction(clearCacheAction);

    fileMenu->addSeparator();

    QAction *exitAction = new QAction("E&xit", this);
    connect(exitAction, &QAction::triggered, qApp, &QApplication::quit);
    fileMenu->addAction(exitAction);

    // View menu
    QMenu *viewMenu = menuBar->addMenu("&View");

    QAction *expandAllAction = new QAction("&Expand All", this);
    connect(expandAllAction, &QAction::triggered, this,
            &MainWindow::onExpandAll);
    viewMenu->addAction(expandAllAction);

    QAction *collapseAllAction = new QAction("&Collapse All", this);
    connect(collapseAllAction, &QAction::triggered, this,
            &MainWindow::onCollapseAll);
    viewMenu->addAction(collapseAllAction);

    // About menu
    QMenu *aboutMenu = menuBar->addMenu("&About");

    QAction *authorAction = new QAction("&Author", this);
    connect(authorAction, &QAction::triggered, this, &MainWindow::showAbout);
    aboutMenu->addAction(authorAction);
}

void MainWindow::createUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Top bar with search
    QHBoxLayout *topLayout = new QHBoxLayout();

    QLabel *searchLabel = new QLabel("Search:", this);
    topLayout->addWidget(searchLabel);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Filter by episode name, ID (e.g., "
                                     "S01E01), character name, or location...");
    m_searchEdit->setMinimumWidth(400);
    connect(m_searchEdit, &QLineEdit::textChanged, this,
            &MainWindow::onSearchTextChanged);
    topLayout->addWidget(m_searchEdit, 1);

    mainLayout->addLayout(topLayout);

    // Scrollable area for episodes
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_contentWidget = new QWidget();
    m_episodesLayout = new QVBoxLayout(m_contentWidget);
    m_episodesLayout->setSpacing(10);
    m_episodesLayout->setContentsMargins(10, 10, 10, 10);
    m_episodesLayout->addStretch();

    m_scrollArea->setWidget(m_contentWidget);
    mainLayout->addWidget(m_scrollArea);

    // Fetch More button
    m_fetchMoreButton = new QPushButton("Fetch More...", this);
    m_fetchMoreButton->setStyleSheet("QPushButton {"
                                     "   padding: 10px;"
                                     "   font-size: 12pt;"
                                     "   font-weight: bold;"
                                     "   background: #f8fff8;"
                                     "   color: black;"
                                     "   border-radius: 5px;"
                                     "}"
                                     "QPushButton:hover {"
                                     "   background: #fcfcf8;"
                                     "}");
    connect(m_fetchMoreButton, &QPushButton::clicked, this,
            &MainWindow::onFetchMore);
    mainLayout->addWidget(m_fetchMoreButton);
}

void MainWindow::fetchNextBatch() {
    m_networkManager->fetchEpisodes(m_currentEpisodeId, m_pageSize);
    m_currentEpisodeId += m_pageSize;
}

void MainWindow::onFetchMore() { fetchNextBatch(); }

void MainWindow::onEpisodeFetched(const Episode &episode) {
    // Insert before the stretch
    int insertIndex = m_episodesLayout->count() - 1;

    EpisodeCard *card = new EpisodeCard(episode, this);
    connect(card, &EpisodeCard::requestCharacters, this,
            &MainWindow::onRequestCharacters);

    m_episodeCards.append(card);
    m_episodesLayout->insertWidget(insertIndex, card);
}

void MainWindow::onCharacterFetched(const Character &character) {
    m_characters[character.id()] = character;

    // Add character only to expanded cards that contain it
    for (EpisodeCard *card : m_episodeCards) {
        if (card->isExpanded()) {
            QString charUrl =
                QString("https://rickandmortyapi.com/api/character/%1")
                    .arg(character.id());
            if (card->episode().characterUrls().contains(charUrl)) {
                card->addCharacter(character);
            }
        }
    }

    // Fetch character image
    m_networkManager->fetchCharacterImage(character.id(), character.imageUrl());
}

void MainWindow::onCharacterImageFetched(int id, const QPixmap &image) {
    // Update image in all episode cards that have this character
    for (EpisodeCard *card : m_episodeCards) {
        card->setCharacterImage(id, image);
    }

    // Update in character cache
    if (m_characters.contains(id)) {
        m_characters[id].setImage(image);
    }
}

void MainWindow::onRequestCharacters(const QStringList &urls) {
    for (const QString &url : urls) {
        int charId = extractCharacterId(url);
        if (charId > 0 && !m_characters.contains(charId)) {
            m_networkManager->fetchCharacter(charId);
        } else if (m_characters.contains(charId)) {
            // Character already fetched, just add to card
            Character &character = m_characters[charId];
            EpisodeCard *card = qobject_cast<EpisodeCard *>(sender());
            if (card) {
                card->addCharacter(character);
                if (!character.image().isNull()) {
                    card->setCharacterImage(charId, character.image());
                }
            }
        }
    }
}

int MainWindow::extractCharacterId(const QString &url) {
    // Extract ID from URL like "https://rickandmortyapi.com/api/character/1"
    int lastSlash = url.lastIndexOf('/');
    if (lastSlash >= 0) {
        return url.mid(lastSlash + 1).toInt();
    }
    return -1;
}

void MainWindow::onSearchTextChanged(const QString &text) {
    // Store the search text and restart the debounce timer
    m_pendingSearchText = text;
    m_searchDebounceTimer->stop();
    m_searchDebounceTimer->start();
}

void MainWindow::applyFilter(const QString &filter) {
    QString lowerFilter = filter.toLower();

    for (EpisodeCard *card : m_episodeCards) {
        bool matches = false;

        if (lowerFilter.isEmpty()) {
            matches = true;
        } else {
            // Check episode name
            if (card->episode().name().toLower().contains(lowerFilter)) {
                matches = true;
            }

            // Check episode ID (e.g., S01E01)
            if (card->episode().episode().toLower().contains(lowerFilter)) {
                matches = true;
            }

            // Check character names and locations
            for (CharacterCard *charCard : card->characterCards()) {
                const Character &character = charCard->character();
                if (character.name().toLower().contains(lowerFilter) ||
                    character.locationName().toLower().contains(lowerFilter) ||
                    character.originName().toLower().contains(lowerFilter)) {
                    matches = true;
                    break;
                }
            }
        }

        card->setVisible(matches);

        // Expand card if it matches and filter is not empty
        if (matches && !lowerFilter.isEmpty()) {
            card->setExpanded(true);
        }
    }
}

void MainWindow::onExpandAll() {
    for (EpisodeCard *card : m_episodeCards) {
        if (card->isVisible()) {
            card->setExpanded(true);
        }
    }
}

void MainWindow::onCollapseAll() {
    for (EpisodeCard *card : m_episodeCards) {
        card->setExpanded(false);
    }
}

void MainWindow::onClearCache() {
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Clear Cache",
        "Are you sure you want to clear all cached data?\n\n"
        "This will remove all episodes, characters, and images from the local "
        "cache. "
        "You will need to download them again from the network.",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        m_cacheManager->clearCache();
        QMessageBox::information(this, "Cache Cleared",
                                 "Cache has been successfully cleared.");
    }
}

void MainWindow::showAbout() {
    QMessageBox::about(
        this, "About Rick & Morty Episode Browser",
        "<h2>Rick & Morty Episode Browser</h2>"
        "<p><b>Version:</b> 0.0.1</p>"
        "<p><b>Author:</b> Savio Sena &lt;savio.sena@gmail.com&gt;</p>"
        "<p><b>Release Date:</b> January 2026</p>"
        "<p><b>Repository:</b> <a "
        "href='https://github.com/sav/ricknmorty'>github.com/sav/ricknmorty</"
        "a></p>"
        "<p>Browse episodes and characters from the Rick and Morty TV "
        "series.</p>"
        "<p>Licensed under GPL v3+</p>");
}
