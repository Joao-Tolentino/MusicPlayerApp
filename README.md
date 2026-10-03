# MusicPlayerApp

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![Platform: Windows](https://img.shields.io/badge/Platform-Windows-0078D6.svg?logo=windows&logoColor=white)](#)

A fast, cross-platform local music player written in C++. It features a native graphical user interface built with wxWidgets and utilizes the lightweight `miniaudio` library for robust audio decoding and playback.

---

## Features

- **Folder-based Playlist**: Browse any local directory; the app automatically discovers all `.mp3` files and populates a shuffled queue.
- **Native GUI**: Built using `wxWidgets`, featuring dynamic components like a volume slider, a live-updating "Next" label, and interactive lists.
- **Queue Search**: Includes a search function that scans filenames and jumps your searched songs directly to the top of the "Next" queue!
- **Auto-Looping**: Uses a high-frequency background timer (`wxTimer`) to seamlessly detect when a song ends (`ma_sound_at_end`) and auto-plays the next track in the playlist.

---

## Quick Start

1. Clone or download the repository.
2. Ensure you have a C++ compiler (like GCC or MSVC) and the `wxWidgets` library installed on your system.
3. Compile using your preferred build tool.
4. Run `app.exe` (or your output binary), click **Browse Folder**, select a folder with `.mp3` files, and press **Start**.

---

## Configuration Details

No external configurations or APIs are needed. The application comes packaged with `miniaudio.h`, a single-file C audio library, so you only need `wxWidgets` to compile the interface. 

---

## Usage Guidelines

- **Browse Folder**: Opens a standard OS directory dialog to choose your music folder.
- **Start/Stop**: Toggles playback on the currently selected `.mp3`.
- **Previous / Next**: Instantly skips to the preceding or following track in your shuffled queue.
- **Volume Slider**: Adjusts the global `ma_engine` volume dynamically from 0 to 100.

---

## Technical Documentation

For developers interested in directory structures, code architecture, or compilation guidelines, please refer to the **[Documentation.md](Documentation.md)** file.

---

## License

This project is licensed under the **GNU Affero General Public License Version 3 (AGPLv3)**. See the LICENSE file for details.
