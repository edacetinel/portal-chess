#ifndef GAMEMANAGER_HPP
#define GAMEMANAGER_HPP

#include "ConfigReader.hpp"
#include <stack>
#include <string>
#include <memory>
#include "ChessBoard.hpp"
#include "PortalSystem.hpp"
#include "MoveValidator.hpp"
#include "Stack.hpp"
#include "ChessPieces.hpp"

struct Move {
    std::string from;
    std::string to;
    std::shared_ptr<ChessPiece> capturedPiece;
    bool wasPortalMove;
    bool wasCastling;
    bool wasEnPassant;
};

class GameManager {
private:
    ChessBoard board;
    std::shared_ptr<PortalSystem> portalSystem;
    MoveValidator moveValidator;
    Stack<Move> moveHistory;
    PieceColor currentTurn;
    bool gameOver;
    std::string enPassantTarget; // Track en passant target square

public:
    GameManager();
    ~GameManager() = default;

    // Game flow
    void startGame();
    void endGame();
    bool isGameOver() const { return gameOver; }
    
    // Move execution
    bool executeMove(const std::string& from, const std::string& to);
    bool undoLastMove();
    
    // Game state
    void displayBoard() const;
    PieceColor getCurrentTurn() const { return currentTurn; }
    std::vector<std::string> getValidMoves(const std::string& position) const;
    
    // Portal management
    bool addPortal(const std::string& position);
    bool removePortal(const std::string& position);
    std::vector<std::string> getPortalPositions() const;
    
    // Game commands
    bool processCommand(const std::string& command);
    void displayHelp() const;
    
    // Game state checks
    bool isInCheck(PieceColor color) const;
    bool isCheckmate(PieceColor color) const;
    bool isStalemate() const;

    // Config-based initialization
    void initializeFromConfig(const GameConfig& config);
};

#endif // GAMEMANAGER_HPP 