#ifndef CHESSBOARD_HPP
#define CHESSBOARD_HPP

#include <unordered_map>
#include <string>
#include "Graph.hpp"
#include "PortalSystem.hpp"

class ChessPiece;  // Forward declaration

class ChessBoard {
private:
    static const int BOARD_SIZE = 8;
    std::unordered_map<std::string, std::shared_ptr<ChessPiece>> board;
    Graph<int> moveGraph;
    std::shared_ptr<PortalSystem> portalSystem;

public:
    ChessBoard();

    // Board operations
    void initializeBoard();
    bool placePiece(const std::string& position, std::shared_ptr<ChessPiece> piece);
    bool removePiece(const std::string& position);
    std::shared_ptr<ChessPiece> getPiece(const std::string& position) const;
    bool isPositionValid(const std::string& position) const;
    
    // Position conversion
    static std::string coordinatesToPosition(int row, int col);
    static std::pair<int, int> positionToCoordinates(const std::string& position);
    
    // Board state
    void displayBoard() const;
    bool isPositionEmpty(const std::string& position) const;
    
    // Graph operations
    void updateMoveGraph();
    const Graph<int>& getMoveGraph() const { return moveGraph; }

    // Portal operations
    void setPortalSystem(std::shared_ptr<PortalSystem> ps) { portalSystem = ps; }
    std::shared_ptr<PortalSystem> getPortalSystem() const { return portalSystem; }
};

#endif // CHESSBOARD_HPP 