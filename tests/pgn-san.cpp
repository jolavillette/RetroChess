// PGN export test: SAN of ChessPosition::san() on hand-made positions, the
// game window's long notation read back by moveFromLongNotation(), and the
// whole file written by ChessGameHistory::toPgn(). The runner (pgn-san.py)
// builds it with the production sources and stubs for their RetroShare headers.
#include "gui/ChessGameHistory.h"
#include "gui/ChessPosition.h"

#include <QStringList>
#include <iostream>

static int failures = 0;

static void expect(const QString &got, const QString &wanted, const char *what)
{
	if (got == wanted) return;
	++failures;
	std::cerr << "FAIL " << what << ": got \"" << got.toStdString()
	          << "\", wanted \"" << wanted.toStdString() << "\"" << std::endl;
}

static QString sanOf(const QString &fen, const QString &uci)
{
	ChessPosition position;
	QString error;
	if (!position.loadFen(fen, &error)) return "bad FEN: " + error;
	return position.san(ChessMove::fromUci(uci));
}

static QString movetext(const QStringList &moves, const QString &result = "*")
{
	ChessGameRecord game;
	game.moves = moves;
	game.result = result;
	const QString pgn = ChessGameHistory::toPgn(game);
	return pgn.mid(pgn.indexOf("\n\n") + 2).trimmed();
}

int main()
{
	const QString start = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
	expect(sanOf(start, "e2e4"), "e4", "pawn push");
	expect(sanOf(start, "g1f3"), "Nf3", "knight move");
	expect(sanOf(start, "e2e5"), "", "illegal move");

	// Disambiguation: by file, by rank, by both; a pinned piece does not count.
	const QString knights = "4k3/8/8/8/8/5N2/8/1N2K3 w - - 0 1";
	expect(sanOf(knights, "b1d2"), "Nbd2", "file disambiguation");
	expect(sanOf(knights, "f3d2"), "Nfd2", "file disambiguation");
	const QString rooks = "4k3/8/8/R7/8/8/8/R3K3 w - - 0 1";
	expect(sanOf(rooks, "a1a3"), "R1a3", "rank disambiguation");
	expect(sanOf(rooks, "a5a3"), "R5a3", "rank disambiguation");
	const QString queens = "K7/8/k7/8/4Q2Q/8/8/7Q w - - 0 1";
	expect(sanOf(queens, "h4e1"), "Qh4e1", "file and rank disambiguation");
	expect(sanOf(queens, "e4e1"), "Qee1", "file disambiguation among three");
	expect(sanOf(queens, "h1e1"), "Q1e1", "rank disambiguation among three");
	expect(sanOf("4k3/8/8/b7/8/8/3N4/4K1N1 w - - 0 1", "g1f3"), "Nf3", "pinned knight");

	// Captures, en passant, promotions, castling, check and mate.
	expect(sanOf("4k3/8/8/3p4/4P3/8/8/4K3 w - - 0 1", "e4d5"), "exd5", "pawn capture");
	expect(sanOf("4k3/8/8/4p3/8/5N2/8/4K3 w - - 0 1", "f3e5"), "Nxe5", "piece capture");
	expect(sanOf("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1", "e5d6"), "exd6", "en passant");
	expect(sanOf("3r3k/4P3/8/8/8/8/8/4K3 w - - 0 1", "e7d8q"), "exd8=Q+", "capture promotion with check");
	expect(sanOf("3r3k/4P3/8/8/8/8/8/4K3 w - - 0 1", "e7e8n"), "e8=N", "under-promotion");
	const QString castle = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
	expect(sanOf(castle, "e1g1"), "O-O", "short castling");
	expect(sanOf(castle, "e1c1"), "O-O-O", "long castling");
	expect(sanOf("r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1", "e8c8"), "O-O-O", "black long castling");
	expect(sanOf("5k2/8/8/8/8/8/8/4K2R w K - 0 1", "e1g1"), "O-O+", "castling with check");
	expect(sanOf("rnbqkbnr/pppp1ppp/8/4p3/6P1/5P2/PPPPP2P/RNBQKBNR b KQkq - 0 2", "d8h4"),
	       "Qh4#", "mate");

	// The window's long notation, read back from a position.
	ChessPosition position;
	expect(position.moveFromLongNotation("Ng1-f3").uci(), "g1f3", "long notation");
	expect(position.moveFromLongNotation("Hg1-f3").uci(), "g1f3", "long notation, H for knight");
	expect(QString::number(position.moveFromLongNotation("Bg1-f3").from), "-1", "wrong piece letter");
	expect(QString::number(position.moveFromLongNotation("e2xe4").from), "-1", "capture marker without capture");
	expect(QString::number(position.moveFromLongNotation("e2-e5").from), "-1", "illegal move");

	// Whole games.
	expect(movetext({"e2-e4", "e7-e5", "Ng1-f3", "Nb8-c6", "Bf1-c4", "Ng8-f6", "O-O", "Bf8-c5"}),
	       "1. e4 e5 2. Nf3 Nc6 3. Bc4 Nf6 4. O-O Bc5 *", "opening");
	expect(movetext({"e2-e4", "e7-e5", "Bf1-c4", "Nb8-c6", "Qd1-h5", "Ng8-f6", "Qh5xf7"}, "1-0"),
	       "1. e4 e5 2. Bc4 Nc6 3. Qh5 Nf6 4. Qxf7# 1-0", "scholar's mate");
	expect(movetext({"e2-e4", "d7-d5", "e4xd5", "c7-c5", "d5xc6", "Ng8-f6", "c6xb7", "Ke8-d7",
	                 "b7xa8=Q", "Kd7-c7"}),
	       "1. e4 d5 2. exd5 c5 3. dxc6 Nf6 4. cxb7 Kd7 5. bxa8=Q Kc7 *",
	       "en passant and promotion");
	expect(movetext({"e2-e4", "e2-e4", "e7-e5"}, "0-1"),
	       "1. e4 {Moves that could not be replayed: e2-e4 e7-e5} 0-1", "unreadable moves");
	expect(movetext({}, "1/2-1/2"), "1/2-1/2", "no moves");
	expect(movetext({"e2-e4"}, "aborted"), "1. e4 *", "unknown result");

	// Seven Tag Roster in order, escaped names, lines of at most 79 characters.
	ChessGameRecord game;
	game.startedAt = QDateTime(QDate(2026, 12, 16), QTime(12, 0));
	game.whitePlayer = "Alice \"bench\"";
	game.blackPlayer = "Bob\\";
	game.result = "*";
	for (int round = 0; round < 20; ++round)
		game.moves << "Ng1-f3" << "Ng8-f6" << "Nf3-g1" << "Nf6-g8";
	const QString pgn = ChessGameHistory::toPgn(game);
	expect(pgn.left(pgn.indexOf("\n\n")),
	       "[Event \"RetroChess game\"]\n[Site \"?\"]\n[Date \"2026.12.16\"]\n[Round \"-\"]\n"
	       "[White \"Alice \\\"bench\\\"\"]\n[Black \"Bob\\\\\"]\n[Result \"*\"]",
	       "tags");
	for (const QString &line : pgn.split('\n'))
		if (line.size() > 79) expect(line, "a line of at most 79 characters", "line length");
	expect(QString(pgn).replace('\n', ' ').trimmed().right(13), "40. Ng1 Ng8 *", "every move kept");

	if (failures) {
		std::cerr << failures << " failure(s)" << std::endl;
		return 1;
	}
	std::cout << "pgn-san: all tests passed" << std::endl;
	return 0;
}
