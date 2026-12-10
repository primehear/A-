#include "WrongQuestion.h"
#include <iostream>

// 静态成员初始化
std::vector<QuestionRecord> WrongQuestion::wrongList;

void WrongQuestion::add(const QuestionRecord& record) {
	wrongList.push_back(record);// 将错题记录添加到错题集
    std::cout << "[系统] 本题已加入错题集。" << std::endl;
}

void WrongQuestion::show() {
    if (wrongList.empty()) {
        std::cout << "\n当前没有错题记录，继续保持！" << std::endl;
        return;
    }
    std::cout << "\n========== 错题集 (共 " << wrongList.size() << " 题) ==========" << std::endl;
    for (size_t i = 0; i < wrongList.size(); i++) {
        const auto& q = wrongList[i];
        std::cout << "\n--- 错题 #" << (i + 1) << " ---" << std::endl;
        std::cout << "图形: " << q.shapeName << std::endl;
        std::cout << std::fixed;
        std::cout << "用户周长: " << q.userPerimeter << "  正确周长: " << q.correctPerimeter << std::endl;
        std::cout << "用户面积: " << q.userArea << "  正确面积: " << q.correctArea << std::endl;
        std::cout << "得分: " << q.score << " 分" << std::endl;
    }
    std::cout << "==================================================" << std::endl;
}

void WrongQuestion::clear() {
    wrongList.clear();
    std::cout << "错题集已清空。" << std::endl;
}

int WrongQuestion::getCount() {
    return static_cast<int>(wrongList.size());
}