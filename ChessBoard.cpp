#include "../include/ChessBoard.hpp"
#include "../include/ChessPieces.hpp"
#include <iostream>
#include <iomanip>

ChessBoard::ChessBoard() : moveGraph(64, GraphType::CUSTOM) {
    portalSystem = std::make_shared<PortalSystem>();
    initializeBoard();
}

void ChessBoard::initializeBoard() {
    board.clear();
    // Initialize pawns
    for (int col = 0; col < BOARD_SIZE; ++col) {
        placePiece(coordinatesToPosition(1, col), std::make_shared<Pawn>(PieceColor::BLACK, coordinatesToPosition(1, col)));
        placePiece(coordinatesToPosition(6, col), std::make_shared<Pawn>(PieceColor::WHITE, coordinatesToPosition(6, col)));
    }

    // Initialize other pieces
    const char* backRank = "RNBQKBNR";
    for (int col = 0; col < BOARD_SIZE; ++col) {
        // Black pieces
        switch (backRank[col]) {
            case 'R': placePiece(coordinatesToPosition(0, col), std::make_shared<Rook>(PieceColor::BLACK, coordinatesToPosition(0, col))); break;
            case 'N': placePiece(coordinatesToPosition(0, col), std::make_shared<Knight>(PieceColor::BLACK, coordinatesToPosition(0, col))); break;
            case 'B': placePiece(coordinatesToPosition(0, col), std::make_shared<Bishop>(PieceColor::BLACK, coordinatesToPosition(0, col))); break;
            case 'Q': placePiece(coordinatesToPosition(0, col), std::make_shared<Queen>(PieceColor::BLACK, coordinatesToPosition(0, col))); break;
            case 'K': placePiece(coordinatesToPosition(0, col), std::make_shared<King>(PieceColor::BLACK, coordinatesToPosition(0, col))); break;
        }
        
        // White pieces
        switch (backRank[col]) {
            case 'R': placePiece(coordinatesToPosition(7, col), std::make_shared<Rook>(PieceColor::WHITE, coordinatesToPosition(7, col))); break;
            case 'N': placePiece(coordinatesToPosition(7, col), std::make_shared<Knight>(PieceColor::WHITE, coordinatesToPosition(7, col))); break;
            case 'B': placePiece(coordinatesToPosition(7, col), std::make_shared<Bishop>(PieceColor::WHITE, coordinatesToPosition(7, col))); break;
            case 'Q': placePiece(coordinatesToPosition(7, col), std::make_shared<Queen>(PieceColor::WHITE, coordinatesToPosition(7, col))); break;
            case 'K': placePiece(coordinatesToPosition(7, col), std::make_shared<King>(PieceColor::WHITE, coordinatesToPosition(7, col))); break;
        }
    }
    
    updateMoveGraph();
}

bool ChessBoard::placePiece(const std::string& position, std::shared_ptr<ChessPiece> piece) {
    if (!isPositionValid(position)) return false;
    board[position] = piece;
    return true;
}

bool ChessBoard::removePiece(const std::string& position) {
    if (!isPositionValid(position)) return false;
    return board.erase(position) > 0;
}

std::shared_ptr<ChessPiece> ChessBoard::getPiece(const std::string& position) const {
    auto it = board.find(position);
    return (it != board.end()) ? it->second : nullptr;
}

bool ChessBoard::isPositionValid(const std::string& position) const {
    if (position.length() != 2) return false;
    int row = position[1] - '1';
    int col = position[0] - 'a';
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

std::string ChessBoard::coordinatesToPosition(int row, int col) {
    // row: 0 (top, rank 8) to 7 (bottom, rank 1)
    char file = 'a' + col;
    char rank = '1' + (7 - row);
    return std::string(1, file) + std::string(1, rank);
}

std::pair<int, int> ChessBoard::positionToCoordinates(const std::string& position) {
    // position: e.g. "a2"
    int col = position[0] - 'a';
    int row = 7 - (position[1] - '1');
    return {row, col};
}

void ChessBoard::displayBoard() const {
    std::vector<std::string> portalColors = {
        "\033[1;35m", // Magenta
        "\033[1;36m", // Cyan
        "\033[1;33m", // Yellow
        "\033[1;32m", // Green
        "\033[1;34m", // Blue
        "\033[1;31m"  // Red
    };
    const auto& portalPairs = portalSystem ? portalSystem->getPortalPairs() : std::vector<PortalPair>{};
    for (int row = 0; row < BOARD_SIZE; ++row) {
        std::cout << 8 - row << " ";
        for (int col = 0; col < BOARD_SIZE; ++col) {
            std::string pos = coordinatesToPosition(row, col);
            auto piece = getPiece(pos);
            bool printed = false;
            if (piece) {
                std::cout << piece->getSymbol() << " ";
                printed = true;
            } else if (portalSystem) {
                // Find if this position is an entry or exit for any portal pair
                int pairIdx = -1;
                for (size_t i = 0; i < portalPairs.size(); ++i) {
                    if (portalPairs[i].entry == pos || portalPairs[i].exit == pos) {
                        pairIdx = static_cast<int>(i);
                        break;
                    }
                }
                if (pairIdx != -1) {
                    std::string color = portalColors[pairIdx % portalColors.size()];
                    std::cout << color << "O\033[0m ";
                    printed = true;
                }
            }
            if (!printed) {
                std::cout << ". ";
            }
        }
        std::cout << 8 - row << "\n";
    }
    std::cout << "  a b c d e f g h\n\n";
}

bool ChessBoard::isPositionEmpty(const std::string& position) const {
    return board.find(position) == board.end();
}

void ChessBoard::updateMoveGraph() {
    moveGraph = Graph<int>(64, GraphType::CUSTOM);
    
    // Add edges for all possible moves
    for (const auto& [pos, piece] : board) {
        auto validMoves = piece->getValidMoves(*this);
        for (const auto& move : validMoves) {
            int from = (pos[1] - '1') * 8 + (pos[0] - 'a');
            int to = (move[1] - '1') * 8 + (move[0] - 'a');
            moveGraph.addEdge(from, to, 1);
        }
    }
} 