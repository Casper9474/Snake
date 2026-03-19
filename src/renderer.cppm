module;
#include <SFML/Graphics.hpp>
#include "fontData.hpp"
#include <filesystem>
#include <vector>
#include <string_view>
#include <span>
export module renderer;

import snake;
import map;
import coordinate;
import food;
import score;
import gameSettings;
import colors;

export class Renderer {
public:
    Renderer(sf::RenderWindow& win, const int cellSize)
        : m_window(win), m_currentCellSize(cellSize)
    {
        if (!m_font.openFromMemory(fontData, fontData_len))
            throw std::runtime_error("Could not load font");
    }

    void drawSnake(const Snake& snake)
    {
        const auto& body{ snake.getBody() };
        if (body.empty())
            return;

        drawGridCell(body.front(), SNAKE_HEAD_COLOR);

        for (size_t i{ 1 }; i < body.size(); ++i) {
            drawGridCell(body[i], SNAKE_BODY_COLOR);
        }
    }

    void drawMapGrid(const Map& map)
    {
        sf::RectangleShape cellShape(sf::Vector2f(static_cast<float>(m_currentCellSize), static_cast<float>(m_currentCellSize)));

        for (unsigned int y{ 0 }; y < map.getGridHeight(); ++y) {
            for (unsigned int x{ 0 };
                 x < map.getGridWidth(); ++x) {
                if ((x + y) % 2 != 0) {
                    cellShape.setPosition({ static_cast<float>(x * m_currentCellSize), static_cast<float>(y * m_currentCellSize) });
                    cellShape.setFillColor(MAP_AREA_ALT_BACKGROUND_COLOR);
                    m_window.draw(cellShape);
                }
            }
        }
    }

    void drawFood(const Food& food)
    {
        drawGridCell(food.getPosition(), FOOD_COLOR, 1, FOOD_BORDER_COLOR);
    }

    void drawText(const std::string_view string, const sf::Vector2f position, const unsigned int size, sf::Color color = DEFAULT_TEXT_COLOR, bool centered = false, bool outlined = false, sf::Color outlineColor = TEXT_OUTLINE_COLOR, float outlineThickness = 1.5f)
    {
        sf::Text text{ m_font, string.data(), size };
        text.setFillColor(color);

        if (centered) {
            const sf::FloatRect bounds{ text.getLocalBounds() };
            text.setOrigin({ bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f });
        }
        if (outlined) {
            text.setOutlineColor(outlineColor);
            text.setOutlineThickness(outlineThickness);
        }
        text.setPosition(position);
        m_window.draw(text);
    }

    void drawScore(const unsigned int score)
    {
        drawText("Score: " + std::to_string(score), { 20.f, 15.f }, 36, DEFAULT_TEXT_COLOR, false, true);
    }

    void drawGameOver(const unsigned int score)
    {
        sf::Vector2f center(m_window.getSize().x / 2.f, m_window.getSize().y / 2.f);
        drawText("GAME OVER", { center.x, center.y - 70 }, 70, ERROR_TEXT_COLOR, true, true);
        drawText("Final Score: " + std::to_string(score), { center.x, center.y }, 36, DEFAULT_TEXT_COLOR, true, true);
        drawText("Press <Enter> or <Esc> to return to menu", { center.x, center.y + 60 }, 30, HIGHLIGHT_TEXT_COLOR, true, true);
    }

    void drawMainMenu(const std::span<std::string_view> options, const unsigned int selectedOption)
    {
        constexpr float titleTextSize{ 80.f };
        constexpr float spacingAfterTitle{ 30.f };
        constexpr float optionLineHeight{ 55.f };

        float totalMenuContentHeight{ titleTextSize };
        if (!options.empty()) {
            totalMenuContentHeight += spacingAfterTitle;
            totalMenuContentHeight += options.size() * optionLineHeight;
        }
        float currentY{ (m_window.getSize().y - totalMenuContentHeight) / 2.f };
        float textCenterX{ m_window.getSize().x / 2.f };

        drawText(
            "SNAKE",
            { textCenterX, currentY + titleTextSize / 2.f },
            static_cast<unsigned int>(titleTextSize),
            TITLE_TEXT_COLOR,
            true,
            true,
            TITLE_TEXT_OUTLINE_COLOR,
            3.f);

        currentY += titleTextSize;

        if (!options.empty()) {
            currentY += spacingAfterTitle;
            for (size_t i{ 0 }; i < options.size(); ++i) {
                auto color{ DEFAULT_TEXT_COLOR };
                unsigned int fontSize{ 40 };
                if (i == selectedOption) {
                    color = HIGHLIGHT_TEXT_COLOR;
                    fontSize = 44;
                }
                float optionCenterY{ currentY + optionLineHeight / 2.f };
                drawText(options[i], { textCenterX, optionCenterY }, fontSize, color, true, true);
                currentY += optionLineHeight;
            }
        }
    }

