#include "projectName.hpp"
#include "iconData.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include <iostream>
#include <string_view>
#include <array>
#include <optional>
#include <vector>

import gameSettings;
import coordinate;
import direction;
import map;
import snake;
import renderer;
import inputHnadler;
import food;
import user;
import score;
import scoreManager;
import gameState;
import colors;

auto speedToString(const SnakeSpeed speed) -> std::string_view
{
    switch (speed) {
    case SnakeSpeed::SLOW:
        return "Slow";
    case SnakeSpeed::NORMAL:
        return "Normal";
    case SnakeSpeed::FAST:
        return "Fast";
    default:
        return "Unknown";
    }
}

auto sizeToString(const MapSize size) -> std::string_view
{
    switch (size) {
    case MapSize::SMALL:
        return "Small";
    case MapSize::MEDIUM:
        return "Medium";
    case MapSize::LARGE:
        return "Large";
    default:
        return "Unknown";
    }
}

std::optional<Map> map{};
std::optional<Snake> playerSnake{};
std::optional<Food> food{};
std::optional<Renderer> renderer{};

User user{};
ScoreManager scoreManager{};
GameConfig config{};
int score{};

using namespace std::string_view_literals;
int selectedMainMenuOption{ 0 };
std::array mainMenuOptions{ "Start Game"sv, "High Scores"sv, "Exit"sv };

int selectedSpeedOption{ 1 };
std::array speedOptions{ speedToString(SnakeSpeed::SLOW), speedToString(SnakeSpeed::NORMAL), speedToString(SnakeSpeed::FAST) };
std::array speedOptionsValues{ SnakeSpeed::SLOW, SnakeSpeed::NORMAL, SnakeSpeed::FAST };

int selectedSizeOption{ 1 };
std::array sizeOptions{ sizeToString(MapSize::SMALL), sizeToString(MapSize::MEDIUM), sizeToString(MapSize::LARGE) };
std::array sizeOptionsValues{ MapSize::SMALL, MapSize::MEDIUM, MapSize::LARGE };

std::string usernameInput{};
std::string usernameInputError{};
std::vector<Score> highScores{};
sf::View gameView{};

void initializeNewGame(const sf::RenderWindow& window)
{
    map.emplace(config.mapSize);
    playerSnake.emplace(Coordinate{ map->getGridHeight() / 2u, map->getGridWidth() / 2u }, Direction::RIGHT);
    food.emplace(*map, *playerSnake);
    score = 0;

    gameView.setSize({ static_cast<float>(map->getPixelWidth()), static_cast<float>(map->getPixelHeight()) });
    gameView.setCenter({ map->getPixelWidth() / 2.f, map->getPixelHeight() / 2.f });

    const auto mapPixelWidth{ static_cast<float>(map->getPixelWidth()) };
    const auto mapPixelHeight{ static_cast<float>(map->getPixelHeight()) };
    const auto windowWidth{ static_cast<float>(window.getSize().x) };
    const auto windowHeight{ static_cast<float>(window.getSize().y) };

    auto viewportX{ (windowWidth - mapPixelWidth) / (2.f * windowWidth) };
    auto viewportY{ (windowHeight - mapPixelHeight) / (2.f * windowHeight) };
    auto viewportWidth{ mapPixelWidth / windowWidth };
    auto viewportHeight{ mapPixelHeight / windowHeight };

    viewportX = std::max(0.f, std::min(1.f, viewportX));
    viewportY = std::max(0.f, std::min(1.f, viewportY));
    viewportWidth = std::max(0.f, std::min(1.f, viewportWidth));
    viewportHeight = std::max(0.f, std::min(1.f, viewportHeight));

    gameView.setViewport(sf::FloatRect({ viewportX, viewportY }, { viewportWidth, viewportHeight }));
}

#ifdef _WIN32
#include <windows.h>

