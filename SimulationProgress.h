#pragma once
#include <vector>
#include <stdexcept>

struct SimulationProgress {
    int turnNumber = 1;           
    int currentPlayer = 0;       
    int actionPoints = 0;       
    int researchCompleted = 0;    
    std::vector<int> scores;     

    explicit SimulationProgress(int playerCount = 1) : scores(playerCount, 0) {}

    int playerCount() const { return static_cast<int>(scores.size()); }

    bool spendActionPoint() {
        if (actionPoints > 0) --actionPoints;
        return actionPoints > 0;
    }

    void resetActionPoints(int perTurn) { actionPoints = perTurn; }

    void addScore(int playerId, int points) { scores.at(playerId) += points; }
    int getScore(int playerId) const { return scores.at(playerId); }
};