#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class DifficultySelector {
private:
    struct DifficultyOption {
        sf::RectangleShape button;
        sf::CircleShape radioCircle;
        sf::Text text;
        bool isSelected;
        int width, height, mines;
    };

    sf::Font font;
    std::vector<DifficultyOption> options;
    sf::Text titleText;
    sf::RectangleShape background;
    int selectedIndex = 1; // По умолчанию средняя сложность

public:
    DifficultySelector();
    void draw(sf::RenderWindow& window);
    int handleClick(int x, int y);
    void getSelectedDifficulty(int& width, int& height, int& mines);
    bool isVisible = true;
};
