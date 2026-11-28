# Crateful

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square)
![Raylib](https://img.shields.io/badge/Raylib-5.5-red?style=flat-square)
![CMake](https://img.shields.io/badge/CMake-3.20%2B-064F8C?style=flat-square)
![Levels](https://img.shields.io/badge/Levels-50-F8B918?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=flat-square)

**Crateful** is an industrial sci-fi themed Sokoban puzzle game written in modern **C++17** using **Raylib** and **CMake**. Guide industrial containers across factory floors onto designated target bays across **50 progressively ranked levels**, from introductory single-crate tutorials to classic 1982 Thinking Rabbit master puzzles.

---

## Features

- **50 Progressive Levels Across 5 Difficulty Tiers**: Carefully ordered campaign spanning Easy, Normal, Medium, Hard, and Classic Sokoban master puzzles.
- **Paginated Level Selector**: Dynamically scans `Levels/*.txt` at runtime, parses level names and descriptions, organizes levels into a 3x5 paginated grid (15 levels per page), and highlights completed stages with a checkmark badge.
- **Persistent Progress Tracking**: Completed level names are stored externally in `completed_levels.txt`, keeping player save state completely separate from level definition files.
- **3-Move Undo System**: Snapshots player coordinates, facing direction, container positions, and move counts before each move so you can roll back up to your last 3 moves via the HUD button or keyboard shortcuts.
- **In-Game HUD Overlay**: Live moves counter (top-left) paired with quick-access Undo (with remaining count badge), Restart, and Pause buttons (top-right).
- **Complete Menu Suite**: Styled Main Menu, Level Selector, Pause Menu, Victory Screen (with Home, Next Level, and Replay actions), and Credits Screen.
- **Responsive Viewport Scaling**: Supports dynamic window resizing from compact windowed mode (`800x450`) up to full-screen maximized displays, automatically adapting tile sizes and UI layouts.
- **Custom Data-Driven Level Format**: Plain-text `.txt` puzzle format parsed at runtime so new custom levels can be added simply by placing a file inside `Levels/`.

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

All 50 levels reside in `Levels/` (`level01.txt` through `level50.txt`) and are automatically indexed into 4 pages in the Level Selector:

| Range | Tier | Description |
| :--- | :--- | :--- |
| **01 – 10** | **Easy** | 1–3 crates with wide corridors and straightforward pushing mechanics |
| **11 – 21** | **Normal** | 3–4 crates introducing doorways, alcoves, and basic route ordering |
| **22 – 31** | **Medium** | 4 crates with tighter aisles, central pillars, and multi-target staging |
| **32 – 41** | **Hard** | 4 crates requiring deliberate push sequencing and bottleneck management |
| **42 – 50** | **Classic Sokoban** | Iconic 1982 Thinking Rabbit master puzzles and high-precision challenges (up to 12 crates) |

---

## Architecture & Design

Crateful separates core puzzle state, grid rendering, level I/O, and UI screens into clean, modular components:

- **Game State Machine (`Game`)**: Coordinates transitions across `MAIN_MENU`, `SELECTOR`, `RUNNING`, `PAUSED`, `CREDITS`, and `VICTORY` states while managing the active `std::optional<Level>` instance and HUD overlay.
- **Callback-Driven UI Screens (`UI/`)**: Each screen (`MainMenu`, `LevelSelector`, `PauseMenu`, `VictoryScreen`, `CreditScreen`) encapsulates its own layout, asset rendering, and hover/click handling, communicating back to `Game` exclusively via `std::function` callbacks.
- **Grid & Entity Separation (`Level`, `Crateful::Grid`, `Player`, `Box`)**:
  - `Player` validates movement by invoking a callback registered by `Level`.
  - `Level` checks wall/boundary collision against `Crateful::Grid`, resolves single-crate push physics against `boxEntities`, and evaluates victory dynamically by checking whether every crate occupies a `CellType::TARGET` cell.
- **Flood-Fill Room Detection**: During `Level::loadLevel()`, a breadth-first flood fill radiates from player, crate, and target tiles to distinguish playable interior floor tiles (`CellType::FLOOR`) from surrounding void (`CellType::EMPTY`).
- **Snapshot-Based Undo History**: Before processing movement input each frame, `Level` captures a lightweight `LevelSnapshot` (player position/facing, crate coordinates, and move count). Successful moves push onto a bounded `std::vector<LevelSnapshot>` capped at 3 entries.
- **Automatic Relative Path Resolution**: Both textures/fonts and level files resolve across common working directory layouts (project root, `build/`, or `build/bin/`).

---

## Project Structure

```text
Crateful/
├── assets/                     # Game sprites, textures, UI packs, and Oxanium fonts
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
   *(If Raylib is already installed on your system, you can skip downloading it by passing `-DUSE_SYSTEM_RAYLIB=ON`.)*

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

### Option 2: Precompiled Releases

Check the [GitHub Releases](https://github.com/lightdev09/Crateful/releases) page for prepackaged Windows installers or builds once published.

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
