#include "../include/MoveValidator.hpp"
#include <queue>
#include <unordered_set>
#include "GameManager.hpp"

MoveValidator::MoveValidator(const ChessBoard& board, const PortalSystem& portalSystem)
    : board(board), portalSystem(portalSystem), moveGraph(64, GraphType::CUSTOM) {
    updateMoveGraph();
}

bool MoveValidator::isValidMove(const std::string& from, const std::string& to) const {
    auto piece = board.getPiece(from);
    if (!piece) return false;
    // Check if the move is in the piece's valid moves
    auto validMoves = piece->getValidMoves(board);
    if (std::find(validMoves.begin(), validMoves.end(), to) != validMoves.end()) {
        return true;
    }
    // Check if it's a portal move
    if (portalSystem.isPortalEntry(from) && portalSystem.isPortalEntry(to)) {
        return portalSystem.canUsePortal(from);
    }
    return false;
}

std::vector<std::string> MoveValidator::getValidMoves(const std::string& position) const {
    auto piece = board.getPiece(position);
    if (!piece) return {};
    std::vector<std::string> moves = piece->getValidMoves(board);
    // Add portal moves if available
    if (portalSystem.isPortalEntry(position) && portalSystem.canUsePortal(position)) {
        std::string linkedPortal = portalSystem.getLinkedExit(position);
        if (!linkedPortal.empty()) {
            moves.push_back(linkedPortal);
        }
    }
    return moves;
}

std::vector<std::string> MoveValidator::findPath(const std::string& from, const std::string& to) const {
    std::vector<std::string> path;
    std::queue<std::string> queue;
    std::unordered_map<std::string, std::string> parent;
    
    queue.push(from);
    parent[from] = "";
    
    while (!queue.empty()) {
        std::string current = queue.front();
        queue.pop();
        
        if (current == to) {
            // Reconstruct path
            while (current != from) {
                path.push_back(current);
                current = parent[current];
            }
            path.push_back(from);
            std::reverse(path.begin(), path.end());
            return path;
        }
        
        // Get all valid moves from current position
        auto moves = getValidMoves(current);
        for (const auto& move : moves) {
            if (parent.find(move) == parent.end()) {
                parent[move] = current;
                queue.push(move);
            }
        }
    }
    
    return path;  // Empty if no path found
}

bool MoveValidator::isPathValid(const std::vector<std::string>& path) const {
    if (path.size() < 2) return false;
    
    for (size_t i = 0; i < path.size() - 1; ++i) {
        if (!isValidMove(path[i], path[i + 1])) {
            return false;
        }
    }
    
    return true;
}

bool MoveValidator::isCastlingValid(const std::string& kingPos, const std::string& rookPos) const {
    auto king = std::dynamic_pointer_cast<King>(board.getPiece(kingPos));
    auto rook = std::dynamic_pointer_cast<Rook>(board.getPiece(rookPos));
    
    if (!king || !rook || king->getHasMoved() || rook->getHasMoved()) {
        return false;
    }
    
    // Check if path between king and rook is clear
    int kingCol = kingPos[0] - 'a';
    int rookCol = rookPos[0] - 'a';
    int row = kingPos[1] - '1';
    
    int start = std::min(kingCol, rookCol) + 1;
    int end = std::max(kingCol, rookCol);
    
    for (int col = start; col < end; ++col) {
        std::string pos = ChessBoard::coordinatesToPosition(row, col);
        if (!board.isPositionEmpty(pos)) {
            return false;
        }
    }
    
    return true;
}


bool MoveValidator::isPortalMoveValid(const std::string& from, const std::string& to) const {
    return portalSystem.isPortalEntry(from) && 
           portalSystem.isPortalEntry(to) && 
           portalSystem.canUsePortal(from);
}

bool MoveValidator::isInCheck(PieceColor color) const {
    // Find the king
    std::string kingPos;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            std::string pos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(pos);
            if (piece && piece->getColor() == color) {
                if (auto king = std::dynamic_pointer_cast<King>(piece)) {
                    kingPos = pos;
                    break;
                }
            }
        }
    }
    
    // Check if any opponent piece can capture the king
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            std::string pos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(pos);
            if (piece && piece->getColor() != color) {
                auto moves = piece->getValidMoves(board);
                if (std::find(moves.begin(), moves.end(), kingPos) != moves.end()) {
                    return true;
                }
            }
        }
    }
    
    return false;
}

bool MoveValidator::isCheckmate(PieceColor color) const {
    if (!isInCheck(color)) return false;
    // Try all possible moves for all pieces of the given color
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            std::string pos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(pos);
            if (piece && piece->getColor() == color) {
                auto moves = piece->getValidMoves(board);
                for (const auto& move : moves) {
                    // Make a copy of the board and piece for simulation
                    ChessBoard boardCopy = board;
                    auto pieceCopy = boardCopy.getPiece(pos);
                    auto originalPiece = boardCopy.getPiece(move);
                    boardCopy.removePiece(move);
                    pieceCopy->setPosition(move);
                    boardCopy.placePiece(move, pieceCopy);
                    boardCopy.removePiece(pos);
                    MoveValidator validator(boardCopy, portalSystem);
                    bool stillInCheck = validator.isInCheck(color);
                    // If not in check, not checkmate
                    if (!stillInCheck) {
                        return false;
                    }
                }
            }
        }
    }
    return true;  // No moves get out of check
}

void MoveValidator::updateMoveGraph() {
    moveGraph = Graph<int>(64, GraphType::CUSTOM);
    
    // Add edges for all possible moves
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            std::string pos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(pos);
            if (piece) {
                auto moves = piece->getValidMoves(board);
                for (const auto& move : moves) {
                    int from = row * 8 + col;
                    int to = (move[1] - '1') * 8 + (move[0] - 'a');
                    moveGraph.addEdge(from, to, 1);
                }
            }
        }
    }
    
    // Add portal edges
    auto portalPositions = portalSystem.getAllPortalEntries();
    if (portalPositions.size() == 2) {
        int from = (portalPositions[0][1] - '1') * 8 + (portalPositions[0][0] - 'a');
        int to = (portalPositions[1][1] - '1') * 8 + (portalPositions[1][0] - 'a');
        moveGraph.addEdge(from, to, 1);
        moveGraph.addEdge(to, from, 1);
    }
} 