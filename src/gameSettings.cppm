export module gameSettings;

export enum class SnakeSpeed {
    SLOW,
    NORMAL,
    FAST
};

export enum class MapSize {
    SMALL,
    MEDIUM,
    LARGE
};

export struct GameConfig {
    SnakeSpeed speed = SnakeSpeed::NORMAL;
    MapSize mapSize = MapSize::MEDIUM;
};

export constexpr unsigned int CellSize{ 20u };

export constexpr auto getMapWidthGrid(const MapSize size) -> unsigned int
{
    if (size == MapSize::SMALL)
        return 15u;
    if (size == MapSize::LARGE)
        return 25u;
    return 20u;
}

export constexpr auto getMapHeightGrid(const MapSize size) -> unsigned int
{
    return getMapWidthGrid(size);
}

export constexpr auto getSpeedDelay(const SnakeSpeed speed) -> float
{
    if (speed == SnakeSpeed::SLOW)
        return 0.3;
    if (speed == SnakeSpeed::FAST)
        return 0.075f;
    return 0.15;
}