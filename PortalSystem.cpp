#include "../include/PortalSystem.hpp"
#include <algorithm>
constexpr int COOLDOWN_SECONDS = 5;

PortalSystem::PortalSystem() {}

bool PortalSystem::addPortalPair(const std::string& entry, const std::string& exit) {
    // Prevent duplicate entries
    for (const auto& pair : portalPairs) {
        if (pair.entry == entry || pair.exit == exit) return false;
    }
    portalPairs.push_back({entry, exit, std::chrono::system_clock::now()});
    return true;
}

bool PortalSystem::isPortalEntry(const std::string& position) const {
    for (const auto& pair : portalPairs) {
        if (pair.entry == position) return true;
    }
    return false;
}

bool PortalSystem::isPortalExit(const std::string& position) const {
    for (const auto& pair : portalPairs) {
        if (pair.exit == position) return true;
    }
    return false;
}

std::string PortalSystem::getLinkedExit(const std::string& entry) const {
    for (const auto& pair : portalPairs) {
        if (pair.entry == entry) return pair.exit;
    }
    return "";
}

bool PortalSystem::canUsePortal(const std::string& entry) const {
    for (const auto& pair : portalPairs) {
        if (pair.entry == entry) {
            auto now = std::chrono::system_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - pair.lastUsed).count();
            return elapsed >= COOLDOWN_SECONDS;
        }
    }
    return false;
}

void PortalSystem::usePortal(const std::string& entry) {
    for (auto& pair : portalPairs) {
        if (pair.entry == entry) {
            pair.lastUsed = std::chrono::system_clock::now();
            cooldownQueue.push({entry, pair.lastUsed});
            break;
        }
    }
}

void PortalSystem::updateCooldowns() {
    auto now = std::chrono::system_clock::now();
    while (!cooldownQueue.empty()) {
        auto& [entry, lastUsed] = cooldownQueue.front();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - lastUsed).count();
        if (elapsed < COOLDOWN_SECONDS) break;
        cooldownQueue.pop();
    }
}

bool PortalSystem::isOnCooldown(const std::string& entry) const {
    for (const auto& pair : portalPairs) {
        if (pair.entry == entry) {
            auto now = std::chrono::system_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - pair.lastUsed).count();
            return elapsed < COOLDOWN_SECONDS;
        }
    }
    return false;
}

std::vector<std::string> PortalSystem::getAllPortalEntries() const {
    std::vector<std::string> entries;
    for (const auto& pair : portalPairs) entries.push_back(pair.entry);
    return entries;
}

std::vector<std::string> PortalSystem::getAllPortalExits() const {
    std::vector<std::string> exits;
    for (const auto& pair : portalPairs) exits.push_back(pair.exit);
    return exits;
}

int PortalSystem::getRemainingCooldown(const std::string& entry) const {
    for (const auto& pair : portalPairs) {
        if (pair.entry == entry) {
            auto now = std::chrono::system_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - pair.lastUsed).count();
            return std::max(0, COOLDOWN_SECONDS - static_cast<int>(elapsed));
        }
    }
    return 0;
} 