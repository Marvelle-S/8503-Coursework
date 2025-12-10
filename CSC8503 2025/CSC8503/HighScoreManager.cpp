#include "HighScoreManager.h"
#include <fstream>
#include <algorithm>
#include <iostream>

using namespace NCL::CSC8503;

HighScoreManager::HighScoreManager(const std::string& filename) {
    filepath = filename;
    LoadScores();
}

HighScoreManager::~HighScoreManager() {
    SaveScores();
}

void HighScoreManager::LoadScores() {
    std::ifstream file(filepath);

    if (!file.is_open()) {
        std::cout << "No existing high scores file found. Creating new one." << std::endl;
        return;
    }

    scores.clear();

    int score;
    std::time_t timestamp;

    while (file >> score >> timestamp) {
        if (file.good()) {
            scores.push_back(HighScoreEntry(score, timestamp));
        }
    }

    file.close();

    SortScores();

    std::cout << "Loaded " << scores.size() << " high scores from file." << std::endl;
}

void HighScoreManager::SaveScores() {
    std::ofstream file(filepath);

    if (!file.is_open()) {
        std::cerr << "ERROR: Could not save high scores to " << filepath << std::endl;
        return;
    }

    for (const auto& entry : scores) {
        file << entry.score << " " << entry.timestamp << "\n";
    }

    file.close();

    std::cout << "High scores saved to " << filepath << std::endl;
}

void HighScoreManager::AddScore(int score) {
    std::time_t now = std::time(nullptr);
    scores.push_back(HighScoreEntry(score, now));

    SortScores();

    // Keep only top MAX_SCORES
    if (scores.size() > MAX_SCORES) {
        scores.resize(MAX_SCORES);
    }

    SaveScores();

    std::cout << "New score added: " << score << std::endl;
}

std::vector<HighScoreEntry> HighScoreManager::GetTopScores(int count) const {
    std::vector<HighScoreEntry> topScores;

    int numScores = std::min(count, (int)scores.size());

    for (int i = 0; i < numScores; i++) {
        topScores.push_back(scores[i]);
    }

    return topScores;
}

bool HighScoreManager::IsHighScore(int score) const {
    if (scores.size() < MAX_SCORES) {
        return true;  // If we don't have 10 scores yet, any score qualifies
    }

    // Check if score is better than the worst high score
    return score > scores.back().score;
}

void HighScoreManager::SortScores() {
    std::sort(scores.begin(), scores.end(), std::greater<HighScoreEntry>());
}