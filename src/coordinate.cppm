export module coordinate;
#include <compare>

// https://developercommunity.visualstudio.com/t/Template-exports-requiring-importing-of-/1425979
export struct Coordinate {
    unsigned int x{ 0u };
    unsigned int y{ 0u };
    auto operator<=>(const Coordinate&) const = default;
};