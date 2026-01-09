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
#include <QApplication>
#include <QCommandLineParser>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ricknmorty");
    app.setApplicationVersion("0.0.1");
    app.setOrganizationName("Savio Sena");

    QCommandLineParser parser;
    parser.setApplicationDescription("Rick & Morty Episode Browser");
    parser.addHelpOption();
    parser.addVersionOption();

    QCommandLineOption pageSizeOption(
        QStringList() << "p" << "page-size",
        "Number of episodes to load per page (default: 50)", "size", "50");
    parser.addOption(pageSizeOption);

    parser.process(app);

    int pageSize = parser.value(pageSizeOption).toInt();
    if (pageSize <= 0)
        pageSize = 50;

    MainWindow w(pageSize);
    w.show();

    return app.exec();
}