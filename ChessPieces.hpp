#ifndef CHESSPIECES_HPP
#define CHESSPIECES_HPP

#include "ConfigReader.hpp"
#include <string>
#include <vector>
#include <memory>

class ChessBoard;  // Forward declaration

enum class PieceColor {
    WHITE,
    BLACK
};

class ChessPiece {
protected:
    PieceColor color;
    std::string position;
    bool hasMoved;

public:
    ChessPiece(PieceColor color, const std::string& position);

    // Getters
    PieceColor getColor() const { return color; }
    std::string getPosition() const { return position; }
    bool getHasMoved() const { return hasMoved; }

    // Setters
    void setPosition(const std::string& newPosition);
    void setHasMoved(bool moved) { hasMoved = moved; }

    // Core functionality
    virtual std::vector<std::string> getValidMoves(const ChessBoard& board) const = 0;
    virtual char getSymbol() const = 0;
    virtual std::string getName() const = 0;
};

class Pawn : public ChessPiece {
public:
    Pawn(PieceColor color, const std::string& position);
    std::vector<std::string> getValidMoves(const ChessBoard& board) const override;
    char getSymbol() const override;
    std::string getName() const override;
};

class Rook : public ChessPiece {
public:
    Rook(PieceColor color, const std::string& position);
    std::vector<std::string> getValidMoves(const ChessBoard& board) const override;
    char getSymbol() const override;
    std::string getName() const override;
};

class Knight : public ChessPiece {
public:
    Knight(PieceColor color, const std::string& position);
    std::vector<std::string> getValidMoves(const ChessBoard& board) const override;
    char getSymbol() const override;
    std::string getName() const override;
};

class Bishop : public ChessPiece {
public:
    Bishop(PieceColor color, const std::string& position);
    std::vector<std::string> getValidMoves(const ChessBoard& board) const override;
    char getSymbol() const override;
    std::string getName() const override;
};

class Queen : public ChessPiece {
public:
    Queen(PieceColor color, const std::string& position);
    std::vector<std::string> getValidMoves(const ChessBoard& board) const override;
    char getSymbol() const override;
    std::string getName() const override;
};

class King : public ChessPiece {
public:
    King(PieceColor color, const std::string& position);
    std::vector<std::string> getValidMoves(const ChessBoard& board) const override;
    char getSymbol() const override;
    std::string getName() const override;
};

class CustomPiece : public ChessPiece {
public:
    Movement movement;
    SpecialAbilities abilities;
    CustomPiece(PieceColor color, const std::string& position, const Movement& move, const SpecialAbilities& abil);
    std::vector<std::string> getValidMoves(const ChessBoard& board) const override;
    char getSymbol() const override;
    std::string getName() const override;
};

#endif // CHESSPIECES_HPP 