    void drawUsernameInput(const std::string& input, const std::string_view prompt, const std::string_view errorMsg = "")
    {
        sf::Vector2f center(m_window.getSize().x / 2.f, m_window.getSize().y / 2.f);
        drawText(prompt, { center.x, center.y - 90.f }, 38, DEFAULT_TEXT_COLOR, true, true);

        sf::RectangleShape inputBox(sf::Vector2f(350, 55));
        inputBox.setOrigin({ inputBox.getSize().x / 2.f, inputBox.getSize().y / 2.f });
        inputBox.setPosition({ center.x, center.y - 10.f });
        inputBox.setFillColor(INPUT_BOX_FILL_COLOR);
        inputBox.setOutlineColor(INPUT_BOX_OUTLINE_COLOR);
        inputBox.setOutlineThickness(2.f);
        m_window.draw(inputBox);
        std::string displayInput{ input };
        static sf::Clock cursorClock;
        if (const bool showCursor{ static_cast<int>(cursorClock.getElapsedTime().asSeconds() * 2.f) % 2 == 0 }; showCursor && input.length() < 16) {
            displayInput += '_';
        } else if (!showCursor && input.length() < 16) {
            displayInput += ' ';
        }

        sf::Text inputTextObj{ m_font, displayInput, 34 };
        inputTextObj.setFillColor(DEFAULT_TEXT_COLOR);
        const sf::Text referenceText(m_font, "X", 34);
        auto refBounds{ referenceText.getLocalBounds() };
        auto textPosX{ inputBox.getPosition().x - inputBox.getSize().x / 2.f + 15.f };
        auto textPosY{ inputBox.getPosition().y - (refBounds.position.y + refBounds.size.y / 2.f) };
        inputTextObj.setPosition({ textPosX, textPosY });

        m_window.draw(inputTextObj);

        if (!errorMsg.empty())
            drawText(errorMsg, { center.x, center.y + 55.f }, 26, ERROR_TEXT_COLOR, true, true);
        drawText("Press <Enter> to confirm, <Esc> back", { center.x, center.y + 100.f }, 26, HIGHLIGHT_TEXT_COLOR, true, true);
    }

    void drawSettings(const std::string_view title, const std::span<std::string_view> options, const unsigned int selectedOption, const std::string_view currentValue)
    {
        auto xPos{ m_window.getSize().x / 2.f };
        auto yPos{ m_window.getSize().y / 2.f - (options.size() * 55.f) / 2.f };

        drawText(title, { xPos, yPos - 100.f }, 54, TITLE_TEXT_COLOR, true, true, TITLE_TEXT_OUTLINE_COLOR);

        if (!currentValue.empty()) {
            using namespace std::string_literals;
            drawText("Current: "s + currentValue.data(), { xPos, yPos - 55.f }, 30, HIGHLIGHT_TEXT_COLOR, true, true);
        }

        for (size_t i{ 0 }; i < options.size(); ++i) {
            sf::Color color{ DEFAULT_TEXT_COLOR };
            unsigned int fontSize = 38;
            if (i == selectedOption) {
                color = HIGHLIGHT_TEXT_COLOR;
                fontSize = 42;
            }
            drawText(options[i], { xPos, yPos + i * 55.f }, fontSize, color, true, true);
        }
        drawText("Press <Enter> to confirm, <Esc> back", { xPos, yPos + options.size() * 55.f + 40.f }, 26, HIGHLIGHT_TEXT_COLOR, true, true);
    }

    void drawHighScores(const std::vector<Score>& scores)
    {
        auto xPos{ m_window.getSize().x / 2.f };
        auto yPos{ 100.f };

        drawText("High Scores", { xPos, yPos }, 60, TITLE_TEXT_COLOR, true, true);
        yPos += 70.f;

        if (scores.empty()) {
            drawText("No scores yet!", { xPos, yPos + 40.f }, 34, DEFAULT_TEXT_COLOR, true, true);
        } else {
            for (size_t i{ 0 }; i < scores.size(); ++i) {
                if (i >= 10)
                    break;
                auto rank{ std::to_string(i + 1) + ". " };
                auto scoreText{ scores[i].name + ": " + std::to_string(scores[i].score) };
                drawText(rank + scoreText, { xPos, yPos + i * 40.f }, 32, DEFAULT_TEXT_COLOR, true, true);
            }

        }
        drawText("Press <Enter> or <Esc> to return to menu", { xPos, m_window.getSize().y - 60.f }, 28, HIGHLIGHT_TEXT_COLOR, true, true);
    }

private
:
    sf::RenderWindow& m_window;
    sf::Font m_font;
    int m_currentCellSize{};

    void drawGridCell(const Coordinate gridPos, const sf::Color color, const int borderThickness = 0, const sf::Color borderColor = sf::Color::Transparent)
    {
        sf::RectangleShape cellShape(sf::Vector2f(m_currentCellSize - borderThickness * 2, m_currentCellSize - borderThickness * 2));
        cellShape.setPosition({ static_cast<float>(gridPos.x * m_currentCellSize + borderThickness),
                                static_cast<float>(gridPos.y * m_currentCellSize + borderThickness) });

        cellShape.setFillColor(color);

        if (borderThickness > 0) {
            cellShape.setOutlineThickness(static_cast<float>(borderThickness));
            cellShape.setOutlineColor(borderColor);
        }
        m_window.draw(cellShape);
    }

};