# Knucklebones Dice Game

An in-progress, single-player dice game built with **Unreal Engine 5.7, C++, and UMG**, inspired by the Knucklebones minigame in *Cult of the Lamb*.

This is my independent personal portfolio project. I built the gameplay and UI implementation from scratch to demonstrate my approach to game rules, turn management, AI decision-making, and event-driven interface updates.

**Developer:** Lim Fang Chun  
**Status:** Work in progress  
**Mode:** Player versus AI

## Gameplay Video

[▶ Watch the gameplay demo on YouTube](https://www.youtube.com/watch?v=OrkJLReLGo0)
[![Watch the Knucklebones gameplay demo](https://img.youtube.com/vi/OrkJLReLGo0/hqdefault.jpg)](https://www.youtube.com/watch?v=OrkJLReLGo0)

## My Contribution

I designed and implemented the project's technical structure and code, including:

- Board-state representation and dice-placement validation.
- Player and AI turn progression.
- Opponent-dice removal and scoring rules.
- A heuristic-based AI opponent.
- Match completion and restart logic.
- UMG widget behaviour and gameplay–UI integration.
- Delegate-based communication between gameplay systems and the interface.

The game rules are inspired by an existing game; the technical implementation is my own personal work.

## Gameplay

Each side has a board containing three columns, with room for three dice per column.

1. The player receives a randomly rolled die.
2. The player selects a column with an available slot.
3. Placing a die removes matching dice from the opponent's corresponding column.
4. The AI takes its turn if the match has not ended.
5. The match ends when either board contains nine dice after resolving a move.
6. The side with the higher total score wins; equal scores result in a draw.

Matching dice within a column multiply their scoring contribution:

**Score for each dice value = value × matching count²**

For example, a column containing `3, 3, 5` scores:

- Two threes: `3 × 2² = 12`
- One five: `5 × 1² = 5`
- Total: **17**

## Implemented Features

### Gameplay Systems

- Random dice rolls.
- Column-capacity and dice-value validation.
- Turn-based player and AI actions.
- Removal of matching opponent dice.
- Column and total-score calculation.
- Win, loss, and draw result display.
- Match restart.

### AI Opponent

The AI uses a simple priority-based strategy:

1. Choose a legal column that removes the most matching opponent dice.
2. Otherwise, favour a column containing matching AI dice.
3. Otherwise, choose a random available column.

This is a heuristic opponent rather than a search-based or optimal player.

### User Interface

- Player and AI boards.
- Dice-face display.
- Clickable player columns.
- Per-column and total scores.
- Match-result display and restart interaction.
- Event-driven updates through Unreal multicast delegates.

## Code Structure

| Class | Responsibility |
|---|---|
| `AKDGGameMode` | Initialises the turn manager and connects the AI controller |
| `AKDGTurnManager` | Stores board state and handles rules, turns, scoring, and match lifecycle |
| `AKDGAIController` | Selects a legal column using the AI's move priorities |
| `AKDGMainHUD` | Creates the main widget and connects gameplay and UI delegates |
| `UKDGGameBoardWidget` | Coordinates the boards, dice displays, scores, and match result |
| `UKDGBoardGridWidget` | Manages the board's column widgets |
| `UKDGGridColumnWidget` | Handles column selection, dice slots, and column scores |
| `UKDGDiceSlotWidget` | Displays an individual die |
| `UKDGDiceVisualDataAsset` | Provides dice-face visual data |

### Gameplay and UI Communication

The turn manager maintains the gameplay state. Widgets display that state and send user actions back through delegates.

```text
Player selects a column
    → UI broadcasts the selected column
    → Turn manager validates and resolves the move
    → Turn manager broadcasts board and score updates
    → Widgets refresh their presentation
```

The HUD binds these connections during setup and removes its delegate bindings during teardown.

## Code Highlights

- [Turn management, rules, and scoring](Source/KnucklebonesDiceGame/Core/KDGTurnManager.cpp)
- [AI move selection](Source/KnucklebonesDiceGame/Characters/KDGAIController.cpp)
- [Gameplay–UI connections](Source/KnucklebonesDiceGame/UI/KDGMainHUD.cpp)
- [Game-board UI behaviour](Source/KnucklebonesDiceGame/UI/KDGGameBoardWidget.cpp)

## Opening the Project

### Requirements

- Unreal Engine **5.7**.
- A compatible C++ development toolchain.
- On Windows, Visual Studio with the Unreal C++ development components installed.

### Setup

1. Clone or download this repository.
2. Generate project files for `KnucklebonesDiceGame.uproject`.
3. Build the `KnucklebonesDiceGameEditor` target using the Development Editor configuration.
4. Open `KnucklebonesDiceGame.uproject`.
5. Open `Content/Maps/L_Main` if it is not already loaded.
6. Start Play in Editor.

### Controls

- **Mouse:** Select a column to place the current die.
- **Restart button:** Start a new match.

## Current Scope

This project currently focuses on the local player-versus-AI gameplay loop and its UI.

It remains a work in progress. The current AI uses immediate move priorities rather than evaluating future turns, and the source does not include automated gameplay tests.

## Credits

- **Programming and technical implementation:** Lim Fang Chun.
- **Gameplay inspiration:** Knucklebones from *Cult of the Lamb*.

<!-- Add attribution for any externally sourced visual, audio, or other assets used in the project. -->

## Contact

- Email: [fangchun98@gmail.com](mailto:fangchun98@gmail.com)
- Portfolio: [chun98.itch.io](https://chun98.itch.io/)
- LinkedIn: [Lim Fang Chun](https://www.linkedin.com/in/lim-fang-chun-a1856096)
