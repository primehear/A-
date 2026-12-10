#include "SquareItem.h"
#include <iostream>
#include <cmath>

SquareItem::SquareItem() : m_side(0) {}
SquareItem::SquareItem(double side) : m_side(side) {}

void SquareItem::setSide(double side) { m_side = side; }

bool SquareItem::isValid() const { return m_side > 0; }

double SquareItem::calPerimeter() const { return isValid() ? 4 * m_side : -1; }

double SquareItem::calArea() const { return isValid() ? m_side * m_side : -1.0; }

void SquareItem::printShape() const
{
    if (!isValid()) {
        std::cout << "输入的边长不能构成正方形" << std::endl;
        return;
    }
    std::cout << "正方形的边长为：" << m_side << std::endl;
}
