#include "../include/GameManager.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>

GameManager::GameManager()
    : portalSystem(std::make_shared<PortalSystem>()),
      moveValidator(board, *portalSystem),
      currentTurn(PieceColor::WHITE), gameOver(false) {
    board.setPortalSystem(portalSystem);
    startGame();
}

void GameManager::startGame() {
    board.initializeBoard();
    currentTurn = PieceColor::WHITE;
    gameOver = false;
    std::cout << "Chess game started! White moves first.\n";
    // displayBoard();
}

void GameManager::endGame() {
    gameOver = true;
    std::cout << "Game over!\n";
}

bool GameManager::executeMove(const std::string& from, const std::string& to) {
    if (gameOver) return false;
    
    auto piece = board.getPiece(from);
    if (!piece || piece->getColor() != currentTurn) {
        std::cout << "Invalid piece or not your turn!\n";
        return false;
    }
    
    if (!moveValidator.isValidMove(from, to)) {
        std::cout << "Invalid move!\n";
        return false;
    }
    
    // Record the move
    Move move;
    move.from = from;
    move.to = to;
    move.capturedPiece = board.getPiece(to);
    move.wasPortalMove = false;
    move.wasCastling = false;
    move.wasEnPassant = false;
    enPassantTarget.clear();
    
    // Castling
    if (auto king = std::dynamic_pointer_cast<King>(piece)) {
        int fromCol = from[0] - 'a';
        int toCol = to[0] - 'a';
        if (std::abs(toCol - fromCol) == 2) {
            move.wasCastling = true;
            int row = 7 - (from[1] - '1');
            if (toCol > fromCol) { // King-side
                std::string rookFrom = ChessBoard::coordinatesToPosition(row, 7);
                std::string rookTo = ChessBoard::coordinatesToPosition(row, 5);
                auto rook = board.getPiece(rookFrom);
                if (rook) {
                    board.removePiece(rookFrom);
                    rook->setPosition(rookTo);
                    board.placePiece(rookTo, rook);
                }
            } else { // Queen-side
                std::string rookFrom = ChessBoard::coordinatesToPosition(row, 0);
                std::string rookTo = ChessBoard::coordinatesToPosition(row, 3);
                auto rook = board.getPiece(rookFrom);
                if (rook) {
                    board.removePiece(rookFrom);
                    rook->setPosition(rookTo);
                    board.placePiece(rookTo, rook);
                }
            }
        }
    }
    
    // Execute the move
    board.removePiece(to);  // Remove captured piece if any
    piece->setPosition(to);
    board.placePiece(to, piece);
    board.removePiece(from);
    
    // Portal teleportation logic
    if (portalSystem && portalSystem->isPortalEntry(to)) {
        std::string exit = portalSystem->getLinkedExit(to);
        auto exitPiece = board.getPiece(exit);
        if (!portalSystem->isOnCooldown(to) && !exit.empty() && to != exit) {
            // Capture opponent's piece if present
            if (exitPiece && exitPiece->getColor() != piece->getColor()) {
                board.removePiece(exit);
            }
            // Move piece to exit
            piece->setPosition(exit);
            board.placePiece(exit, piece);
            board.removePiece(to);
            portalSystem->usePortal(to);
            move.wasPortalMove = true;
            move.to = exit; // Update move history to reflect teleport
            std::cout << "[Portal] " << (piece->getColor() == PieceColor::WHITE ? "White" : "Black") << " piece teleported to " << exit << "!\n";
        }
    }
    
    // Update move history
    moveHistory.push(move);
    
    // Update game state
    currentTurn = (currentTurn == PieceColor::WHITE) ? PieceColor::BLACK : PieceColor::WHITE;
    
    // Check for checkmate
    if (moveValidator.isCheckmate(currentTurn)) {
        std::cout << "Checkmate! " << (currentTurn == PieceColor::WHITE ? "Black" : "White") << " wins!\n";
        endGame();
    }
    // Check for stalemate
    else if (isStalemate()) {
        std::cout << "Stalemate! Game is a draw.\n";
        endGame();
    }
    // Check for check
    else if (moveValidator.isInCheck(currentTurn)) {
        std::cout << "Check!\n";
    }
    
    displayBoard();
    return true;
}

bool GameManager::undoLastMove() {
    if (moveHistory.isEmpty()) return false;
    
    Move lastMove = moveHistory.peek();
    moveHistory.pop();
    
    // Restore the piece to its original position
    auto piece = board.getPiece(lastMove.to);
    if (piece) {
        piece->setPosition(lastMove.from);
        board.placePiece(lastMove.from, piece);
        board.removePiece(lastMove.to);
    }
    
    // Restore captured piece if any
    if (lastMove.capturedPiece) {
        board.placePiece(lastMove.to, lastMove.capturedPiece);
    }
    
    // Update turn
    currentTurn = (currentTurn == PieceColor::WHITE) ? PieceColor::BLACK : PieceColor::WHITE;
    
    displayBoard();
    return true;
}

