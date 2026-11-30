<p align="center">
  <img src="assets/icon.png" alt="Crateful Icon" width="420" />
</p>

<h1 align="center">Crateful</h1>

<p align="center">
  An industrial-themed Sokoban crate-pushing puzzle game built in C++17 and Raylib.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square" alt="C++17" />
  <img src="https://img.shields.io/badge/Raylib-5.5-red?style=flat-square" alt="Raylib 5.5" />
  <img src="https://img.shields.io/badge/CMake-3.20%2B-064F8C?style=flat-square" alt="CMake 3.20+" />
  <img src="https://img.shields.io/badge/Levels-50-F8B918?style=flat-square" alt="50 Levels" />
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=flat-square" alt="Platform" />
</p>

---

## About Crateful

**Crateful** is a grid-based Sokoban puzzle game set inside a sci-fi factory warehouse. You play as a floor operator tasked with pushing heavy industrial containers onto designated hazard-striped target bays.

The campaign includes **50 levels** arranged in progressive difficulty—starting with quick single-crate warmups and gradually moving through tight corridors, multi-room transfers, and complex staging vaults before culminating in classic 1982 Sokoban master puzzles.

---

## Gameplay & Screenshots

<p align="center">
  <img src="assets/Showcase/Videos/gameplay.gif" alt="Crateful Gameplay" width="760" />
</p>

| Main Menu | Level Selector |
| :---: | :---: |
| ![Main Menu](assets/Showcase/Screnshots/Mainmenu.png) | ![Level Selector](assets/Showcase/Screnshots/levels.png) |

| Gameplay & HUD | Victory Screen |
| :---: | :---: |
| ![Gameplay](assets/Showcase/Screnshots/play.png) | ![Victory Screen](assets/Showcase/Screnshots/win.png) |

---

## How to Play

1. **Goal:** Push every crate in the room onto a marked target bay to complete the level.
2. **Push Only:** You can push crates forward one tile at a time, but you **cannot pull** them and you **cannot push two crates at once**.
3. **Avoid Deadlocks:** Think ahead before pushing a crate against a wall or into a corner—once wedged into a dead end away from a target, it cannot be pulled back out.
4. **Undo & Restart:**
   - Made a mistake? Press **`Z`** or **`U`** (or click the **Undo** button in the top-right HUD) to rewind up to your last **3 moves**.
   - Stuck in a deadlock? Press **`R`** (or click **Restart**) to reset the room instantly.
5. **Track Progress:** Cleared levels are marked with a checkmark in the Level Selector and saved automatically between sessions.

---

## Controls

### Gameplay

| Input | Action |
| :--- | :--- |
| `W` / `A` / `S` / `D` | Move operator Up / Left / Down / Right and push crates |
| `Z` / `U` or HUD Undo Button | Undo last move (up to the last 3 moves) |
| `R` or HUD Reset Button | Restart the current level |
| `Esc` / `P` or HUD Pause Button | Open Pause Menu |

### Menus & Screens

| Screen | Input | Action |
| :--- | :--- | :--- |
| **Menus / HUD** | `Mouse Left-Click` | Interact with buttons, level tiles, and page arrows |
| **Pause Menu** | `Esc` | Resume gameplay |
| **Victory Screen** | `Enter` / `Space` | Load next level |
| **Victory Screen** | `R` | Replay completed level |
| **Victory / Level Select / Credits** | `Esc` | Return to Main Menu |

---

## Level Progression

All 50 levels reside in `Levels/` (`level01.txt` through `level50.txt`) and are organized across 4 pages in the Level Selector:

| Range | Tier | Description |
| :--- | :--- | :--- |
| **01 – 10** | **Easy** | 1–3 crates with wide corridors and straightforward pushing mechanics |
| **11 – 21** | **Normal** | 3–4 crates introducing doorways, alcoves, and basic route ordering |
| **22 – 31** | **Medium** | 4 crates with tighter aisles, central pillars, and multi-target staging |
| **32 – 41** | **Hard** | 4 crates requiring deliberate push sequencing and bottleneck management |
| **42 – 50** | **Classic Sokoban** | Iconic 1982 Thinking Rabbit master puzzles and high-precision challenges (up to 12 crates) |

---

## Architecture & Design

Crateful separates core puzzle state, grid rendering, level I/O, and UI screens into modular components:

- **Game State Machine (`Game`)**: Coordinates transitions across `MAIN_MENU`, `SELECTOR`, `RUNNING`, `PAUSED`, `CREDITS`, and `VICTORY` states while managing the active `std::optional<Level>` instance and HUD overlay.
- **Callback-Driven UI Screens (`UI/`)**: Each screen (`MainMenu`, `LevelSelector`, `PauseMenu`, `VictoryScreen`, `CreditScreen`) encapsulates its own layout, rendering, and input handling, communicating with `Game` via `std::function` callbacks.
- **Grid & Entity Separation (`Level`, `Crateful::Grid`, `Player`, `Box`)**:
  - `Player` validates movement through a callback registered by `Level`.
  - `Level` checks wall/boundary collision against `Crateful::Grid`, resolves single-crate push physics against `boxEntities`, and evaluates victory by checking whether every crate sits on a `CellType::TARGET` cell.
