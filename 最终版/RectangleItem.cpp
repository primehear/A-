#include "RectangleItem.h"
#include <cmath>
#include <iostream>

RectangleItem::RectangleItem() : length(0), width(0) {}
RectangleItem::RectangleItem(double length, double width) : length(length), width(width) {}

void RectangleItem::setLength(double l) {
    length = l;
}
void RectangleItem::setWidth(double w) {
    width = w;
}
double RectangleItem::getLength()const {
    return length;
}
double RectangleItem::getWidth()const {
    return width;
}
bool RectangleItem::isValid() const {
    if (length <= 0 || width <= 0) return false;
    return length > 0 && width > 0;
}
double RectangleItem::calPerimeter() const {
    return 2.0 * (length + width);
}

double RectangleItem::calArea() const {
    return length * width;
}
void RectangleItem::printShape() const {
    if (!isValid()) {
        std::cout << "输入的边不能构成长方形" << std::endl;
        return;
    }
    std::cout << "长方形的长和宽为：" << length << ", "
        << width << std::endl;
}