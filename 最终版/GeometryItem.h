#pragma once
#ifndef GEOMETRY_ITEM_H
#define GEOMETRY_ITEM_H

#include <string>

// 几何图形抽象基类：承载所有图形共有的数据成员与判分流程，
// 把差异部分(是否合法/周长/面积/打印/名称)以纯虚函数下放到子类。
class GeometryItem {
protected:
    double m_userArea;
    double m_userPerimeter;
    double m_correctArea;
    double m_correctPerimeter;
    int    m_score;
    static const double TOL;   // 判分容差

    // 把 double 转成简洁字符串（不带多余的 0），供 serializeParams 使用
    static std::string numToStr(double value);

public:
    GeometryItem();
    virtual ~GeometryItem();

    // 子类必须实现的差异化行为(纯虚接口)
    virtual bool        isValid()      const = 0;
    virtual double      calPerimeter() const = 0;
    virtual double      calArea()      const = 0;
    virtual void        printShape()   const = 0;
    virtual std::string name()         const = 0;

    // 本图形自身的数据，用于把错题保存到文件（如三角形返回 "3 4 5"）
    virtual std::string serializeParams() const = 0;

    // 公共判分流程(模板方法)，所有图形共用
    void checkUserAnswer();

    // 从文件恢复用户答案：只写入数据并重新算分，不输入、不打印
    void restoreUserAnswer(double userPerimeter, double userArea);

    // 公共访问器
    double getCorrectArea()      const { return m_correctArea; }
    double getCorrectPerimeter() const { return m_correctPerimeter; }
    double getUserArea()         const { return m_userArea; }
    double getUserPerimeter()    const { return m_userPerimeter; }
    int    getScore()            const { return m_score; }
};

#endif // GEOMETRY_ITEM_H
