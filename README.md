# Rick & Morty Episode Browser

A Qt5 C++ application to browse episodes and characters from the Rick and Morty TV series using the [Rick and Morty API](https://rickandmortyapi.com).

**Version:** 0.0.1
**Author:** Savio Sena <savio.sena@gmail.com>
**License:** GPL v3+
**Repository:** https://github.com/sav/ricknmorty

## Features

- Browse episodes with expandable cards showing episode details
- View character information with thumbnails for each episode
- Search/filter by episode name, episode ID (e.g., S01E01), character name, or location
- Fetch more episodes dynamically (configurable page size)
- **SQLite-based disk caching** - dramatically improves performance by caching episodes, characters, and images locally
- Asynchronous network I/O - non-blocking API requests for smooth user experience
- High-DPI screen support
- Beautiful, styled UI with gradients and modern design

## Screenshots

The application features:
- Expandable episode cards with season/episode information
- Character cards with images and detailed information
- Real-time search filtering
- Smooth scrolling interface

## Dependencies (Ubuntu 24.04)

To build this application on Ubuntu 24.04, you need to install the following packages:

```bash
sudo apt update
sudo apt install -y \
    build-essential \
    qt5-qmake \
    qtbase5-dev \
    qtbase5-dev-tools \
    libqt5network5 \
    libqt5sql5 \
    libqt5sql5-sqlite
```

## Building the Project

1. Clone or download the repository:
   ```bash
   git clone https://github.com/sav/ricknmorty.git
   cd ricknmorty
   ```

2. Generate the Makefile using qmake:
   ```bash
   qmake ricknmorty.pro
   ```

3. Compile the project:
   ```bash
   make
   ```

4. The executable `ricknmorty` will be created in the current directory.

## Running the Application

### Basic usage:
```bash
./ricknmorty
```

### With custom page size:
```bash
./ricknmorty --page-size 100
```

or using the short option:
```bash
./ricknmorty -p 100
```

### Command-line options:
- `-p, --page-size <size>` : Number of episodes to load per page (default: 50)
- `-h, --help` : Display help information
- `-v, --version` : Display version information

## Usage

1. **Browse Episodes**: The application starts by loading the first batch of episodes. Each episode is displayed as an expandable card.

2. **Expand Episodes**: Click on any episode card to expand it and view the characters that appear in that episode.

3. **Search/Filter**: Use the search field at the top to filter episodes by:
   - Episode name (e.g., "Pilot", "Ricklantis")
   - Episode ID (e.g., "S01E01", "S03E07")
   - Character name (e.g., "Rick", "Morty")
   - Location (e.g., "Earth", "Citadel")

4. **Fetch More**: Click the "Fetch More..." button at the bottom or use File → Fetch More to load additional episodes.

5. **Menu Options**:
   - File → Fetch More: Load more episodes
   - File → Clear Cache: Clear all cached data (episodes, characters, images)
   - File → Exit: Close the application
   - View → Expand All: Expand all visible episode cards
   - View → Collapse All: Collapse all episode cards
   - About → Author: View application information

## Cache Management

The application uses SQLite to cache all fetched data locally, significantly improving performance on subsequent runs:

- **Cache Location**: `~/.cache/ricknmorty/ricknmorty_cache.db` (or system-specific cache directory)
- **Cached Data**: Episodes (JSON), Characters (JSON), Character Images (PNG)
- **Performance**: Second run is dramatically faster as data is loaded from disk instead of network

### Clearing the Cache

To clear all cached data:
1. Use **File → Clear Cache** from the menu
2. Or manually delete: `~/.cache/ricknmorty/ricknmorty_cache.db`

The cache assumes remote data doesn't change. If the API is updated, clear the cache to fetch fresh data.

## Project Structure

```
ricknmorty/
├── main.cpp              # Application entry point
├── mainwindow.h/cpp      # Main window with menu and layout
├── episode.h/cpp         # Episode data model
├── character.h/cpp       # Character data model
├── cachemanager.h/cpp    # SQLite cache manager
├── networkmanager.h/cpp  # API network requests handler with caching
├── episodecard.h/cpp     # Expandable episode widget
├── charactercard.h/cpp   # Character display widget
├── ricknmorty.pro        # Qt project file
├── .gitignore            # Git ignore rules
├── README.md             # This file
└── data/                 # Sample JSON data
    ├── ricknmorty-episode.json
    └── ricknmorty-character.json
```

## API Reference

The application uses the Rick and Morty API:
- Episodes: `https://rickandmortyapi.com/api/episode/<id>`
- Characters: `https://rickandmortyapi.com/api/character/<id>`

Documentation: https://rickandmortyapi.com/documentation

## License

```
Rick & Morty Episode Browser
Copyright (C) 2026 Savio Sena <savio.sena@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
```

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues on GitHub.

## Acknowledgments

- Rick and Morty API: https://rickandmortyapi.com
- Rick and Morty created by Justin Roiland and Dan Harmon
- Qt Framework: https://www.qt.io

## Contact

Savio Sena <savio.sena@gmail.com>
