<!--
  - SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
  - SPDX-License-Identifier: GPL-2.0-or-later
-->
# Desktop debug archive viewer

A small tool to analyze a debug archive created by the [Nextcloud desktop client](https://github.com/nextcloud/desktop).

Open a debug archive (`.zip`), or the folder where it was extracted, to:

- list its log files, with the highest severity found in each of them,
- show only the files containing lines of a given severity, of a given category, or both on the same line,
- read a log file with syntax highlighting, filtered by severity and category.

Log files compressed with gzip (`.gz`) are decompressed on the fly.

## Building

Only Linux with GCC is supported. The minimum versions are Qt 6.8 and KDE Frameworks 6.13.

On Debian trixie or newer, install the dependencies with:

```sh
sudo apt-get install cmake ninja-build g++ extra-cmake-modules \
  qt6-base-dev qt6-base-private-dev qt6-declarative-dev qt6-declarative-private-dev \
  libkf6archive-dev libkf6coreaddons-dev libkf6i18n-dev libtbb-dev \
  qml6-module-org-kde-kirigami qml6-module-org-kde-syntaxhighlighting qml6-module-qtquick-dialogs
```

Then configure, build and run the tests:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
```

## Running

```sh
build/bin/desktopdebugarchiveviewer [archive or folder]
```

Without an argument, use the "Open Archive…" or "Open Folder…" action.

## Flatpak

Each change on `main` produces a Flatpak bundle, available as artifact of the "Linux Flatpak Package" workflow run. Pull requests get a comment with a link to their bundle. It uses the KDE 6.12 runtime from flathub-beta. Install it with:

```sh
flatpak install --user com.nextcloud.desktopdebugarchiveviewer.flatpak
```

The sandbox only gets access to the archive or folder chosen with "Open Archive…" or "Open Folder…". To pass one on the command line, grant access to it, for example for a folder:

```sh
flatpak run --filesystem=/path/to/folder:ro com.nextcloud.desktopdebugarchiveviewer /path/to/folder
```

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).
