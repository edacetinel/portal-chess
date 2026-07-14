#ifndef PORTALSYSTEM_HPP
#define PORTALSYSTEM_HPP

#include <unordered_map>
#include <string>
#include <queue>
#include <chrono>
#include <vector>
// #include "ChessBoard.hpp" // Removed to fix circular dependency
// Forward declaration if needed
// class ChessBoard;

struct PortalPair {
    std::string entry;
    std::string exit;
    std::chrono::system_clock::time_point lastUsed;
};

class PortalSystem {
private:
    std::vector<PortalPair> portalPairs;
    std::queue<std::pair<std::string, std::chrono::system_clock::time_point>> cooldownQueue;
    int cooldownSeconds = 3;

public:
    PortalSystem();
    ~PortalSystem() = default;

    // Portal management
    bool addPortalPair(const std::string& entry, const std::string& exit);
    bool isPortalEntry(const std::string& position) const;
    bool isPortalExit(const std::string& position) const;
    std::string getLinkedExit(const std::string& entry) const;
    bool canUsePortal(const std::string& entry) const;
    void usePortal(const std::string& entry);
    void updateCooldowns();
    bool isOnCooldown(const std::string& entry) const;
    std::vector<std::string> getAllPortalEntries() const;
    std::vector<std::string> getAllPortalExits() const;
    int getRemainingCooldown(const std::string& entry) const;
    void setCooldown(int seconds) { cooldownSeconds = seconds; }
    const std::vector<PortalPair>& getPortalPairs() const { return portalPairs; }
};

#endif // PORTALSYSTEM_HPP 