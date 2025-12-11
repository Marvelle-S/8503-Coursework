#include "HighScoreManager.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <iomanip>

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

    scores.clear();

    if (!file.is_open()) {
        std::cout << "No existing high scores file found. Creating new one." << std::endl;

        // Create default high scores if file doesn't exist
        std::time_t defaultTime = std::time(nullptr);

        // Add some default high scores
        scores.push_back(HighScoreEntry(5000, defaultTime));
        scores.push_back(HighScoreEntry(3000, defaultTime - 86400)); // 1 day ago
        scores.push_back(HighScoreEntry(2000, defaultTime - 172800)); // 2 days ago

        // Save the default scores
        SaveScores();
        return;
    }

    int score;
    std::time_t timestamp;

    // Clear any existing scores
    scores.clear();

    while (file >> score >> timestamp) {
        if (!file.fail()) {
            scores.push_back(HighScoreEntry(score, timestamp));
        }

        // Skip to next line
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    file.close();

    SortScores();

    std::cout << "Loaded " << scores.size() << " high scores from file." << std::endl;

    // Display loaded scores for debugging
    for (const auto& entry : scores) {
        std::cout << "Score: " << entry.score << " Date: " << entry.dateString << std::endl;
    }
}

void HighScoreManager::SaveScores() {
    std::ofstream file(filepath, std::ios::out | std::ios::trunc);

    if (!file.is_open()) {
        std::cerr << "ERROR: Could not save high scores to " << filepath << std::endl;
        return;
    }

    for (const auto& entry : scores) {
        file << entry.score << " " << entry.timestamp << std::endl;
    }

    file.close();

    std::cout << "High scores saved to " << filepath << " (Count: " << scores.size() << ")" << std::endl;
}

void HighScoreManager::AddScore(int score) {
    std::time_t now = std::time(nullptr);

    std::cout << "Adding new score: " << score << " at time: " << now << std::endl;

    // Create new entry
    HighScoreEntry newEntry(score, now);

    // Add to scores list
    scores.push_back(newEntry);

    // Sort scores
    SortScores();

    // Keep only top MAX_SCORES
    if (scores.size() > MAX_SCORES) {
        std::cout << "Trimming scores from " << scores.size() << " to " << MAX_SCORES << std::endl;
        scores.resize(MAX_SCORES);
    }

    // Save to file
    SaveScores();

    std::cout << "New score added successfully: " << score << std::endl;

    // Display updated scores
    std::cout << "Updated High Scores:" << std::endl;
    for (size_t i = 0; i < scores.size(); i++) {
        std::cout << i + 1 << ". " << scores[i].score << " (Date: " << scores[i].dateString << ")" << std::endl;
    }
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
        std::cout << "High score list not full (" << scores.size() << "/" << MAX_SCORES
            << "), any score qualifies" << std::endl;
        return true;  // If we don't have 10 scores yet, any score qualifies
    }

    // Check if score is better than the worst high score
    bool isHighScore = score > scores.back().score;

    std::cout << "Checking if " << score << " is high score. ";
    std::cout << "Lowest high score: " << scores.back().score << ". ";
    std::cout << "Result: " << (isHighScore ? "YES" : "NO") << std::endl;

    return isHighScore;
}

void HighScoreManager::SortScores() {
    std::sort(scores.begin(), scores.end(), std::greater<HighScoreEntry>());
}