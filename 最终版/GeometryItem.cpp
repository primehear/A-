#include "GeometryItem.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <sstream>
#include "WrongQuestion.h"

// 基类静态成员定义
const double GeometryItem::TOL = 1e-3;

std::string GeometryItem::numToStr(double value) {
    std::ostringstream os;
    os << value;
    return os.str();
}

GeometryItem::GeometryItem()
    : m_userArea(0), m_userPerimeter(0),
    m_correctArea(0), m_correctPerimeter(0), m_score(0) {
}

GeometryItem::~GeometryItem() {
}

// 模板方法：判分流程对所有图形完全一致，
// 通过多态调用 isValid()/calPerimeter()/calArea()/name() 取子类差异。
void GeometryItem::checkUserAnswer()
{
    if (!isValid()) {
        std::cout << "输入的数据不能构成" << name() << std::endl;
        return;
    }

    m_correctPerimeter = calPerimeter();
    m_correctArea = calArea();

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "请计算并输入" << name() << "的周长：";
    std::cin >> m_userPerimeter;

    std::cout << "请计算并输入" << name() << "的面积：";
    std::cin >> m_userArea;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "输入格式错误，请输入数字。" << std::endl;
        return;
    }

    // 先计算最终得分，再决定错题集的增删
    bool periCorrect = std::fabs(m_userPerimeter - m_correctPerimeter) <= TOL;
    bool areaCorrect = std::fabs(m_userArea - m_correctArea) <= TOL;
    m_score = (periCorrect ? 50 : 0) + (areaCorrect ? 50 : 0);

    if (periCorrect) {
        std::cout << "周长计算正确" << std::endl;
    }
    else {
        std::cout << "周长计算错误，正确答案为：" << m_correctPerimeter << std::endl;
    }

    if (areaCorrect) {
        std::cout << "面积计算正确" << std::endl;
    }
    else {
        std::cout << "面积计算错误，正确答案为：" << m_correctArea << std::endl;
    }

    // 错题集只登记本题目对象的指针（对象由题库集统一持有）：
    // 只要有一步答错就加入错题集；之前答错、这次全对则从错题集移出。
    if (!periCorrect || !areaCorrect) {
        WrongQuestion::add(this);
    }
    else {
        WrongQuestion::remove(this);
    }

    std::cout << "本题得分：" << m_score << " 分" << std::endl;
    std::cout << std::defaultfloat;   // 恢复默认浮点格式，避免影响下一题的输出
}

// 从文件恢复错题时使用：直接把用户答案写回对象，并按同样的规则重新算分
void GeometryItem::restoreUserAnswer(double userPerimeter, double userArea) {
    m_userPerimeter = userPerimeter;
    m_userArea = userArea;
    m_correctPerimeter = calPerimeter();
    m_correctArea = calArea();

    bool periCorrect = std::fabs(m_userPerimeter - m_correctPerimeter) <= TOL;
    bool areaCorrect = std::fabs(m_userArea - m_correctArea) <= TOL;
    m_score = (periCorrect ? 50 : 0) + (areaCorrect ? 50 : 0);
}