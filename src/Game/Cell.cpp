#include "Cell.h"

Cell::Cell(bool mine, bool revealed, bool flagged, int adjacent)
    : isMine(mine), isRevealed(revealed), isFlagged(flagged), adjacentMines(adjacent) {}

// Геттеры
bool Cell::getIsMine() const { return isMine; }
bool Cell::getIsRevealed() const { return isRevealed; }
bool Cell::getIsFlagged() const { return isFlagged; }
int Cell::getAdjacentMines() const { return adjacentMines; }

// Сеттеры
void Cell::setIsMine(bool mine) { isMine = mine; }
void Cell::setIsRevealed(bool revealed) { isRevealed = revealed; }
void Cell::setIsFlagged(bool flagged) { isFlagged = flagged; }
void Cell::setAdjacentMines(int count) { adjacentMines = count; }

// Методы для изменения состояния
void Cell::reveal() {
    if (!isFlagged) {
        isRevealed = true;
    }
}

void Cell::toggleFlag() {
    if (!isRevealed) {
        isFlagged = !isFlagged;
    }
}

void Cell::reset() {
    isMine = false;
    isRevealed = false;
    isFlagged = false;
    adjacentMines = 0;
}
