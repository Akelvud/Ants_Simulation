#include "Maze.h"

#include <cstdlib>

namespace {
    int toOdd(int size) {
        if (size < 1) return 1;
        return size % 2 == 0 ? size - 1 : size;
    }
}

Maze::Maze(int maxColumns, int maxRows, double loopChance)
    : columns_(toOdd(maxColumns)), rows_(toOdd(maxRows)), rooms_(columns_ * rows_) {
    carvePassages();
    addLoops(loopChance);
}

// Walks to random unvisited neighbours and removes walls on the way, goes back from dead ends
void Maze::carvePassages() {
    struct Place {
        int column;
        int row;
    };
    const Place STEPS[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    std::vector<Place> path = {{columns_ / 2, rows_ / 2}};
    roomAt(columns_ / 2, rows_ / 2).visited = true;
    while (!path.empty()) {
        Place current = path.back();

        std::vector<Place> neighbours;
        for (const Place& step : STEPS) {
            int column = current.column + step.column;
            int row = current.row + step.row;
            bool inside = column >= 0 && column < columns_ && row >= 0 && row < rows_;
            if (inside && !roomAt(column, row).visited) neighbours.push_back({column, row});
        }
        if (neighbours.empty()) {
            path.pop_back();
            continue;
        }

        Place next = neighbours[rand() % neighbours.size()];
        // The wall belongs to the room to the right of it or below it
        if (next.column > current.column) roomAt(next.column, next.row).leftWall = false;
        if (next.column < current.column) roomAt(current.column, current.row).leftWall = false;
        if (next.row > current.row) roomAt(next.column, next.row).topWall = false;
        if (next.row < current.row) roomAt(current.column, current.row).topWall = false;
        roomAt(next.column, next.row).visited = true;
        path.push_back(next);
    }
}

void Maze::addLoops(double chance) {
    for (int row = 0; row < rows_; row++) {
        for (int column = 0; column < columns_; column++) {
            Room& room = roomAt(column, row);
            if (column > 0 && rand() % 1000 < chance * 1000) room.leftWall = false;
            if (row > 0 && rand() % 1000 < chance * 1000) room.topWall = false;
        }
    }
}

int Maze::getColumns() const {
    return columns_;
}
int Maze::getRows() const {
    return rows_;
}

bool Maze::hasLeftWall(int column, int row) const {
    return roomAt(column, row).leftWall;
}
bool Maze::hasTopWall(int column, int row) const {
    return roomAt(column, row).topWall;
}

Maze::Room& Maze::roomAt(int column, int row) {
    return rooms_[row * columns_ + column];
}
const Maze::Room& Maze::roomAt(int column, int row) const {
    return rooms_[row * columns_ + column];
}
