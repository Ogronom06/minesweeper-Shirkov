#include <SFML/Graphics.hpp>
#include "Game/Game.h"
#include "DifficultySelector/DifficultySelector.h"
#include <iostream>

enum class GameState {
    SelectingDifficulty,
    Playing,
    GameOver,
    Victory
};


int calculateCellSize(int width, int height) {
    // Максимальные размеры игрового поля в пикселях
    const int maxWidth = 780;  // 800 - небольшие отступы
    const int maxHeight = 550; // 600 - место для статусной строки

    // Рассчитываем максимальный размер клетки
    int cellX = maxWidth / width;
    int cellY = maxHeight / height;

    // Берем меньший размер чтобы все поместилось
    int calculatedSize = std::min(cellX, cellY);

    // Ограничиваем минимальный и максимальный размер
    if (calculatedSize < 20) calculatedSize = 20;
    if (calculatedSize > 50) calculatedSize = 50;

    return calculatedSize;
}


int main() {
    //sf::RenderWindow window(sf::VideoMode(800, 600), "Minesweeper");
    sf::RenderWindow window(sf::VideoMode(800, 600), "Minesweeper", sf::Style::Titlebar | sf::Style::Close);

    DifficultySelector selector;
    Minesweeper* game = nullptr;

    GameState gameState = GameState::SelectingDifficulty;
    bool firstClick = true;

    // Параметры по умолчанию
    int width = 16, height = 16, mines = 40, cellSize = 30;

    // Кнопка старта игры
    sf::RectangleShape startButton;
    sf::Text startButtonText;
    sf::Font font;

    if (font.loadFromFile("../Fonts/ofont.ru_Geoform.ttf")) {
        startButtonText.setFont(font);
        startButtonText.setString("Start Game");
        startButtonText.setCharacterSize(20);
        startButtonText.setFillColor(sf::Color::White);
    }

    startButton.setSize(sf::Vector2f(150, 50));
    startButton.setFillColor(sf::Color::Green);
    startButton.setOutlineColor(sf::Color::Black);
    startButton.setOutlineThickness(2);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                if (gameState == GameState::SelectingDifficulty) {
                    // Обработка выбора сложности
                    int selected = selector.handleClick(event.mouseButton.x, event.mouseButton.y);
                    if (selected != -1) {
                        selector.getSelectedDifficulty(width, height, mines);

                        // Рассчитываем размер клетки в зависимости от сложности
                        if (width == 9) cellSize = 50;
                        else if (width == 16) cellSize = 35;
                        else if (width == 30) cellSize = 25;

                      //  std::cout << "Difficulty selected: " << width << "x" << height << " with " << mines << " mines" << std::endl;
                    }

                    if (startButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        if (game != nullptr) {
                            delete game;
                        }
                        cellSize = calculateCellSize(width, height); // Добавь эту функцию
                        game = new Minesweeper(width, height, mines, cellSize); // Передаем cellSize
                        selector.isVisible = false;
                        gameState = GameState::Playing;
                        firstClick = true;
                        std::cout << "Game started! Cell size: " << cellSize << std::endl;
                    }
                    // === КОНЕЦ ВСТАВКИ ===
                }
                else if (gameState == GameState::Playing) {
                    // Клик в игровом поле
                    int x = event.mouseButton.x / cellSize;
                    int y = event.mouseButton.y / cellSize;

                    if (x >= 0 && x < width && y >= 0 && y < height) {
                        if (firstClick) {
                            game->initializeGrid(x, y);
                            firstClick = false;
                        }

                        if (event.mouseButton.button == sf::Mouse::Left) {
                            game->reveal(x, y);
                        }
                        else if (event.mouseButton.button == sf::Mouse::Right) {
                            game->toggleFlag(x, y);
                        }

                        if (game->isGameOver()) {
                            gameState = GameState::GameOver;
                        }
                        else if (game->isGameWon()) {
                            gameState = GameState::Victory;
                        }
                    }
                }
                else if (gameState == GameState::GameOver || gameState == GameState::Victory) {
                    // Возврат к выбору сложности при клике
                    selector.isVisible = true;
                    gameState = GameState::SelectingDifficulty;
                    firstClick = true;
                }
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    if (gameState == GameState::Playing) {
                        // Возврат к выбору сложности
                        selector.isVisible = true;
                        gameState = GameState::SelectingDifficulty;
                        firstClick = true;
                    }
                    else {
                        window.close();
                    }
                }
                else if (event.key.code == sf::Keyboard::R) {
                    // Рестарт игры
                    if (game != nullptr) {
                        delete game;
                        game = new Minesweeper(width, height, mines);
                        gameState = GameState::Playing;
                        firstClick = true;
                    }
                }
            }
        }

        // Отрисовка
        window.clear(sf::Color(240, 240, 240));

        if (gameState == GameState::SelectingDifficulty) {
            // Отрисовка селектора сложности
            selector.draw(window);

            // Позиционирование и отрисовка кнопки старта
            startButton.setPosition(325, 400);
            startButtonText.setPosition(340, 410);
            window.draw(startButton);
            window.draw(startButtonText);
        }
        else if (gameState == GameState::Playing || gameState == GameState::GameOver || gameState == GameState::Victory) {
            // Отрисовка игры
            if (game != nullptr) {
                game->draw(window);
            }

            // Отображение сообщения о результате
            if (gameState == GameState::GameOver || gameState == GameState::Victory) {
                sf::Text message;
                message.setFont(font);
                message.setCharacterSize(24);
                message.setFillColor(gameState == GameState::GameOver ? sf::Color::Red : sf::Color::Green);
                message.setPosition(300, 10);

                if (gameState == GameState::GameOver) {
                    message.setString("Game Over!");
                }
                else {
                    message.setString("You Win!");
                }

                window.draw(message);

                // Подсказка
                sf::Text hint;
                hint.setFont(font);
                hint.setString("Click anywhere to continue");
                hint.setCharacterSize(16);
                hint.setFillColor(sf::Color::Black);
                hint.setPosition(300, 40);
                window.draw(hint);
            }
        }

        window.display();
    }

    if (game != nullptr) {
        delete game;
    }

    return 0;
}
