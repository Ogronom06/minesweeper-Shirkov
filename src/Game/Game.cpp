#include "Game.h"

Minesweeper::Minesweeper(int w, int h, int m, int cs) : width(w), height(h), mines(m), cellSize(cs) {
    grid.resize(height, std::vector<Cell>(width));


    if (!font.loadFromFile("../Fonts/ofont.ru_Geoform.ttf")) {
    }

    mineCountText.setFont(font);
    mineCountText.setCharacterSize(24);
    mineCountText.setFillColor(sf::Color::Red);
    mineCountText.setPosition(10, height * cellSize + 10);

    gameOverText.setFont(font);
    gameOverText.setCharacterSize(32);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(width * cellSize / 2 - 100, height * cellSize / 2 - 16);
}

void Minesweeper::initializeGrid(int firstClickX, int firstClickY) {
    // Очистка поля
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            grid[y][x].reset();
        }
    }

    // Размещение мин
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distX(0, width - 1);
    std::uniform_int_distribution<> distY(0, height - 1);

    int minesPlaced = 0;
    while (minesPlaced < mines) {
        int x = distX(gen);
        int y = distY(gen);

        if (abs(x - firstClickX) <= 1 && abs(y - firstClickY) <= 1) {
            continue;
        }

        if (!grid[y][x].getIsMine()) {
            grid[y][x].setIsMine(true);
            minesPlaced++;
        }
    }

    // Подсчет мин вокруг ячеек
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (!grid[y][x].getIsMine()) {
                grid[y][x].setAdjacentMines(countAdjacentMines(x, y));
            }
        }
    }
}

int Minesweeper::countAdjacentMines(int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && grid[ny][nx].getIsMine()) {
                count++;
            }
        }
    }
    return count;
}

void Minesweeper::reveal(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height ||
        grid[y][x].getIsRevealed() || grid[y][x].getIsFlagged()) {
        return;
    }

    grid[y][x].reveal();

    if (grid[y][x].getIsMine()) {
        gameOver = true;
        return;
    }

    if (grid[y][x].getAdjacentMines() == 0) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                reveal(x + dx, y + dy);
            }
        }
    }

    checkWinCondition();
}

void Minesweeper::toggleFlag(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height ||
        grid[y][x].getIsRevealed() || gameOver) {
        return;
    }

    bool wasFlagged = grid[y][x].getIsFlagged();
    grid[y][x].toggleFlag();

    if (!wasFlagged && grid[y][x].getIsFlagged()) {
        flagsPlaced++;
    } else if (wasFlagged && !grid[y][x].getIsFlagged()) {
        flagsPlaced--;
    }
}

void Minesweeper::checkWinCondition() {
    int unrevealedSafeCells = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (!grid[y][x].getIsRevealed() && !grid[y][x].getIsMine()) {
                unrevealedSafeCells++;
            }
        }
    }
    gameWon = (unrevealedSafeCells == 0);
}

void Minesweeper::draw(sf::RenderWindow& window) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            sf::RectangleShape cell(sf::Vector2f(cellSize - 2, cellSize - 2));
            cell.setPosition(x * cellSize + 1, y * cellSize + 1);

            if (grid[y][x].getIsRevealed()) {
                if (grid[y][x].getIsMine()) {
                    cell.setFillColor(sf::Color::Red);
                } else {
                    cell.setFillColor(sf::Color(200, 200, 200));
                }
            } else {
                cell.setFillColor(sf::Color(150, 150, 150));
            }

            window.draw(cell);

            // Рамка ячейки
            sf::RectangleShape border(sf::Vector2f(cellSize, cellSize));
            border.setPosition(x * cellSize, y * cellSize);
            border.setFillColor(sf::Color::Transparent);
            border.setOutlineColor(sf::Color::Black);
            border.setOutlineThickness(1);
            window.draw(border);

            // Содержимое ячейки
            if (grid[y][x].getIsRevealed()) {
                if (grid[y][x].getIsMine()) {
                    sf::CircleShape mine(cellSize / 4);
                    mine.setFillColor(sf::Color::Black);
                    mine.setPosition(x * cellSize + cellSize / 4, y * cellSize + cellSize / 4);
                    window.draw(mine);
                } else if (grid[y][x].getAdjacentMines() > 0) {
                    sf::Text number;
                    number.setFont(font);
                    number.setString(std::to_string(grid[y][x].getAdjacentMines()));
                    number.setCharacterSize(20);
                    number.setFillColor(getNumberColor(grid[y][x].getAdjacentMines()));
                    number.setPosition(x * cellSize + 8, y * cellSize + 4);
                    window.draw(number);
                }
            } else if (grid[y][x].getIsFlagged()) {
                // Отрисовка флажка (остается без изменений)
                sf::RectangleShape flagPole(sf::Vector2f(2, cellSize - 10));
                flagPole.setFillColor(sf::Color::Black);
                flagPole.setPosition(x * cellSize + cellSize / 2 - 1, y * cellSize + 5);
                window.draw(flagPole);

                sf::ConvexShape flag(3);
                flag.setPoint(0, sf::Vector2f(x * cellSize + cellSize / 2, y * cellSize + 5));
                flag.setPoint(1, sf::Vector2f(x * cellSize + cellSize / 2, y * cellSize + 15));
                flag.setPoint(2, sf::Vector2f(x * cellSize + cellSize - 5, y * cellSize + 10));
                flag.setFillColor(sf::Color::Red);
                window.draw(flag);
            }
        }
    }

    mineCountText.setString("Mines left: " + std::to_string(mines - flagsPlaced));
    window.draw(mineCountText);

    if (gameOver) {
        gameOverText.setString("Game Over!");
        window.draw(gameOverText);
    } else if (gameWon) {
        gameOverText.setString("Victory!");
        gameOverText.setFillColor(sf::Color::Green);
        window.draw(gameOverText);
    }
}

sf::Color Minesweeper::getNumberColor(int number) {
    switch (number) {
        case 1: return sf::Color::Blue;
        case 2: return sf::Color::Green;
        case 3: return sf::Color::Red;
        case 4: return sf::Color(128, 0, 128);
        case 5: return sf::Color(128, 0, 0);
        case 6: return sf::Color(64, 224, 208);
        case 7: return sf::Color::Black;
        case 8: return sf::Color(128, 128, 128);
        default: return sf::Color::Black;
    }
}

bool Minesweeper::isGameOver() const { return gameOver; }
bool Minesweeper::isGameWon() const { return gameWon; }

void Minesweeper::reset() {
    gameOver = false;
    gameWon = false;
    flagsPlaced = 0;
}
