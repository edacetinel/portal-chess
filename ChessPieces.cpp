#include "../include/ChessPieces.hpp"
#include "../include/ChessBoard.hpp"
#include <cmath>
#include "GameManager.hpp"

// ChessPiece base class implementation
ChessPiece::ChessPiece(PieceColor color, const std::string& position)
    : color(color), position(position), hasMoved(false) {}

void ChessPiece::setPosition(const std::string& newPosition) {
    position = newPosition;
    hasMoved = true;
}

// Pawn implementation
Pawn::Pawn(PieceColor color, const std::string& position)
    : ChessPiece(color, position) {}

std::vector<std::string> Pawn::getValidMoves(const ChessBoard& board) const {
    std::vector<std::string> moves;
    int direction = (color == PieceColor::WHITE) ? -1 : 1;
    int currentRow = 7 - (position[1] - '1');
    int currentCol = position[0] - 'a';
    
    // Forward move
    std::string forwardPos = ChessBoard::coordinatesToPosition(currentRow + direction, currentCol);
    if (board.isPositionValid(forwardPos) && board.isPositionEmpty(forwardPos)) {
        moves.push_back(forwardPos);
        
        // Double move from starting position
        if (!hasMoved) {
            std::string doubleForwardPos = ChessBoard::coordinatesToPosition(currentRow + 2 * direction, currentCol);
            if (board.isPositionValid(doubleForwardPos) && board.isPositionEmpty(doubleForwardPos)) {
                moves.push_back(doubleForwardPos);
            }
        }
    }
    
    // Capture moves
    for (int colOffset : {-1, 1}) {
        std::string capturePos = ChessBoard::coordinatesToPosition(currentRow + direction, currentCol + colOffset);
        if (board.isPositionValid(capturePos)) {
            auto piece = board.getPiece(capturePos);
            if (piece && piece->getColor() != color) {
                moves.push_back(capturePos);
            }
        }
    }
    
    return moves;
}

char Pawn::getSymbol() const {
    return (color == PieceColor::WHITE) ? 'P' : 'p';
}

std::string Pawn::getName() const {
    return "Pawn";
}

// Rook implementation
Rook::Rook(PieceColor color, const std::string& position)
    : ChessPiece(color, position) {}

std::vector<std::string> Rook::getValidMoves(const ChessBoard& board) const {
    std::vector<std::string> moves;
    int currentRow = 7 - (position[1] - '1');
    int currentCol = position[0] - 'a';
    
    // Directions: up, right, down, left
    const std::pair<int, int> directions[] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    
    for (const auto& [rowDir, colDir] : directions) {
        int row = currentRow + rowDir;
        int col = currentCol + colDir;
        
        while (row >= 0 && row < 8 && col >= 0 && col < 8) {
            std::string newPos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(newPos);
            
            if (!piece) {
                moves.push_back(newPos);
            } else {
                if (piece->getColor() != color) {
                    moves.push_back(newPos);
                }
                break;
            }
            
            row += rowDir;
            col += colDir;
        }
    }
    
    return moves;
}

char Rook::getSymbol() const {
    return (color == PieceColor::WHITE) ? 'R' : 'r';
}

std::string Rook::getName() const {
    return "Rook";
}

// Knight implementation
Knight::Knight(PieceColor color, const std::string& position)
    : ChessPiece(color, position) {}

std::vector<std::string> Knight::getValidMoves(const ChessBoard& board) const {
    std::vector<std::string> moves;
    int currentRow = 7 - (position[1] - '1');
    int currentCol = position[0] - 'a';
    
    const std::pair<int, int> offsets[] = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
        {1, -2}, {1, 2}, {2, -1}, {2, 1}
    };
    
    for (const auto& [rowOffset, colOffset] : offsets) {
        int newRow = currentRow + rowOffset;
        int newCol = currentCol + colOffset;
        
        if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
            std::string newPos = ChessBoard::coordinatesToPosition(newRow, newCol);
            auto piece = board.getPiece(newPos);
            
            if (!piece || piece->getColor() != color) {
                moves.push_back(newPos);
            }
        }
    }
    
    return moves;
}

