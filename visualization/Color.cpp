#include "Color.h"

Color::Color() {
    r_ = 255;
    g_ = 255;
    b_ = 255;
}
Color::Color(int r, int g, int b) : r_(r), g_(g), b_(b) {};

int Color::getR() const {return r_;}
int Color::getG() const {return g_;}
int Color::getB() const {return b_;}


bool Color::operator!=(const Color & elem) {
    return (getR() != elem.getR()) ||
            (getG() != elem.getG()) ||
            (getB() != elem.getB());
}