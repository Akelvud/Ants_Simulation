#ifndef ANTS_SIMULATION_COLOR_H
#define ANTS_SIMULATION_COLOR_H




class Color {
public:
    Color();
    Color(int, int, int);

    bool operator!=(const Color&);

    int getR() const;
    int getG() const;
    int getB() const;
private:
    int r_;
    int g_;
    int b_;
};


#endif //ANTS_SIMULATION_COLOR_H
