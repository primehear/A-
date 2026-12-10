#pragma once
#include "GeometryItem.h"
class RectangleItem : public GeometryItem{
private:
	double length;
	double width;
public:
    RectangleItem();
    RectangleItem(double length, double width);
    void setLength(double length);
    void setWidth(double width);
    double getLength() const;
    double getWidth() const;


    bool   isValid()      const override;
    double calPerimeter() const override;
    double calArea()      const override;
    void   printShape()   const override;
    std::string name()    const override { return "长方形"; }
    std::string serializeParams() const override {
        return numToStr(length) + " " + numToStr(width);
    }


};

