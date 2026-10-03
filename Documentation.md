# Developer & Technical Documentation

This document provides a technical guide to the **MusicPlayerApp** application's architecture and execution.

---

## System Architecture

The application is a monolithic desktop GUI client combining event-driven wxWidgets for interface rendering and miniaudio for hardware-level audio processing.

```mermaid
graph TD
    User -->|Clicks & Sliders| GUI[wxWidgets Event Loop]
    GUI -->|OnBrowse| DirReader[wxDir *.mp3]
    DirReader -->|std::shuffle| Playlist[std::vector<std::string>]
    GUI -->|Start/Stop/Volume| AudioEngine[miniaudio: ma_engine]
    AudioEngine -->|ma_sound_init_from_file| FileIO[Local .mp3 File]
    Timer[wxTimer 200ms] -->|ma_sound_at_end| AudioEngine
    AudioEngine -->|Auto-Next| Playlist
```

---

## Directory Structure & File Roles

```
.
├── main.cpp            # Core application GUI (MyFrame) and audio engine logic
├── miniaudio.h         # Single-file public domain audio decoding library
├── compile.txt         # Notes or scripts for compilation references
├── app.exe             # Pre-compiled Windows executable 
├── README.md           # General overview
└── Documentation.md    # Technical documentation
```

---

## Workflow

The execution flow of MusicPlayerApp:
1. **Initialization**: `MyApp::OnInit` launches `MyFrame`. The `ma_engine` initializes hardware audio contexts.
2. **Action Trigger**: The user browses to a folder. `wxDir` iterates through all `.mp3` files, pushes them to a `std::vector`, and randomizes them using `std::mt19937`.
3. **Processing**: On play, `ma_sound_init_from_file` decodes the chosen MP3 and plays it using the `ma_engine`.
4. **Auto-Transition Loop**: A `wxTimer` ticking every 200 milliseconds calls `ma_sound_at_end` to detect when a song concludes, triggering `PlayCurrent()` on the next queue index automatically to provide gapless transitions.

---

## Launcher Compilation Guide

If you need to compile or recompile the standalone executable for MusicPlayerApp, ensure you have your compiler properly linked against the wxWidgets libraries.

### Compilation or Execution Commands

Execute the following commands in order within your terminal (example for MinGW/GCC):

```powershell
# Compile the main application linking wxWidgets
g++ main.cpp -o app.exe `wx-config --cxxflags --libs` -O2

# Run the compiled GUI
./app.exe
```
