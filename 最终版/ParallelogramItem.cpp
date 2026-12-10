#include "ParallelogramItem.h"
#include <iostream>
#include <cmath>
ParallelogramItem::ParallelogramItem() : base_(0), side(0), height(0) {}

ParallelogramItem::ParallelogramItem(double base_, double side, double height)
    : base_(base_), side(side), height(height) {
}

void ParallelogramItem::setBase(double b) {
    base_ = b;
}

void ParallelogramItem::setSide(double s) {
    side = s;
}

void ParallelogramItem::setHeight(double h) {
    height = h;
}

double ParallelogramItem::getBase() const {
    return base_;
}

double ParallelogramItem::getSide() const {
    return side;
}

double ParallelogramItem::getHeight() const {
    return height;
}

bool ParallelogramItem::isValid() const {
    return base_ > 0 && side > 0 && height > 0 && side > height;
}

double ParallelogramItem::calPerimeter() const {
    return 2.0 * (base_ + side);
}

double ParallelogramItem::calArea() const {
    return base_ * height;
}

void ParallelogramItem::printShape() const {
    std::cout << "========== 平行四边形 ==========" << std::endl;
    std::cout << "已知底: base = " << base_ << ", 斜边: side = " << side << ", 高: height = " << height << std::endl;
}