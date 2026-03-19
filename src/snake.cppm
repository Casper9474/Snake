module;
#include <vector>
#include <stdexcept>
export module snake;

import coordinate;
import direction;

export class Snake {
public:
    explicit Snake(const Coordinate startPos, const Direction initialDir = Direction::RIGHT)
        : m_currentDirection(initialDir), m_pendingDirection(initialDir)
    {
        m_body.push_back(startPos);
        Coordinate currentSegment{ startPos };
        for (int i{ 0 }; i < 2; ++i) {
            if (Direction::RIGHT == initialDir)
                currentSegment.x--;
            else if (Direction::LEFT == initialDir)
                currentSegment.x++;
            else if (Direction::UP == initialDir)
                currentSegment.y++;
            else if (Direction::DOWN == initialDir)
                currentSegment.y--;
            m_body.push_back(currentSegment);
        }
    }

    [[nodiscard]] auto getHeadPosition() const -> Coordinate
    {
        if (m_body.empty())
            throw std::out_of_range("Snake body is empty");
        return m_body.front();
    }

    [[nodiscard]] auto getBody() const -> const std::vector<Coordinate>&
    {
        return m_body;
    }

    [[nodiscard]] auto getCurrentDirection() const -> Direction
    {
        return m_currentDirection;
    }

    [[nodiscard]] auto getPendingDirection() const -> Direction
    {
        return m_pendingDirection;
    }

    void setPendingDirection(const Direction dir)
    {
        if (dir != Direction::NONE)
            m_pendingDirection = dir;
    }

    void changeDirection()
    {
        if (m_pendingDirection != Direction::NONE)
            m_currentDirection = m_pendingDirection;
    }

    void move()
    {
        if (m_body.empty())
            return;
        Coordinate newHead{ m_body.front() };
        switch (m_currentDirection) {
        case Direction::UP:
            newHead.y--;
            break;
        case Direction::DOWN:
            newHead.y++;
            break;
        case Direction::LEFT:
            newHead.x--;
            break;
        case Direction::RIGHT:
            newHead.x++;
            break;
        case Direction::NONE:
            return;
        }

        m_body.insert(m_body.begin(), newHead);

        if (!shouldGrow) {
            if (!m_body.empty()) {
                m_body.pop_back();
            }
        } else {
            shouldGrow = false;
        }
    }

    void grow()
    {
        shouldGrow = true;
    }

    void reset(const Coordinate startPos, const Direction initialDir = Direction::RIGHT)
    {
        m_body.clear();
        m_currentDirection = initialDir;
        m_pendingDirection = initialDir;
        shouldGrow = false;

        m_body.push_back(startPos);
        Coordinate currentSegment = startPos;
        for (int i = 0; i < 2; ++i) {
            if (Direction::RIGHT == initialDir)
                currentSegment.x--;
            else if (Direction::LEFT == initialDir)
                currentSegment.x++;
            else if (Direction::UP == initialDir)
                currentSegment.y++;
            else if (Direction::DOWN == initialDir)
                currentSegment.y--;
            m_body.push_back(currentSegment);
        }
    }

    [[nodiscard]] auto checkSelfCollision() const -> bool
    {
        if (m_body.size() < 2)
            return false;
        for (size_t i{ 1 }; i < m_body.size(); ++i) {
            if (m_body[i] == m_body[0])
                return true;
        }
        return false;
    }

private:
    std::vector<Coordinate> m_body{};
    Direction m_currentDirection{};
    Direction m_pendingDirection{};
    bool shouldGrow{ false };
};