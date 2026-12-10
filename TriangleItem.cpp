#include "TriangleItem.h"
#include <iostream>
#include <cmath>

TriangleItem::TriangleItem() : m_a(0), m_b(0), m_c(0) {}

TriangleItem::TriangleItem(int a, int b, int c) : m_a(a), m_b(b), m_c(c) {}

void TriangleItem::setSize(int a, int b, int c)
{
    m_a = a; m_b = b; m_c = c;
}

// 合法性：三边为正且满足任意两边之和大于第三边
bool TriangleItem::isValid() const
{
    if (m_a <= 0 || m_b <= 0 || m_c <= 0) return false;
    return (m_a + m_b > m_c) && (m_a + m_c > m_b) && (m_b + m_c > m_a);
}

double TriangleItem::calPerimeter() const
{
    if (!isValid()) return -1;
    return m_a + m_b + m_c;
}

// 海伦公式
double TriangleItem::calArea() const
{
    if (!isValid()) return -1.0;
    double p = calPerimeter() / 2.0;
    return std::sqrt(p * (p - m_a) * (p - m_b) * (p - m_c));
}

void TriangleItem::printShape() const
{
    if (!isValid()) {
        std::cout << "输入的三边不能构成三角形" << std::endl;
        return;
    }
    std::cout << "三角形的三边长度为：" << m_a << ", "
              << m_b << ", " << m_c << std::endl;
}
