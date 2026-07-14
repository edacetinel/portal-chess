#ifndef MOVEVALIDATOR_HPP
#define MOVEVALIDATOR_HPP

#include <string>
#include <vector>
#include "ChessBoard.hpp"
#include "PortalSystem.hpp"
#include "Graph.hpp"
#include "ChessPieces.hpp"

class MoveValidator {
private:
    const ChessBoard& board;
    const PortalSystem& portalSystem;
    Graph<int> moveGraph;

public:
    MoveValidator(const ChessBoard& board, const PortalSystem& portalSystem);
    ~MoveValidator() = default;

    // Move validation
    bool isValidMove(const std::string& from, const std::string& to) const;
    std::vector<std::string> getValidMoves(const std::string& position) const;
    
    // Path finding
    std::vector<std::string> findPath(const std::string& from, const std::string& to) const;
    bool isPathValid(const std::vector<std::string>& path) const;
    
    // Special move validation
    bool isCastlingValid(const std::string& kingPos, const std::string& rookPos) const;
    bool isPortalMoveValid(const std::string& from, const std::string& to) const;
    
    // Check detection
    bool isInCheck(PieceColor color) const;
    bool isCheckmate(PieceColor color) const;
    
    // Graph operations
    void updateMoveGraph();
    const Graph<int>& getMoveGraph() const { return moveGraph; }
};

#endif // MOVEVALIDATOR_HPP 