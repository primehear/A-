#pragma once
#include "GeometryItem.h"

// 正方形子类：再加一个子类，用来体现子类样式的可扩展性。
class SquareItem : public GeometryItem {
private:
    double m_side;   // 边长

public:
    SquareItem();
    SquareItem(double side);

    void setSide(double side);

    bool   isValid()      const override;
    double calPerimeter() const override;
    double calArea()      const override;
    void   printShape()   const override;
    std::string name()    const override { return "正方形"; }
    std::string serializeParams() const override { return numToStr(m_side); }

    double getSide() const { return m_side; }
};
