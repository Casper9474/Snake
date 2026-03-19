module;
#include <string>
#include <span>
#include <algorithm>
#include <functional>

export module score;
#include <compare>

export struct Score {
    int score{ 0 };
    std::string name{};

    auto operator<=>(const Score&) const = default;

    static void sortScores(std::span<Score> scores)
    {
        std::ranges::sort(scores, std::greater());
    }
};