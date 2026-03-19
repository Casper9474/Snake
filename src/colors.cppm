module;
#include <SFML/Graphics.hpp>
export module colors;

export
{
    constexpr auto MAP_BORDER_COLOR{ sf::Color(100, 50, 150) };
    constexpr auto MAP_GRID_COLOR{ sf::Color(70, 40, 120) };
    constexpr auto MAP_AREA_BACKGROUND_COLOR{ sf::Color(30, 20, 60) };
    constexpr auto MAP_AREA_ALT_BACKGROUND_COLOR{ sf::Color(40, 30, 80) };
    constexpr auto OUTER_MAP_FRAME_COLOR{ sf::Color(20, 10, 40) };

    constexpr auto SNAKE_HEAD_COLOR{ sf::Color(0, 255, 200) };
    constexpr auto SNAKE_BODY_COLOR{ sf::Color(0, 200, 160) };
    constexpr auto FOOD_COLOR{ sf::Color(255, 80, 120) };
    constexpr auto FOOD_BORDER_COLOR{ sf::Color(255, 140, 160) };

    constexpr auto DEFAULT_TEXT_COLOR{ sf::Color(220, 220, 240) };
    constexpr auto HIGHLIGHT_TEXT_COLOR{ sf::Color(255, 255, 100) };
    constexpr auto TITLE_TEXT_COLOR{ sf::Color(200, 100, 255) };
    constexpr auto TITLE_TEXT_OUTLINE_COLOR{ sf::Color(80, 50, 120) };
    constexpr auto ERROR_TEXT_COLOR{ sf::Color(255, 50, 50) };

    constexpr auto INPUT_BOX_FILL_COLOR{ sf::Color(40, 30, 80, 220) };
    constexpr auto INPUT_BOX_OUTLINE_COLOR{ sf::Color(150, 150, 200) };
    constexpr auto TEXT_OUTLINE_COLOR{ sf::Color(20, 15, 40) };

    constexpr auto MENU_BOX_FILL_COLOR{ sf::Color(40, 30, 80, 180) };
    constexpr auto MENU_BOX_OUTLINE_COLOR{ sf::Color(200, 100, 255, 200) };

    constexpr auto WINDOW_BACKGROUND_COLOR{ sf::Color(50, 30, 100) };
};