module;
#include <SFML/Window.hpp>
export module inputHnadler;

import direction;

export auto getPendingDirection(const sf::Keyboard::Scan key, const Direction currentSnakeDirection) -> Direction
{
    auto newPendingDir{ Direction::NONE };
    if (sf::Keyboard::Scan::Up == key || sf::Keyboard::Scan::W == key) {
        if (Direction::DOWN != currentSnakeDirection) {
            newPendingDir = Direction::UP;
        }
    } else if (sf::Keyboard::Scan::Down == key || sf::Keyboard::Scan::S == key) {
        if (Direction::UP != currentSnakeDirection) {
            newPendingDir = Direction::DOWN;
        }
    } else if (sf::Keyboard::Scan::Left == key || sf::Keyboard::Scan::A == key) {
        if (Direction::RIGHT != currentSnakeDirection) {
            newPendingDir = Direction::LEFT;
        }
    } else if (sf::Keyboard::Scan::Right == key || sf::Keyboard::Scan::D == key) {
        if (Direction::LEFT != currentSnakeDirection) {
            newPendingDir = Direction::RIGHT;
        }
    }
    return newPendingDir;
}