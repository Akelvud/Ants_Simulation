#include "Map.h"


Map::Map(int width, int height) : width_(width), height_(height) {
     cells_ = vector<vector<MapCell>>(width_,vector<MapCell>(height_));

     int cx = width_ / 2;
     int cy = height_ / 2;

     int fx = rand() % width_;
     int fy = rand() % height_;
     for (int x = 0; x < width_; x++) {
         for (int y = 0; y < height_; y++) {
             double dist;
             dist = sqrt(double((x - cx) * (x - cx) + (y - cy) * (y - cy)));
             if (dist <= 1) {
                 cells_[x][y].setType(PointType::HOME);
             }


         }
     }

     for (int i = 0; i < 10; i++) {
         int fx = rand() % width_;
         int fy = rand() % height_;
         for (int x = 0; x < width_; x++) {
             for (int y = 0; y < height_; y++) {
                 double dist;
                 dist = sqrt(double((x - fx) * (x - fx) + (y - fy) * (y - fy)));
                 if (dist <= 10.) {
                     cells_[x][y].setType(PointType::FOOD);
                 }

             }
         }
     }

     for (int x = 0; x < width_; x++) {
         for (int y = 0; y < height_; y++) {
             if (cells_[x][y].getType() == PointType::HOME) homeCells_.insert({x, y});
             if (cells_[x][y].getType() == PointType::FOOD) foodCells_.insert({x, y});
         }
     }
}

PointType Map::getPointType(int x, int y) const {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) return PointType::EMPTY;
    return cells_[x][y].getType();
}

int Map::getWidth() const {
    return width_;
}
int Map::getHeight() const {
    return height_;
}

void Map::deleteFood(int x, int y) {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) return;
    if (cells_[x][y].getType() == PointType::FOOD) {
        cells_[x][y].setType(PointType::EMPTY);
        foodCells_.erase({x, y});
    }
}
void Map::addPheromone(int x, int y, double amount) {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) return;
    cells_[x][y].changePheromone(amount);
    pheromoneCells_.insert({x, y});
}

void Map::evaporatePheromone(double amount) {
    for (auto it = pheromoneCells_.begin(); it != pheromoneCells_.end();) {
        MapCell& cell = cells_[it->first][it->second];
        cell.changePheromone(-amount);
        if (cell.getPheromone() == 0) {
            it = pheromoneCells_.erase(it);
        } else {
            ++it;
        }
    }
}

double Map::getPheromone(int x, int y) const {
    if (x < 0 || y < 0 || x >= width_ || y >= height_) return 0;
    return cells_[x][y].getPheromone();
}

const set<Position>& Map::getHomeCells() const {
    return homeCells_;
}
const set<Position>& Map::getFoodCells() const {
    return foodCells_;
}
const set<Position>& Map::getPheromoneCells() const {
    return pheromoneCells_;
}
