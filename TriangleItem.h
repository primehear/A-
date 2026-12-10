#pragma once
#include "GeometryItem.h"

// 三角形子类：继承 GeometryItem，只需实现差异化的三个公式与打印。
class TriangleItem : public GeometryItem {
private:
    int m_a, m_b, m_c;   // 三边

public:
    TriangleItem();
    TriangleItem(int a, int b, int c);

    void setSize(int a, int b, int c);

    // 实现基类纯虚接口
    bool   isValid()      const override;
    double calPerimeter() const override;
    double calArea()      const override;
    void   printShape()   const override;
    std::string name()    const override { return "三角形"; }
    std::string serializeParams() const override {
        return std::to_string(m_a) + " " + std::to_string(m_b) + " " + std::to_string(m_c);
    }

    // 兼容原接口的别名(可选)
    bool isTriangle() const { return isValid(); }
    void printTri()   const { printShape(); }

    int getA() const { return m_a; }
    int getB() const { return m_b; }
    int getC() const { return m_c; }
};
