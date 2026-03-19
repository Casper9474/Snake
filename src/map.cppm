export module map;

import gameSettings;
import coordinate;

export class Map {
public:
    explicit Map(const MapSize size)
        : m_gridWidth(getMapWidthGrid(size))
          , m_gridHeight(getMapHeightGrid(size))
    {
    }

    [[nodiscard]] auto getPixelWidth() const -> unsigned int { return m_gridWidth * CellSize; }
    [[nodiscard]] auto getPixelHeight() const -> unsigned int { return m_gridHeight * CellSize; }
    [[nodiscard]] auto getGridWidth() const -> unsigned int { return m_gridWidth; }
    [[nodiscard]] auto getGridHeight() const -> unsigned int { return m_gridHeight; }

    [[nodiscard]] auto checkWallCollision(const Coordinate position) const -> bool
    {
        if (position.x < 0 || position.x >= m_gridWidth || position.y < 0 || position.y >= m_gridHeight)
            return true;
        return false;
    }

private:
    unsigned int m_gridWidth{};
    unsigned int m_gridHeight{};
};