void GameManager::displayBoard() const {
    board.displayBoard();
}

std::vector<std::string> GameManager::getValidMoves(const std::string& position) const {
    return moveValidator.getValidMoves(position);
}

bool GameManager::addPortal(const std::string& position) {
    (void)position;
    std::cout << "Portals are no longer supported. Use configuration files.\n";
    return false;
}

bool GameManager::removePortal(const std::string& position) {
    (void)position;
    std::cout << "Portals are no longer supported. Use configuration files.\n";
    return false;
}

std::vector<std::string> GameManager::getPortalPositions() const {
    std::cout << "Portals are no longer supported. Use configuration files.\n";
    return {};
}

bool GameManager::processCommand(const std::string& command) {
    std::istringstream iss(command);
    std::string cmd;
    iss >> cmd;
    
    if (cmd == "move") {
        std::string from, to;
        iss >> from >> to;
        return executeMove(from, to);
    }
    else if (cmd == "undo") {
        return undoLastMove();
    }
    else if (cmd == "quit" || cmd == "exit") {
        endGame();
        return true;
    }
    else if (cmd == "help") {
        displayHelp();
        return true;
    }
    else if (cmd == "portal") {
        std::string position;
        iss >> position;
        return addPortal(position);
    }
    
    std::cout << "Unknown command. Type 'help' for available commands.\n";
    return false;
}

void GameManager::displayHelp() const {
    std::cout << "\nAvailable commands:\n"
              << "  move <from> <to>  - Move a piece (e.g., move e2 e4)\n"
              << "  undo             - Undo the last move\n"
              << "  help             - Show this help message\n"
              << "  exit        - End the game\n\n";
}

bool GameManager::isInCheck(PieceColor color) const {
    return moveValidator.isInCheck(color);
}

bool GameManager::isCheckmate(PieceColor color) const {
    return moveValidator.isCheckmate(color);
}

bool GameManager::isStalemate() const {
    if (isInCheck(currentTurn)) return false;
    
    // Check if any piece has valid moves
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            std::string pos = ChessBoard::coordinatesToPosition(row, col);
            auto piece = board.getPiece(pos);
            if (piece && piece->getColor() == currentTurn) {
                auto moves = getValidMoves(pos);
                if (!moves.empty()) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

void GameManager::initializeFromConfig(const GameConfig& config) {
    // Set the portal system before any board or portal setup
    board.setPortalSystem(portalSystem);
    // Clear the board
    board.initializeBoard();
    // Remove all pieces
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            std::string pos = ChessBoard::coordinatesToPosition(row, col);
            board.removePiece(pos);
        }
    }

    // Place pieces from config
    for (const auto& piece : config.pieces) {
        for (const auto& [color, positions] : piece.positions) {
            PieceColor pieceColor = (color == "white") ? PieceColor::WHITE : PieceColor::BLACK;
            for (const auto& pos : positions) {
                std::string boardPos = ChessBoard::coordinatesToPosition(7 - pos.y, pos.x);
                std::shared_ptr<ChessPiece> newPiece;
                if (piece.type == "Pawn") newPiece = std::make_shared<Pawn>(pieceColor, boardPos);
                else if (piece.type == "Rook") newPiece = std::make_shared<Rook>(pieceColor, boardPos);
                else if (piece.type == "Knight") newPiece = std::make_shared<Knight>(pieceColor, boardPos);
                else if (piece.type == "Bishop") newPiece = std::make_shared<Bishop>(pieceColor, boardPos);
                else if (piece.type == "Queen") newPiece = std::make_shared<Queen>(pieceColor, boardPos);
                else if (piece.type == "King") newPiece = std::make_shared<King>(pieceColor, boardPos);
                else newPiece = std::make_shared<CustomPiece>(pieceColor, boardPos, piece.movement, piece.special_abilities);
                if (newPiece) board.placePiece(boardPos, newPiece);
            }
        }
    }
    // Place custom pieces from config
    for (const auto& piece : config.custom_pieces) {
        for (const auto& [color, positions] : piece.positions) {
            PieceColor pieceColor = (color == "white") ? PieceColor::WHITE : PieceColor::BLACK;
            for (const auto& pos : positions) {
                std::string boardPos = ChessBoard::coordinatesToPosition(7 - pos.y, pos.x);
                auto newPiece = std::make_shared<CustomPiece>(pieceColor, boardPos, piece.movement, piece.special_abilities);
                board.placePiece(boardPos, newPiece);
            }
        }
    }

    // Place portals from config (entry and exit for each portal)
    for (const auto& portal : config.portals) {
        std::string entry = ChessBoard::coordinatesToPosition(7 - portal.positions.entry.y, portal.positions.entry.x);
        std::string exit = ChessBoard::coordinatesToPosition(7 - portal.positions.exit.y, portal.positions.exit.x);
        portalSystem->addPortalPair(entry, exit);
    }
    // board.setPortalSystem(portalSystem); // Already set at the top
    // Optionally display the board after setup
    // displayBoard();
} 