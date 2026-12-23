#pragma once
#include <string>
#include <vector>
#include "Types.h"

// Handles player list (add, view, search, rename, delete) and saving to players.dat
class PlayerManager {
public:
    explicit PlayerManager(const std::string& filePath = "data/players.dat");

    bool load(); // Read players from .dat file
    bool save() const; // Write players to .dat file

    bool addPlayer(const std::string& name, std::string& errorOut);
    const PlayerRecord* findById(int id) const;
    std::vector<PlayerRecord> searchByName(const std::string& query) const;
    bool renamePlayer(int id, const std::string& newName, std::string& errorOut);
    bool deletePlayer(int id);

    void recordMatchResult(int id, int score, bool won); // Update stats & auto-save

    const std::vector<PlayerRecord>& players() const { return players_; }

private:
    std::string filePath_;
    std::vector<PlayerRecord> players_;
    int nextId_ = 1; // Auto-incremented ID for new players

    static std::string toLower(const std::string& s); // Used for case-insensitive search
};