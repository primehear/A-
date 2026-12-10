#pragma once
#include "GeometryItem.h"
class RhombusItem :public GeometryItem
{
private:
    double d1;    // 对角线1
    double d2;    // 对角线2
    double side;  // 边长
public:
    RhombusItem();
    RhombusItem(double d1, double d2, double side);

    void setDiagonals(double d1, double d2);
    void setSide(double side);
    double getD1() const;
    double getD2() const;
    double getSide() const;

    // 重写基类接口
    bool isValid() const override;
    double calPerimeter() const override;
    double calArea() const override;
    void printShape() const override;
    std::string name()    const override { return "菱形"; }
    std::string serializeParams() const override {
        return numToStr(d1) + " " + numToStr(d2) + " " + numToStr(side);
    }
};

