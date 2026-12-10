#pragma once
#include "GeometryItem.h"
class ParallelogramItem :public GeometryItem
{
private:
    double base_;   // 底边
    double side;    // 斜边
    double height;  // 高
public:
    ParallelogramItem();
    ParallelogramItem(double base_, double side, double height);

    void setBase(double base_);
    void setSide(double side);
    void setHeight(double height);
    double getBase() const;
    double getSide() const;
    double getHeight() const;

    // 重写基类接口
    bool isValid() const override;
    double calPerimeter() const override;
    double calArea() const override;
    void printShape() const override;
    std::string name()    const override { return "平行四边形"; }
    std::string serializeParams() const override {
        return numToStr(base_) + " " + numToStr(side) + " " + numToStr(height);
    }
};