char Knight::getSymbol() const {
    return (color == PieceColor::WHITE) ? 'N' : 'n';
}

std::string Knight::getName() const {
    return "Knight";
}

// Bishop implementation
Bishop::Bishop(PieceColor color, const std::string& position)
    : ChessPiece(color, position) {}

std::vector<std::string> Bishop::getValidMoves(const ChessBoard& board) const {
    std::vector<std::string> moves;
    int currentRow = 7 - (position[1] - '1');
    int currentCol = position[0] - 'a';
    
    // Directions: up-left, up-right, down-right, down-left
    const std::pair<int, int> directions[] = {{-1, -1}, {-1, 1}, {1, 1}, {1, -1}};
    
    for (const auto& [rowDir, colDir] : directions) {
        int row = currentRow + rowDir;
        int col = currentCol + colDir;
        
        while (row >= 0 && row < 8 && col >= 0 && col < 8) {
            std::string newPos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(newPos);
            
            if (!piece) {
                moves.push_back(newPos);
            } else {
                if (piece->getColor() != color) {
                    moves.push_back(newPos);
                }
                break;
            }
            
            row += rowDir;
            col += colDir;
        }
    }
    
    return moves;
}

char Bishop::getSymbol() const {
    return (color == PieceColor::WHITE) ? 'B' : 'b';
}

std::string Bishop::getName() const {
    return "Bishop";
}

// Queen implementation
Queen::Queen(PieceColor color, const std::string& position)
    : ChessPiece(color, position) {}

std::vector<std::string> Queen::getValidMoves(const ChessBoard& board) const {
    std::vector<std::string> moves;
    int currentRow = 7 - (position[1] - '1');
    int currentCol = position[0] - 'a';
    
    // Directions: all 8 directions
    const std::pair<int, int> directions[] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1}, {0, 1},
        {1, -1}, {1, 0}, {1, 1}
    };
    
    for (const auto& [rowDir, colDir] : directions) {
        int row = currentRow + rowDir;
        int col = currentCol + colDir;
        
        while (row >= 0 && row < 8 && col >= 0 && col < 8) {
            std::string newPos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(newPos);
            
            if (!piece) {
                moves.push_back(newPos);
            } else {
                if (piece->getColor() != color) {
                    moves.push_back(newPos);
                }
                break;
            }
            
            row += rowDir;
            col += colDir;
        }
    }
    
    return moves;
}

char Queen::getSymbol() const {
    return (color == PieceColor::WHITE) ? 'Q' : 'q';
}

std::string Queen::getName() const {
    return "Queen";
}

// King implementation
King::King(PieceColor color, const std::string& position)
    : ChessPiece(color, position) {}

std::vector<std::string> King::getValidMoves(const ChessBoard& board) const {
    std::vector<std::string> moves;
    int currentRow = 7 - (position[1] - '1');
    int currentCol = position[0] - 'a';
    
    // All 8 surrounding squares
    for (int rowOffset = -1; rowOffset <= 1; ++rowOffset) {
        for (int colOffset = -1; colOffset <= 1; ++colOffset) {
            if (rowOffset == 0 && colOffset == 0) continue;
            
            int newRow = currentRow + rowOffset;
            int newCol = currentCol + colOffset;
            
            if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                std::string newPos = ChessBoard::coordinatesToPosition(newRow, newCol);
                auto piece = board.getPiece(newPos);
                
                if (!piece || piece->getColor() != color) {
                    moves.push_back(newPos);
                }
            }
        }
    }
    
    // Castling logic
    if (!hasMoved && (position == "e1" || position == "e8")) {
        int row = currentRow;
        // King-side castling
        std::string rookPos = ChessBoard::coordinatesToPosition(row, 7);
        auto rook = board.getPiece(rookPos);
        if (rook && rook->getName() == "Rook" && !rook->getHasMoved()) {
            bool pathClear = true;
            for (int col = currentCol + 1; col < 7; ++col) {
                if (!board.isPositionEmpty(ChessBoard::coordinatesToPosition(row, col))) {
                    pathClear = false;
                    break;
                }
            }
            if (pathClear) {
                moves.push_back(ChessBoard::coordinatesToPosition(row, currentCol + 2));
            }
        }
        // Queen-side castling
        rookPos = ChessBoard::coordinatesToPosition(row, 0);
        rook = board.getPiece(rookPos);
        if (rook && rook->getName() == "Rook" && !rook->getHasMoved()) {
            bool pathClear = true;
            for (int col = currentCol - 1; col > 0; --col) {
                if (!board.isPositionEmpty(ChessBoard::coordinatesToPosition(row, col))) {
                    pathClear = false;
                    break;
                }
            }
            if (pathClear) {
                moves.push_back(ChessBoard::coordinatesToPosition(row, currentCol - 2));
            }
        }
    }
    
    return moves;
}

