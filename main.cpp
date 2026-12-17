#include <array>
#include <boost/range/adaptor/reversed.hpp>
#include <cstddef>
#include <iostream>
#include <magic_enum/magic_enum.hpp>
#include <utility>

const unsigned int WHITE_PAWN_ROW{1};
const unsigned int BLACK_PAWN_ROW{6};

enum class Color { WHITE, BLACK };

enum class Piecetype { NONE, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

struct Piece {
    Color color;
    Piecetype piecetype;
};

struct Field {
    unsigned int row;
    char column;
    Piece piece;
};

using Board = std::array<std::array<Field, 8>, 8>;

void printBoard(const Board& board, bool viewmode) {
    if (viewmode == 0) {
        for (const auto& row : boost::adaptors::reverse(board)) {
            std::cout << "\n";
            for (const auto& field : boost::adaptors::reverse(row)) {
                std::cout << magic_enum::enum_name(field.piece.piecetype)
                          << "\t";
            }
        }
    }

    if (viewmode == 1) {
        for (const auto& row : board) {
            std::cout << "\n";
            for (const auto& field : row) {
                std::cout << magic_enum::enum_name(field.piece.piecetype)
                          << "\t";
            }
        }
    }
}

bool selection_evaluation() {
    std::string field;
    std::cin >> field;

    if (field.size() != 2 ||
        field[0] < 'a' || field[0] > 'h' ||
        field[1] < '1' || field[1] > '8') {
        std::cout << "Invalid field selection\n";
        return false;
    }

    return true;
}

Board updateBoard(const Board& board, const Field& source,
                  const Field& dest) {
    Board updatedBoard = board;

    auto it1 = std::find(updatedBoard.begin(), updatedBoard.end(), source);
    auto it2 = std::find(updatedBoard.begin(), updatedBoard.end(), dest);

    if (it1 != updatedBoard.end() && it2 != updatedBoard.end()) {
        std::swap(*it1, *it2);
    }

    return updatedBoard;
}

int main() {
    Board board{};

    board[0][0].piece = {Color::WHITE, Piecetype::ROOK};
    board[0][1].piece = {Color::WHITE, Piecetype::KNIGHT};
    board[0][2].piece = {Color::WHITE, Piecetype::BISHOP};
    board[0][3].piece = {Color::WHITE, Piecetype::QUEEN};
    board[0][4].piece = {Color::WHITE, Piecetype::KING};
    board[0][5].piece = {Color::WHITE, Piecetype::BISHOP};
    board[0][6].piece = {Color::WHITE, Piecetype::KNIGHT};
    board[0][7].piece = {Color::WHITE, Piecetype::ROOK};

    for (int i = 0; i < board[1].size(); ++i) {
        board[WHITE_PAWN_ROW][i].piece = {Color::WHITE, Piecetype::PAWN};
    }

    for (int i = 0; i < board[1].size(); ++i) {
        board[BLACK_PAWN_ROW][i].piece = {Color::BLACK, Piecetype::PAWN};
    }

    board[7][0].piece = {Color::BLACK, Piecetype::ROOK};
    board[7][1].piece = {Color::BLACK, Piecetype::KNIGHT};
    board[7][2].piece = {Color::BLACK, Piecetype::BISHOP};
    board[7][3].piece = {Color::BLACK, Piecetype::QUEEN};
    board[7][4].piece = {Color::BLACK, Piecetype::KING};
    board[7][5].piece = {Color::BLACK, Piecetype::BISHOP};
    board[7][6].piece = {Color::BLACK, Piecetype::KNIGHT};
    board[7][7].piece = {Color::BLACK, Piecetype::ROOK};

    printBoard(board, 0);

    selection_evaluation();

    return 0;
}
