#include "QuestionBank.h"
#include <iostream>
#include <iomanip>
#include <random>
#include <cmath>
#include <cstdlib>
#include "TriangleItem.h"
#include "SquareItem.h"
#include "RectangleItem.h"
#include "CircleItem.h"
#include "RhombusItem.h"
#include "ParallelogramItem.h"

namespace {
    //mt19937梅森旋转伪随机数引擎
    // 整个程序共用一个随机数引擎，用 random_device 播种，每次运行结果都不同
    std::mt19937& engine() {
        static std::mt19937 gen(std::random_device{}());
        return gen;
    }

    // 返回 [low, high] 区间内的随机整数
    int randInt(int low, int high) {
        std::uniform_int_distribution<int> dist(low, high);//创建一个离散均匀分布对象 dist
        return dist(engine());
    }

} // namespace

//把一个几何题目对象的所有权交给题库。
void QuestionBank::addQuestion(std::unique_ptr<GeometryItem> q) {
    if (q == nullptr) {
        return;
    }
    m_questions.push_back(std::move(q));
}

int QuestionBank::getCount() const {
    return static_cast<int>(m_questions.size());
}

bool QuestionBank::isEmpty() const {
    return m_questions.empty();
}

GeometryItem* QuestionBank::getQuestion(int index) const {
    if (index < 0 || index >= getCount()) {
        return nullptr;
    }
    return m_questions[static_cast<size_t>(index)].get();
}

void QuestionBank::showQuestions() const {
    if (m_questions.empty()) {
        std::cout << "\n题库集为空：可以用 1~6 自己出题，或用 7 随机出题。" << std::endl;
        return;
    }

    std::cout << "\n========== 题库集 (共 " << m_questions.size() << " 题) ==========" << std::endl;
    for (size_t i = 0; i < m_questions.size(); i++) {
        const GeometryItem* q = m_questions[i].get();
        std::cout << "  " << std::setw(2) << std::right << (i + 1)
                  << ". " << q->name() << std::endl;
    }
    std::cout << "==================================================" << std::endl;
    std::cout << "以上为题库集里已收集的题目。" << std::endl;
}

bool QuestionBank::practice(int index) {
    GeometryItem* q = getQuestion(index);
    if (q == nullptr) {
        std::cout << "题号超出范围，请重新选择。" << std::endl;
        return false;
    }

    std::cout << "\n---------- 第 " << (index + 1) << " 题："
              << q->name() << " ----------" << std::endl;
    q->printShape();          // 多态：打印本题已知条件

    if (!q->isValid()) {
        std::cout << "本题数据不合法，已跳过。" << std::endl;
        return false;
    }

    q->checkUserAnswer();     // 基类统一的判分流程
    return true;
}

// 随机生成一道题：先随机选图形，再随机生成该图形的数据。
// 每种图形的数据都是按几何条件构造出来的，保证 isValid() 一定为 true。
std::unique_ptr<GeometryItem> QuestionBank::createRandomQuestion() {
    switch (randInt(1, 6)) {
    case 1: {
        // 三角形：先随机两条边，第三条边取在 (|a-b|, a+b) 之间
        int a = randInt(3, 15);
        int b = randInt(3, 15);
        int low = std::abs(a - b) + 1;
        int high = a + b - 1;
        int c = randInt(low, high);
        return std::make_unique<TriangleItem>(a, b, c);
    }
    case 2:
        // 正方形：边长 2 ~ 20
        return std::make_unique<SquareItem>(static_cast<double>(randInt(2, 20)));
    case 3: {
        // 长方形：长 3 ~ 20，宽 2 ~ 长-1（保证不是正方形）
        int length = randInt(3, 20);
        int width = randInt(2, length - 1);
        return std::make_unique<RectangleItem>(static_cast<double>(length),
                                               static_cast<double>(width));
    }
    case 4:
        // 圆形：半径 1 ~ 15
        return std::make_unique<CircleItem>(static_cast<double>(randInt(1, 15)));
    case 5: {
        // 菱形：两条对角线随机，边长用勾股定理算出来，保证数据自洽
        double d1 = static_cast<double>(randInt(2, 24));
        double d2 = static_cast<double>(randInt(2, 24));
        double side = std::sqrt((d1 / 2.0) * (d1 / 2.0) + (d2 / 2.0) * (d2 / 2.0));
        return std::make_unique<RhombusItem>(d1, d2, side);
    }
    default: {
        // 平行四边形：底 2 ~ 20，高 1 ~ 15，斜边 = 高 + 1 ~ 8，保证 side > height
        double base = static_cast<double>(randInt(2, 20));
        double height = static_cast<double>(randInt(1, 15));
        double side = height + static_cast<double>(randInt(1, 8));
        return std::make_unique<ParallelogramItem>(base, side, height);
    }
    }
}

// 根据图形名 + 数据创建题目对象，用于从文件恢复错题集
std::unique_ptr<GeometryItem> QuestionBank::createFromData(const std::string& shapeName,
                                                           const std::vector<double>& p) const {
    if (shapeName == "三角形" && p.size() == 3) {
        return std::make_unique<TriangleItem>(static_cast<int>(p[0]),
                                              static_cast<int>(p[1]),
                                              static_cast<int>(p[2]));
    }
    if (shapeName == "正方形" && p.size() == 1) {
        return std::make_unique<SquareItem>(p[0]);
    }
    if (shapeName == "长方形" && p.size() == 2) {
        return std::make_unique<RectangleItem>(p[0], p[1]);
    }
    if (shapeName == "圆形" && p.size() == 1) {
        return std::make_unique<CircleItem>(p[0]);
    }
    if (shapeName == "菱形" && p.size() == 3) {
        return std::make_unique<RhombusItem>(p[0], p[1], p[2]);
    }
    if (shapeName == "平行四边形" && p.size() == 3) {
        return std::make_unique<ParallelogramItem>(p[0], p[1], p[2]);
    }
    return nullptr;   // 图形名不认识，或数据个数不对
}

// 连续随机出题：每轮随机生成一道题并立即作答，共 count 道
void QuestionBank::askRandomQuestions(int count) {
    if (count <= 0) {
        return;
    }

    for (int i = 1; i <= count; i++) {
        std::unique_ptr<GeometryItem> q = createRandomQuestion();
        if (q == nullptr) {
            std::cout << "随机出题失败，跳过本题。" << std::endl;
            continue;
        }
        std::cout << "\n[随机出题 " << i << "/" << count << "] 本题是「"
                  << q->name() << "」" << std::endl;

        addQuestion(std::move(q));       // 随机题同样收进题库集，由题库集统一持有
        practice(getCount() - 1);
    }

    std::cout << "\n本次随机出题结束，共出 " << count << " 道题。" << std::endl;
}
