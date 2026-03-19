module;
#include <filesystem>
#include <iostream>
#include <fstream>
#include <utility>

export module scoreManager;
import score;

export class ScoreManager {
public:
    explicit ScoreManager(std::filesystem::path filename = ".snake")
        : m_scoreFilePath(std::move(filename))
    {
    }

    void saveScore(const Score& entry)
    {
        std::ofstream file{ m_scoreFilePath, std::ios::app };
        if (!file) {
            std::cerr << "Could not open file: " << m_scoreFilePath << '\n';
            return;
        }
        file << entry.name << ',' << entry.score << '\n';
    }

    auto loadScores() -> std::vector<Score>
    {
        std::vector<Score> scores{};
        std::ifstream file{ m_scoreFilePath };
        if (!file) {
            std::cerr << "Could not open file: " << m_scoreFilePath << '\n';
            return scores;
        }
        std::string line{};
        while (std::getline(file, line)) {
            std::stringstream ss{ line };
            std::string userPart{};
            std::string scorePart{};
            if (std::getline(ss, userPart, ',') && std::getline(ss, scorePart)) {

                try {
                    int score{ std::stoi(scorePart) };
                    scores.emplace_back(score, userPart);
                } catch (const std::invalid_argument& e) {
                    std::cerr << "No conversion could be performed: " << e.what() << '\n';
                } catch (const std::out_of_range& e) {
                    std::cerr << "Converted value would fall out of the range of the result type: " << e.what() << '\n';
                }

            } else {
                std::cerr << "Could not read line: " << line << '\n';
            }
        }
        Score::sortScores(scores);
        return std::move(scores);
    }

    auto getTopNScores(const size_t n) -> std::vector<Score>
    {
        auto scores{ loadScores() };
        if (scores.empty())
            return std::vector<Score>{};
        if (scores.size() < n)
            return scores;
        return std::vector<Score>{ scores.begin(), scores.begin() + n };
    }

private:
    std::filesystem::path m_scoreFilePath{};
};