auto WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) -> int
#else
auto main() -> int
#endif
{
    auto gameState{ GameState::INITIALIZING };

    constexpr unsigned int uiMargin{ 150 };
    constexpr sf::Vector2u windowSize{
        getMapWidthGrid(MapSize::LARGE) * CellSize + uiMargin,
        getMapHeightGrid(MapSize::LARGE) * CellSize + uiMargin
    };

    sf::RenderWindow window{ sf::VideoMode{ windowSize }, ProjectName.data(), sf::Style::Titlebar | sf::Style::Close };
    if (sf::Image icon{}; icon.loadFromMemory(iconData, iconData_len))
        window.setIcon(icon);
    window.setFramerateLimit(60);

    renderer.emplace(window, CellSize);

    sf::Clock deltaTime{};
    float elapsedTime{ 0.f };

    gameState = GameState::MAIN_MENU;

    while (GameState::EXITING != gameState && window.isOpen()) {
        while (const std::optional event{ window.pollEvent() }) {
            if (event->is<sf::Event::Closed>())
                gameState = GameState::EXITING;

            switch (gameState) {
            case GameState::MAIN_MENU: {
                if (const auto* keyPressed{ event->getIf<sf::Event::KeyPressed>() }) {
                    if (sf::Keyboard::Scan::Up == keyPressed->scancode) {
                        selectedMainMenuOption = selectedMainMenuOption > 0 ? selectedMainMenuOption - 1 : selectedMainMenuOption;
                    } else if (sf::Keyboard::Scan::Down == keyPressed->scancode) {
                        selectedMainMenuOption = selectedMainMenuOption < mainMenuOptions.size() - 1 ? selectedMainMenuOption + 1 : selectedMainMenuOption;
                    } else if (sf::Keyboard::Scan::Enter == keyPressed->scancode) {
                        if (selectedMainMenuOption == 0) {
                            gameState = GameState::USERNAME_INPUT;
                        } else if (selectedMainMenuOption == 1) {
                            highScores = scoreManager.getTopNScores(10);
                            gameState = GameState::VIEW_HIGH_SCORES;
                        } else if (selectedMainMenuOption == 2) {
                            gameState = GameState::EXITING;
                        }
                    } else if (sf::Keyboard::Scan::Escape == keyPressed->scancode) {
                        gameState = GameState::EXITING;
                    }
                }
                break;
            }

            case GameState::USERNAME_INPUT: {
                if (const auto* keyPressed{ event->getIf<sf::Event::KeyPressed>() }) {
                    if (sf::Keyboard::Scan::Enter == keyPressed->scancode) {
                        if (!usernameInput.empty() && user.setName(usernameInput)) {
                            usernameInputError = "";
                            gameState = GameState::SETTINGS_SPEED_SELECTION;
                        } else if (usernameInput.empty()) {
                            usernameInputError = "Name cannot be empty";
                        } else {
                            usernameInputError = "Name must be 3-16 chars long (letters/numbers/_)";
                        }
                    } else if (sf::Keyboard::Scan::Escape == keyPressed->scancode) {
                        gameState = GameState::MAIN_MENU;
                        usernameInput = "";
                        usernameInputError = "";
                    } else if (sf::Keyboard::Scan::Backspace == keyPressed->scancode) {
                        if (!usernameInput.empty())
                            usernameInput.pop_back();
                    }
                } else if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    if (textEntered->unicode < 128 && textEntered->unicode >= 32) {
                        if (usernameInput.size() < 16) {
                            usernameInput += static_cast<char>(textEntered->unicode);
                        }
                    }
                }
                break;
            }

            case GameState::SETTINGS_SPEED_SELECTION: {
                if (const auto* keyPressed{ event->getIf<sf::Event::KeyPressed>() }) {
                    if (sf::Keyboard::Scan::Up == keyPressed->scancode) {
                        selectedSpeedOption = selectedSpeedOption > 0 ? selectedSpeedOption - 1 : selectedSpeedOption;
                    } else if (sf::Keyboard::Scan::Down == keyPressed->scancode) {
                        selectedSpeedOption = selectedSpeedOption < speedOptions.size() - 1 ? selectedSpeedOption + 1 : selectedSpeedOption;
                    } else if (sf::Keyboard::Scan::Enter == keyPressed->scancode) {
                        config.speed = speedOptionsValues[selectedSpeedOption];
                        gameState = GameState::SETTINGS_SIZE_SELECTION;
                    } else if (sf::Keyboard::Scan::Escape == keyPressed->scancode) {
                        selectedSpeedOption = 1;
                        gameState = GameState::USERNAME_INPUT;
                    }
                }
                break;
            }

            case GameState::SETTINGS_SIZE_SELECTION: {
                if (const auto* keyPressed{ event->getIf<sf::Event::KeyPressed>() }) {
                    if (sf::Keyboard::Scan::Up == keyPressed->scancode) {
                        selectedSizeOption = selectedSizeOption > 0 ? selectedSizeOption - 1 : selectedSizeOption;
                    } else if (sf::Keyboard::Scan::Down == keyPressed->scancode) {
                        selectedSizeOption = selectedSizeOption < sizeOptions.size() - 1 ? selectedSizeOption + 1 : selectedSizeOption;
                    } else if (sf::Keyboard::Scan::Enter == keyPressed->scancode) {
                        config.mapSize = sizeOptionsValues[selectedSizeOption];
                        initializeNewGame(window);
                        gameState = GameState::PLAYING;
                        elapsedTime = 0.f;
                        deltaTime.restart();
                    } else if (sf::Keyboard::Scan::Escape == keyPressed->scancode) {
                        selectedSizeOption = 1;
                        gameState = GameState::SETTINGS_SPEED_SELECTION;
                    }
                }
                break;
            }

            case GameState::PLAYING: {
                if (const auto* keyPressed{ event->getIf<sf::Event::KeyPressed>() }) {
                    if (const Direction newDir{ getPendingDirection(keyPressed->scancode, playerSnake->getCurrentDirection()) }; Direction::NONE != newDir) {
                        playerSnake->setPendingDirection(newDir);
                    }
                    if (sf::Keyboard::Scan::Escape == keyPressed->scancode) {
                        gameState = GameState::MAIN_MENU;
                    }
                }
                break;
            }

            case GameState::GAME_OVER:
            case GameState::VIEW_HIGH_SCORES: {
                if (const auto* keyPressed{ event->getIf<sf::Event::KeyPressed>() }) {
                    if (sf::Keyboard::Scan::Enter == keyPressed->scancode || sf::Keyboard::Scan::Escape == keyPressed->scancode) {
                        gameState = GameState::MAIN_MENU;
                    }
                }
                break;
            }
            default: {
                break;
            }
            }
        }

        if (gameState == GameState::PLAYING) {
            elapsedTime += deltaTime.restart().asSeconds();
            if (const auto speedDelay{ getSpeedDelay(config.speed) }; elapsedTime >= speedDelay) {
                elapsedTime -= speedDelay;
                playerSnake->changeDirection();
                playerSnake->move();

                if (playerSnake->getHeadPosition() == food->getPosition()) {
                    playerSnake->grow();
                    food->spawn(*map, *playerSnake);
                    score++;
                }

                if (playerSnake->checkSelfCollision() || map->checkWallCollision(playerSnake->getHeadPosition())) {
                    scoreManager.saveScore({ score, user.getName().data() });
                    gameState = GameState::GAME_OVER;
                }
            }
        }

        window.clear(WINDOW_BACKGROUND_COLOR);

        switch (gameState) {
        case GameState::MAIN_MENU: {
            renderer->drawMainMenu(mainMenuOptions, selectedMainMenuOption);
            break;
        }
        case GameState::USERNAME_INPUT: {
            renderer->drawUsernameInput(usernameInput, "Enter your name", usernameInputError);
            break;
        }
        case GameState::SETTINGS_SPEED_SELECTION: {
            renderer->drawSettings("Select Speed", speedOptions, selectedSpeedOption, speedToString(config.speed));
            break;
        }
        case GameState::SETTINGS_SIZE_SELECTION: {
            renderer->drawSettings("Select Map Size", sizeOptions, selectedSizeOption, sizeToString(config.mapSize));
            break;
        }
        case GameState::PLAYING: {
            if (map && playerSnake && food && renderer) {
                window.setView(window.getDefaultView());

                constexpr float outerThickness{ 8.f };
                const sf::FloatRect viewportRect{ gameView.getViewport() };
                sf::RectangleShape outerFrame{};
                outerFrame.setPosition({
                    viewportRect.position.x * window.getSize().x - outerThickness,
                    viewportRect.position.y * window.getSize().y - outerThickness
                });
                outerFrame.setSize({
                    viewportRect.size.x * window.getSize().x + 2 * outerThickness,
                    viewportRect.size.y * window.getSize().y + 2 * outerThickness
                });
                outerFrame.setFillColor(OUTER_MAP_FRAME_COLOR);
                window.draw(outerFrame);

                sf::RectangleShape mapArea{};
                mapArea.setPosition({
                    viewportRect.position.x * window.getSize().x,
                    viewportRect.position.y * window.getSize().y
                });
                mapArea.setSize({
                    viewportRect.size.x * window.getSize().x,
                    viewportRect.size.y * window.getSize().y
                });
                mapArea.setFillColor(MAP_AREA_BACKGROUND_COLOR);
                window.draw(mapArea);
                window.setView(gameView);
                renderer->drawMapGrid(*map);
                renderer->drawFood(*food);
                renderer->drawSnake(*playerSnake);

                window.setView(window.getDefaultView());
                renderer->drawScore(::score);
            }
            break;
        }
        case GameState::GAME_OVER: {
            renderer->drawGameOver(score);
            break;
        }
        case GameState::VIEW_HIGH_SCORES: {
            renderer->drawHighScores(highScores);
            break;
        }
        default: {
            break;
        }
        }
        window.display();
    }

    return 0;
}
