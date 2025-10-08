#include "DifficultySelector.h"

DifficultySelector::DifficultySelector() {
    // Загрузка шрифта
    if (!font.loadFromFile("../Fonts/ofont.ru_Geoform.ttf")) {
        // Шрифт не загрузился, но продолжим
    }

    // Фон
    background.setSize(sf::Vector2f(400, 250));
    background.setFillColor(sf::Color(240, 240, 240));
    background.setOutlineColor(sf::Color::Black);
    background.setOutlineThickness(2);
    background.setPosition(200, 150);

    // Заголовок
    titleText.setFont(font);
    titleText.setString("Select Difficulty");
    titleText.setCharacterSize(24);
    titleText.setFillColor(sf::Color::Black);
    titleText.setPosition(280, 170);

    // Опции сложности
    std::vector<std::tuple<std::string, int, int, int>> difficulties = {
        {"Easy (9x9, 10 mines)", 9, 9, 10},
        {"Medium (16x16, 40 mines)", 16, 16, 40},
        {"Hard (30x16, 99 mines)", 30, 16, 99}
    };

    float startY = 220.f;
    float spacing = 60.f;

    for (size_t i = 0; i < difficulties.size(); ++i) {
        DifficultyOption option;

        const auto& [name, w, h, m] = difficulties[i];
        option.width = w;
        option.height = h;
        option.mines = m;
        option.isSelected = (i == selectedIndex);

        // Кнопка выбора
        option.button.setSize(sf::Vector2f(300, 40));
        option.button.setPosition(250, startY + i * spacing);
        option.button.setFillColor(sf::Color(200, 200, 200));
        option.button.setOutlineColor(sf::Color::Black);
        option.button.setOutlineThickness(1);

        // Круг радио-кнопки
        option.radioCircle.setRadius(8);
        option.radioCircle.setPosition(260, startY + i * spacing + 12);
        option.radioCircle.setFillColor(option.isSelected ? sf::Color::Blue : sf::Color::White);
        option.radioCircle.setOutlineColor(sf::Color::Black);
        option.radioCircle.setOutlineThickness(1);

        // Текст
        option.text.setFont(font);
        option.text.setString(name);
        option.text.setCharacterSize(16);
        option.text.setFillColor(sf::Color::Black);
        option.text.setPosition(285, startY + i * spacing + 8);

        options.push_back(option);
    }
}

void DifficultySelector::draw(sf::RenderWindow& window) {
    if (!isVisible) return;

    window.draw(background);
    window.draw(titleText);

    for (auto& option : options) {
        window.draw(option.button);
        window.draw(option.radioCircle);
        window.draw(option.text);
    }
}

int DifficultySelector::handleClick(int x, int y) {
    if (!isVisible) return -1;

    for (size_t i = 0; i < options.size(); ++i) {
        if (options[i].button.getGlobalBounds().contains(x, y)) {
            // Сбрасываем все выборы
            for (auto& opt : options) {
                opt.isSelected = false;
                opt.radioCircle.setFillColor(sf::Color::White);
            }

            // Устанавливаем новый выбор
            options[i].isSelected = true;
            options[i].radioCircle.setFillColor(sf::Color::Blue);
            selectedIndex = i;

            return i; // Возвращаем индекс выбранной сложности
        }
    }

    return -1; // Клик не по кнопке
}

void DifficultySelector::getSelectedDifficulty(int& width, int& height, int& mines) {
    if (selectedIndex >= 0 && selectedIndex < options.size()) {
        width = options[selectedIndex].width;
        height = options[selectedIndex].height;
        mines = options[selectedIndex].mines;
    }
}