char King::getSymbol() const {
    return (color == PieceColor::WHITE) ? 'K' : 'k';
}

std::string King::getName() const {
    return "King";
}

// CustomPiece implementation
CustomPiece::CustomPiece(PieceColor color, const std::string& position, const Movement& move, const SpecialAbilities& abil)
    : ChessPiece(color, position), movement(move), abilities(abil) {}

std::vector<std::string> CustomPiece::getValidMoves(const ChessBoard& board) const {
    std::vector<std::string> moves;
    int currentRow = 7 - (position[1] - '1');
    int currentCol = position[0] - 'a';

    // Forward/backward
    for (int dir : {-1, 1}) {
        for (int i = 1; i <= movement.forward; ++i) {
            int row = currentRow + dir * i * (color == PieceColor::WHITE ? -1 : 1);
            if (row < 0 || row >= 8) break;
            std::string newPos = ChessBoard::coordinatesToPosition(row, currentCol);
            if (!board.isPositionValid(newPos)) break;
            auto piece = board.getPiece(newPos);
            if (!piece) moves.push_back(newPos);
            else {
                if (piece->getColor() != color) moves.push_back(newPos);
                break;
            }
        }
    }
    // Sideways
    for (int dir : {-1, 1}) {
        for (int i = 1; i <= movement.sideways; ++i) {
            int col = currentCol + dir * i;
            if (col < 0 || col >= 8) break;
            std::string newPos = ChessBoard::coordinatesToPosition(currentRow, col);
            if (!board.isPositionValid(newPos)) break;
            auto piece = board.getPiece(newPos);
            if (!piece) moves.push_back(newPos);
            else {
                if (piece->getColor() != color) moves.push_back(newPos);
                break;
            }
        }
    }
    // Diagonal
    for (int rowDir : {-1, 1}) {
        for (int colDir : {-1, 1}) {
            for (int i = 1; i <= movement.diagonal; ++i) {
                int row = currentRow + rowDir * i;
                int col = currentCol + colDir * i;
                if (row < 0 || row >= 8 || col < 0 || col >= 8) break;
                std::string newPos = ChessBoard::coordinatesToPosition(row, col);
                if (!board.isPositionValid(newPos)) break;
                auto piece = board.getPiece(newPos);
                if (!piece) moves.push_back(newPos);
                else {
                    if (piece->getColor() != color) moves.push_back(newPos);
                    break;
                }
            }
        }
    }
    // L-shape (knight-like)
    if (movement.l_shape) {
        const std::pair<int, int> offsets[] = {
            {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
            {1, -2}, {1, 2}, {2, -1}, {2, 1}
        };
        for (const auto& [rowOffset, colOffset] : offsets) {
            int newRow = currentRow + rowOffset;
            int newCol = currentCol + colOffset;
            if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                std::string newPos = ChessBoard::coordinatesToPosition(newRow, newCol);
                auto piece = board.getPiece(newPos);
                if (!piece || piece->getColor() != color) {
                    moves.push_back(newPos);
                }
            }
        }
    }
    return moves;
}

char CustomPiece::getSymbol() const {
    return (color == PieceColor::WHITE) ? 'C' : 'c';
}

std::string CustomPiece::getName() const {
    return "Custom";
} 