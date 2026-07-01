# 🏏 Cricket Statistics Management System
A console-based cricket player database and statistics tool built in C, developed as a first-semester project at PIEAS.
## 📋 Overview

This program stores detailed batting and bowling statistics for 25 international cricket players across all three formats (ODI, T20, TEST), and lets users look up individual player stats, search by name or jersey number, and generate a full side-by-side comparison between any two players.
## ✨ Features:
- 🔍 **Search by name** — look up any player and view their complete stats
- 🔢 **Search by jersey number** — alternate lookup method
- ⚔️ **Player comparison** — full side-by-side batting and bowling breakdown across ODI, T20, and TEST formats
- 📊 **Format-wise statistics** — separate batting stats (runs, matches, average, strike rate, 50s, 100s) and bowling stats (wickets, matches, economy) for each format
- 🎨 **Colored terminal UI** — ANSI color codes used throughout for a clean, readable console interface
- 🗂️ **25-player database** covering batsmen, bowlers, and all-rounders from multiple countries
## 🛠️ Tech Stack
- **Language:** C
- **Core concepts:** `struct` and nested struct arrays, string handling (`strcasecmp`, `strncpy`), formatted console output, menu-driven program flow
## 🏗️ How It Works
Player data is modeled using two core structs:
typedef struct {
    int matches, runs, fifties, hundreds;
    float strikeRate;
} BattingStats;
typedef struct {
    int matches, wickets;
    float economy;
} BowlingStats;
Each `Player` struct holds batting and bowling stats for all three formats using fixed-size arrays (`bat[3]`, `bowl[3]`), indexed as ODI, T20, and TEST. A helper function (`addPlayer`) initializes each player, and dedicated search functions (`searchByName`, `searchByJersey`) locate players in the database using case-insensitive string comparison.
The main menu offers four options:
1. Search Player by Name
2. Search Player by Jersey Number
3. Compare Two Players
4. Exit
## 🎯 What I Learned

- Organizing real-world data using structs and arrays of structs
- Writing reusable functions for search and display logic
- Formatting readable console output with ANSI colors and aligned columns
- Building a menu-driven program with clean, logical control flow
## 🚧 Status

Actively evolving — more features are being added over time (e.g. file-based persistence, more players, additional stat categories).

## 💬 Feedback

Suggestions and feedback are always welcome! Feel free to open an issue or reach out.
