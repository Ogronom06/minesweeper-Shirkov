#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <string>
#include "Cell.h"

class Minesweeper {
private:
    std::vector<std::vector<Cell>> grid;  // Игровое поле
    int width, height, mines;             // Ширина, высота и количество мин
    int cellSize = 30;                    // Размер ячейки в пикселях
    bool gameOver = false;                // Флаг окончания игры (проигрыш)
    bool gameWon = false;                 // Флаг победы
    int flagsPlaced = 0;                  // Количество установленных флажков

    sf::Font font;                        // Шрифт для текста
    sf::Text mineCountText;               // Текст с количеством оставшихся мин
    sf::Text gameOverText;                // Текст окончания игры

public:
    Minesweeper(int w, int h, int m, int cellSize=35);
    void initializeGrid(int firstClickX, int firstClickY);
    void reveal(int x, int y);
    void toggleFlag(int x, int y);
    void draw(sf::RenderWindow& window);
    bool isGameOver() const;
    bool isGameWon() const;
    void reset();

private:
    int countAdjacentMines(int x, int y);
    void checkWinCondition();
    sf::Color getNumberColor(int number);
};
