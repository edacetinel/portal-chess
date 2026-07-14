#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "json.hpp"

// Forward declarations
struct Position {
    int x;
    int y;
};

struct Movement {
    int forward = 0;
    int sideways = 0;
    int diagonal = 0;
    bool l_shape = false;
    int diagonal_capture = 0;
    int first_move_forward = 0;
};

struct SpecialAbilities {
    bool castling = false;
    bool royal = false;
    bool jump_over = false;
    bool promotion = false;
    bool en_passant = false;
    std::unordered_map<std::string, bool> custom_abilities;
};

struct PieceConfig {
    std::string type;
    std::unordered_map<std::string, std::vector<Position>> positions;
    Movement movement;
    SpecialAbilities special_abilities;
    int count;
};

struct PortalProperties {
    bool preserve_direction;
    std::vector<std::string> allowed_colors;
    int cooldown;
};

struct PortalConfig {
    std::string type;
    std::string id;
    struct {
        Position entry;
        Position exit;
    } positions;
    PortalProperties properties;
};

struct GameConfig {
    struct {
        std::string name;
        int board_size;
        int turn_limit;
    } game_settings;

    std::vector<PieceConfig> pieces;
    std::vector<PieceConfig> custom_pieces;
    std::vector<PortalConfig> portals;
};

class ConfigReader {
private:
    GameConfig m_config;
    void parseGameSettings(const nlohmann::json& json);
    void parseSpecialAbilities(const nlohmann::json& abilities, SpecialAbilities& specialAbilities);
    void parsePieces(const nlohmann::json& json);
    void parseCustomPieces(const nlohmann::json& json);
    void parsePortals(const nlohmann::json& json);

public:
    ConfigReader() = default;
    bool loadFromFile(const std::string& filename);
    bool loadFromString(const std::string& jsonString);
    bool validateConfig();
    const GameConfig& getConfig() const { return m_config; }
};
