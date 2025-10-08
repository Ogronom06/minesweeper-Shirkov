#pragma once

class Cell {
private:
    bool isMine = false;        // Является ли ячейка миной
    bool isRevealed = false;    // Открыта ли ячейка
    bool isFlagged = false;     // Помечена ли ячейка флажком
    int adjacentMines = 0;      // Количество мин вокруг ячейки

public:
    // Конструкторы
    Cell() = default;
    Cell(bool mine, bool revealed, bool flagged, int adjacent);

    // Геттеры
    bool getIsMine() const;
    bool getIsRevealed() const;
    bool getIsFlagged() const;
    int getAdjacentMines() const;

    // Сеттеры
    void setIsMine(bool mine);
    void setIsRevealed(bool revealed);
    void setIsFlagged(bool flagged);
    void setAdjacentMines(int count);

    // Методы для изменения состояния
    void reveal();
    void toggleFlag();
    void reset();
};
