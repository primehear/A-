#include "RhombusItem.h"
#include <iostream>
#include <cmath>

RhombusItem::RhombusItem() : d1(0), d2(0), side(0) {}

RhombusItem::RhombusItem(double d1, double d2, double side) : d1(d1), d2(d2), side(side) {}

void RhombusItem::setDiagonals(double d1, double d2) {
    this->d1 = d1;
    this->d2 = d2;
}
void RhombusItem::setSide(double s) {
    side = s;
}
double RhombusItem::getD1() const {
    return d1;
}

double RhombusItem::getD2() const {
    return d2;
}

double RhombusItem::getSide() const {
    return side;
}
bool RhombusItem::isValid()const {
    return d1 > 0 && d2 > 0 && side > 0;
}
double RhombusItem::calPerimeter() const {
    return 4.0 * side;
}

double RhombusItem::calArea() const {
    return d1 * d2 / 2.0;
}

void RhombusItem::printShape() const {
    std::cout << "========== 菱形 ==========" << std::endl;
    std::cout << "已知对角线1: d1 = " << d1 << ", 对角线2: d2 = " << d2 << ", 边长: side = " << side << std::endl;
}