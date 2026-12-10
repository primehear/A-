#include "CircleItem.h"
#include <iostream>
#include <cmath>

CircleItem::CircleItem(): radius(0){}

CircleItem::CircleItem(double radius): radius(radius){}

void CircleItem::setRadius(double r) {
	radius = r;
}
double CircleItem::getRadius() const {
    return radius;
}

bool CircleItem::isValid() const {
    return radius > 0;
}

double CircleItem::calPerimeter() const {
    return 2.0 * PI * radius;
}

double CircleItem::calArea() const {
    return PI * radius * radius;
}

void CircleItem::printShape() const {
    std::cout << "========== 圆形 ==========" << std::endl;
    std::cout << "已知半径: r = " << radius << std::endl;
}