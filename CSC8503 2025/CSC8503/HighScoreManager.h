#pragma once
#include <string>
#include <vector>
#include <ctime>

namespace NCL {
    namespace CSC8503 {

        struct HighScoreEntry {
            int score;
            std::time_t timestamp;
            std::string dateString;

            HighScoreEntry() : score(0), timestamp(0) {}

            HighScoreEntry(int s, std::time_t t) : score(s), timestamp(t) {
                UpdateDateString();
            }

            void UpdateDateString() {
                char buffer[80];
                struct tm timeinfo;

#ifdef _WIN32
                localtime_s(&timeinfo, &timestamp);
#else
                localtime_r(&timestamp, &timeinfo);
#endif

                strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
                dateString = std::string(buffer);
            }

            bool operator>(const HighScoreEntry& other) const {
                return score > other.score;
            }
        };

        class HighScoreManager {
        public:
            HighScoreManager(const std::string& filename = "highscores.txt");
            ~HighScoreManager();

            void LoadScores();
            void SaveScores();
            void AddScore(int score);
            std::vector<HighScoreEntry> GetTopScores(int count = 3) const;
            bool IsHighScore(int score) const;

        private:
            std::string filepath;
            std::vector<HighScoreEntry> scores;
            const int MAX_SCORES = 10;

            void SortScores();
        };
    }
}