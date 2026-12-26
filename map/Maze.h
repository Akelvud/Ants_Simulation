#ifndef ANTS_SIMULATION_MAZE_H
#define ANTS_SIMULATION_MAZE_H

#include <vector>

// Random maze of rooms with walls between them, every room can be reached. Knows nothing about the cells of the map.
class Maze {
public:
    // Sizes are made odd, so that there is a middle room. loopChance is the chance of every wall to be removed.
    Maze(int maxColumns, int maxRows, double loopChance);

    int getColumns() const;
    int getRows() const;

    // There is always a wall around the maze
    bool hasLeftWall(int column, int row) const;
    bool hasTopWall(int column, int row) const;
private:
    struct Room {
        bool visited = false;
        bool leftWall = true;
        bool topWall = true;
    };

    int columns_;
    int rows_;
    std::vector<Room> rooms_; // row by row

    void carvePassages();
    void addLoops(double chance);

    Room& roomAt(int column, int row);
    const Room& roomAt(int column, int row) const;
};


#endif //ANTS_SIMULATION_MAZE_H