- **Flood-Fill Room Detection**: During `Level::loadLevel()`, a breadth-first flood fill radiates from player, crate, and target tiles to separate playable interior floors (`CellType::FLOOR`) from surrounding void (`CellType::EMPTY`).
- **Snapshot-Based Undo History**: Before processing movement each frame, `Level` captures a lightweight `LevelSnapshot` (player position/facing, crate coordinates, and move count), keeping up to the last 3 moves.
- **External Progress Storage**: Completed level names are stored externally in `data/completed_levels.txt` (for installed builds) or `completed_levels.txt` (in development) rather than inside the level `.txt` files.

---

## Project Structure

```text
Crateful/
├── assets/                     # Game sprites, textures, icon.ico, UI packs, Oxanium fonts, and Showcase media
├── installer/
│   └── CratefulSetup.iss       # Inno Setup 6 Windows installer script
├── Levels/                     # 50 progressive level files (level01.txt - level50.txt)
├── src/
│   ├── Box/                    # Crate entity state and rendering (Box.hpp / Box.cpp)
│   ├── Game/                   # State machine, HUD overlay, and game loop coordinator
│   ├── Grid/                   # 2D tile grid, coordinate mapping, and cell rendering
│   ├── Level/                  # Level loader, push physics, flood-fill, and 3-move undo
│   ├── Player/                 # Operator entity, directional sprites, and WASD input
│   ├── Reader/                 # File reading helper for level scripts
│   ├── UI/                     # MainMenu, LevelSelector, PauseMenu, VictoryScreen, CreditScreen
│   └── main.cpp                # Application entry point and Raylib window setup
├── test/                       # Sample test level and save file fixtures
├── CMakeLists.txt              # CMake build configuration (auto-fetches Raylib 5.5)
├── crateful.rc                 # Windows resource script (application icon & version metadata)
├── Credit.md                   # Project and asset attributions
├── .gitignore                  # Git ignore rules for build artifacts and local progress
└── README.md                   # Project documentation
```

---

## Custom Level Format

You can add your own levels by creating a new `.txt` file inside `Levels/` (for example, `Levels/level51.txt`). Levels are discovered and sorted alphabetically when the Level Selector scans the directory.

```text
Level
{
    name = First Steps,
    description = Learn the basics of crate handling. Push the container straight into the target bay.,
    rows = 3,
    col = 5,
    offset = 36,
    grid = full,
    align = center
}

Player {1,1}

Boxes
{
    (1,2),
}

Targets
{
    (1,3),
}

Walls
{
    (0,0), (0,1), (0,2), (0,3), (0,4),
    (1,0), (1,4),
    (2,0), (2,1), (2,2), (2,3), (2,4),
}
```

> **Note:** Keep `description` free of commas, as metadata fields inside the `Level { ... }` block are comma-delimited.

---

## How to Build & Run

### Prerequisites

- A **C++17** compatible compiler (GCC / MinGW-w64, Clang, or MSVC)
- **CMake 3.20** or higher
- **Git** (used automatically by CMake `FetchContent` to download Raylib 5.5)

### Option 1: Build from Source (Recommended)

1. **Clone the repository:**
   ```bash
   git clone https://github.com/lightdev09/Crateful.git
   cd Crateful
   ```

2. **Configure the project with CMake:**
   ```bash
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   ```
   *(If Raylib is already installed on your system, pass `-DUSE_SYSTEM_RAYLIB=ON` to skip downloading it.)*

3. **Build the executable:**
   ```bash
   cmake --build build --config Release
   ```

4. **Run the game:**
   - **Windows (PowerShell / CMD):**
     ```powershell
     .\build\bin\Crateful.exe
     ```
     *(For multi-config generators such as Visual Studio, the binary is located at `.\build\bin\Release\Crateful.exe`.)*
   - **Linux / macOS:**
     ```bash
     ./build/bin/Crateful
     ```

### Option 2: Precompiled Releases & Windows Installer

- Check the [GitHub Releases](https://github.com/lightdev09/Crateful/releases) page for prepackaged Windows installers once published.
- To build the Windows installer yourself after compiling `Crateful.exe`, open `installer/CratefulSetup.iss` in **Inno Setup 6** and compile it. The installer packages the game into:
  ```text
  Crateful/
  ├── Crateful.exe
  ├── assets/
  └── data/
      ├── levels/
      └── completed_levels.txt
  ```

---

## Credits

- **Codes & Systems:** lightdev09
- **UI:** gemini 3.8
- **Tileset & Environment Assets:**
  - *Circuit Foundry – Pixel 2D Platformer Sci-Fi Factory Tileset (v1.1)* by [dotplays](https://dotplays.itch.io)
  - *Pixel Cyberpunk Interior* by dylestorm (`www.livingtheindie.com`)
  - AI Art & Creative Design: GPT Image 2.0 & Gemini
- **Typography:** Oxanium Font Family
- **Framework:** [Raylib](https://www.raylib.com/) 5.5
- **Classic Puzzles (Levels 42–50):** Inspired by the original 1982 Sokoban levels by Thinking Rabbit

See [Credit.md](Credit.md) for the full attribution list.
