# RetroChess

A plugin to play chess in RetroShare, with your friends and contacts, with no
game server. It also plays Connect Four and Backgammon.

![RetroChess](screenshot/screenshot.png)

This repository is a fork of [RetroShare/RetroChess](https://github.com/RetroShare/RetroChess).
Its branch `feature/retroshare-cmake-targets` is the RetroChess of
[RetroShare Bleeding Edge](https://github.com/jolavillette/RetroShare): its packages already
contain it, there is nothing to install.

## Branches

| Branch | Content |
|---|---|
| `feature/retroshare-cmake-targets` | the RetroChess of Bleeding Edge: `main` and our changes |
| `fix/...` | one branch per change |
| `main` | the official branch it follows |

## Features

- **Play with RetroShare friends and contacts**: Challenge players from the chess player list or a RetroShare chat, with secure GXS tunnels for identity-based games.
- **Player profiles and presence**: Choose your chess identity, manage contacts, and see who is available, playing, busy, or offline.
- **Open challenges**: Advertise that you are looking for a game with your preferred time control.
- **Flexible time controls**: Play unlimited games or timed games with a per-move increment.
- **Chess rules and game controls**: Legal move validation, castling, en passant, pawn promotion, checkmate, stalemate, draw offers and claims, and resignation.
- **Fair endings**: Games can be aborted until both players have moved; leaving later counts as a loss, and you can claim the win when your opponent disappears.
- **Interactive board**: Click or drag pieces to move, with legal move hints, last-move highlighting, check indicators, and a move list with piece icons.
- **Customizable appearance and sounds**: Choose board themes and piece sets, flip the board, and configure sounds.
- **Live spectating**: Watch ongoing games and see the spectators connected through you.
- **Game history and replay**: Save completed games and review them move by move.
- **PGN export**: Export games for use in external chess tools.
- **Glicko-2 ratings and leaderboard**: Track player ratings with provisional status and rating reliability information.
- **Decentralized result verification**: Exchange signed game receipts and synchronize results between peers without a central leaderboard server.

## Build

RetroChess is built with RetroShare, from the folder `plugins/RetroChess` of its
sources. In your copy of RetroShare Bleeding Edge:

    git clone -b feature/retroshare-cmake-targets https://github.com/jolavillette/RetroChess.git plugins/RetroChess

Then follow [the guide of RetroShare](https://github.com/jolavillette/RetroShare/blob/bleeding-edge/BUILD-cmake.md),
for Linux, macOS and Windows: its options `-DRS_PLUGINS=ON -DRS_PLUGIN_RETROCHESS=ON`
build the plugin and put it in the package.

## Usage

Click the **RetroChess** icon in the main bar of RetroShare, or the chess button of
a chat window.

### 1. Chess Players & Invitations
- **Managing Contacts**: Add players by their GXS ID or import them from your RetroShare contacts list. Past opponents are automatically remembered. Removing a chess contact does not remove the underlying RetroShare contact.
- **Online Presence & Status**:
  - 🟢 **Available**: Online and ready to play. Right-click or click **Invite** to send a game challenge.
  - 🔵 **Playing**: Currently playing another chess match.
  - 🟠 **Busy**: Online, but has set their status to busy.
  - ⚪ **Offline / Unreachable**: Offline contact.
- **Chess Profile**: Click the **Chess profile** button to select your active identity for chess games. Check the **Busy** box if you wish to temporarily decline new game invites.

---

### 2. Playing Games & Game History
- **Live Match Features**:
  - Figurine chess notation with piece vector icons in the moves list table.
  - Move highlighting (last moves, legal move hints, and check indicators).
  - Customizable board themes, piece sets, board flip, and sounds in **Settings** (gear icon).
- **Game History Tab**:
  - Automatically saves every finished game with opponent results, and timestamps.
  - **Review**: Step forwards and backwards through moves in completed games.
  - **Export PGN**: Export games to standard Portable Game Notation (.pgn) for replay and analysis in external chess engines and tools.

---

### 3. Leaderboard & Ratings
- **Glicko-2 Rating System**:
  - Every player starts with a base rating of **1500** (Rating Deviation: 350, Volatility: 0.06).
  - Players remain *Provisional* until completing at least 10 games with an RD at or below 110.
  - Hovering over the **Rating** or **RD** column displays detailed tooltips explaining rating reliability and games played.
- **Decentralized Verification**:
  - Completed GXS games exchange cryptographically signed receipts between players over secure GXS tunnels.
  - Receipts synchronize automatically between players and connected peers (gossip sync) without central servers.
  - Conflicting claims are safely excluded, and duplicate receipts cannot count twice.

## Documents

- [docs/DistributionGuide.md](docs/DistributionGuide.md): how the code is organised
- [docs/MsgProtocol.md](docs/MsgProtocol.md): the messages between two players
- [docs/CodeStyle.md](docs/CodeStyle.md): the style of the code
- [backgammon/README.md](backgammon/README.md): Backgammon

## Credits

Based on [chozabu/RetroChess](https://github.com/chozabu/RetroChess) and
[Texas-C/RetroChess](https://github.com/Texas-C/RetroChess). Licence:
[AGPL-3.0](LICENSE).
