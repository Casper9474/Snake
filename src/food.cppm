module;
#include "jsf.hpp"
#include <chrono>
#include <random>
#include <vector>
export module food;

import coordinate;
import map;
import snake;

export class Food {
public:
    Food(const Map& map, const Snake& snake)
        : engine(static_cast<std::seed_seq::result_type>(std::chrono::steady_clock::now().time_since_epoch().count()))
    {
        spawn(map, snake);
    }

    void spawn(const Map& map, const Snake& snake)
    {
        std::uniform_int_distribution distX{ 0u, map.getGridWidth() - 1 };
        std::uniform_int_distribution distY{ 0u, map.getGridHeight() - 1 };

        bool validPos{ false };
        while (!validPos) {
            position.x = distX(engine);
            position.y = distY(engine);
            validPos = true;
            for (const auto& segment : snake.getBody()) {
                if (segment == position) {
                    validPos = false;
                    break;
                }
            }
        }
    }

    [[nodiscard]] auto getPosition() const -> Coordinate { return position; }

private:
    Coordinate position{};
    jsf64 engine;
};