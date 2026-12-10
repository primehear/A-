#pragma once
#include "GeometryItem.h"
class CircleItem :public GeometryItem
{
private:
	double radius;
	static constexpr double PI = 3.14;
public:
    CircleItem();
    CircleItem(double radius);

    void setRadius(double radius);
    double getRadius() const;

    // 重写基类接口
    bool isValid() const override;
    double calPerimeter() const override;
    double calArea() const override;
    void printShape() const override;
    std::string name()    const override { return "圆形"; }
    std::string serializeParams() const override { return numToStr(radius); }

};

