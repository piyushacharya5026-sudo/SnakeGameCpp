#include "PlayerManager.h"
#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>

namespace {
// Fixed-size record for binary .dat files (std::string cannot be written raw)
struct DiskPlayer {
    int id = 0;
    char name[32] = {0};
    int highScore = 0;
    int wins = 0;
    int gamesPlayed = 0;
};
} // namespace

PlayerManager::PlayerManager(const std::string& filePath) : filePath_(filePath) {
    load(); // Load existing records as soon as the manager is created
}

std::string PlayerManager::toLower(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

bool PlayerManager::load() {
    players_.clear();
    nextId_ = 1;

    std::ifstream in(filePath_, std::ios::binary);
    if (!in.is_open()) return false; // Normal on first run before file exists

    DiskPlayer disk{};
    while (in.read(reinterpret_cast<char*>(&disk), sizeof(DiskPlayer))) {
        PlayerRecord rec;
        rec.id = disk.id;
        disk.name[sizeof(disk.name) - 1] = '\0'; // Keep text safely terminated
        rec.name = disk.name;
        rec.highScore = disk.highScore;
        rec.wins = disk.wins;
        rec.gamesPlayed = disk.gamesPlayed;
        players_.push_back(rec);
        if (rec.id >= nextId_) nextId_ = rec.id + 1;
    }
    return true;
}

bool PlayerManager::save() const {
    std::filesystem::path p(filePath_);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path()); // Ensure data/ exists
    }

    std::ofstream out(filePath_, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;

    for (const auto& rec : players_) {
        DiskPlayer disk{};
        disk.id = rec.id;
        std::strncpy(disk.name, rec.name.c_str(), sizeof(disk.name) - 1);
        disk.highScore = rec.highScore;
        disk.wins = rec.wins;
        disk.gamesPlayed = rec.gamesPlayed;
        out.write(reinterpret_cast<const char*>(&disk), sizeof(DiskPlayer));
    }
    return out.good();
}

bool PlayerManager::addPlayer(const std::string& name, std::string& errorOut) {
    if (name.empty()) {
        errorOut = "Player name cannot be empty.";
        return false;
    }
    PlayerRecord rec{nextId_++, name, 0, 0, 0};
    players_.push_back(rec);
    if (!save()) {
        errorOut = "Failed to save players.dat.";
        return false;
    }
    return true;
}

const PlayerRecord* PlayerManager::findById(int id) const {
    for (const auto& p : players_) {
        if (p.id == id) return &p;
    }
    return nullptr;
}

std::vector<PlayerRecord> PlayerManager::searchByName(const std::string& query) const {
    std::vector<PlayerRecord> matches;
    std::string q = toLower(query);
    for (const auto& p : players_) {
        if (toLower(p.name).find(q) != std::string::npos) {
            matches.push_back(p);
        }
    }
    return matches;
}

bool PlayerManager::renamePlayer(int id, const std::string& newName, std::string& errorOut) {
    if (newName.empty()) {
        errorOut = "New name cannot be empty.";
        return false;
    }
    for (auto& p : players_) {
        if (p.id == id) {
            p.name = newName;
            return save(); // Auto-save rename
        }
    }
    errorOut = "Player not found.";
    return false;
}

bool PlayerManager::deletePlayer(int id) {
    auto it = std::remove_if(players_.begin(), players_.end(),
                             [id](const PlayerRecord& p) { return p.id == id; });
    if (it == players_.end()) return false;
    players_.erase(it, players_.end());
    return save(); // Auto-save deletion
}

void PlayerManager::recordMatchResult(int id, int score, bool won) {
    for (auto& p : players_) {
        if (p.id == id) {
            p.gamesPlayed += 1;
            if (score > p.highScore) p.highScore = score;
            if (won) p.wins += 1;
            save(); // Auto-save after every round
            return;
        }
    }
}