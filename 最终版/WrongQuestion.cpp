#include "WrongQuestion.h"
#include "GeometryItem.h"
#include "QuestionBank.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>

// 静态成员初始化：只有一个 vector，不再需要自定义结构体
std::vector<GeometryItem*> WrongQuestion::wrongList;

namespace {

    // 错题集每次变化后自动写盘，写失败给一次提示
    void saveAfterChange() {
        if (!WrongQuestion::saveToFile()) {
            std::cout << "[警告] 错题集保存失败，请检查程序所在目录是否可写。"
                      << std::endl;
        }
    }

} // namespace

void WrongQuestion::add(GeometryItem* item) {
    if (item == nullptr) {
        return;
    }
    // 同一道题已经记录过就不再重复加入
    if (std::find(wrongList.begin(), wrongList.end(), item) != wrongList.end()) {
        return;
    }
    wrongList.push_back(item);   // vector 追加；题目对象本身由题库集持有
    std::cout << "[系统] 本题已加入错题集。" << std::endl;
    saveAfterChange();
}

void WrongQuestion::remove(GeometryItem* item) {
    auto it = std::find(wrongList.begin(), wrongList.end(), item);
    if (it != wrongList.end()) {
        wrongList.erase(it);
        saveAfterChange();
    }
}

void WrongQuestion::show() {
    if (wrongList.empty()) {
        std::cout << "\n当前没有错题记录，继续保持！" << std::endl;
        return;
    }

    std::cout << "\n========== 错题集 (共 " << wrongList.size() << " 题) ==========" << std::endl;
    for (size_t i = 0; i < wrongList.size(); i++) {
        GeometryItem* q = wrongList[i];
        std::cout << "\n--- 错题 #" << (i + 1) << "  [" << q->name() << "] ---" << std::endl;
        std::cout << std::defaultfloat;  // 题干按默认格式打印，避免受上一题影响
        q->printShape();                 // 多态：打印该题的已知条件
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "你的答案：周长 " << q->getUserPerimeter()
                  << "，面积 " << q->getUserArea() << std::endl;
        std::cout << "正确答案：周长 " << q->getCorrectPerimeter()
                  << "，面积 " << q->getCorrectArea() << std::endl;
        std::cout << "本题得分：" << q->getScore() << " 分" << std::endl;
    }
    std::cout << "==================================================" << std::endl;
    std::cout << std::defaultfloat;   // 恢复默认浮点格式
}

void WrongQuestion::clear() {
    wrongList.clear();
    std::cout << "错题集已清空。" << std::endl;
    saveAfterChange();
}

int WrongQuestion::getCount() {
    return static_cast<int>(wrongList.size());
}

bool WrongQuestion::saveToFile(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        return false;
    }

    // 用默认格式 + 10 位有效数字写答案，避免保存时四舍五入导致重算分数变化
    out << std::setprecision(10);
    for (GeometryItem* q : wrongList) {
        if (q == nullptr) {
            continue;
        }
        // 图形名 + 图形参数 + 用户答案；得分可以由答案重新算出来，不必保存
        out << q->name() << ' '
            << q->serializeParams() << ' '
            << q->getUserPerimeter() << ' '
            << q->getUserArea() << '\n';
    }
    return true;
}

int WrongQuestion::loadFromFile(QuestionBank& bank, const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        return -1;              // 文件不存在或打不开
    }

    wrongList.clear();          // 导入前先清空，避免重复
    int loaded = 0;
    std::string line;

    while (std::getline(in, line)) {
        // 兼容用记事本保存过的文件：去掉行首的 UTF-8 BOM
        if (line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string shapeName;
        if (!(iss >> shapeName)) {
            continue;           // 空行 / 只有空白
        }

        // 这一行剩下的都是数字：前面是图形参数，最后两个是用户周长、面积
        std::vector<double> nums;
        double value = 0.0;
        while (iss >> value) {
            nums.push_back(value);
        }
        if (nums.size() < 3) {
            continue;           // 至少要有 1 个参数 + 2 个答案
        }

        double userArea = nums.back();
        nums.pop_back();
        double userPerimeter = nums.back();
        nums.pop_back();

        std::unique_ptr<GeometryItem> q = bank.createFromData(shapeName, nums);
        if (q == nullptr || !q->isValid()) {
            continue;           // 图形名不认识或数据不合法，跳过这一行
        }

        q->restoreUserAnswer(userPerimeter, userArea);
        GeometryItem* raw = q.get();
        bank.addQuestion(std::move(q));    // 对象交给题库集持有
        wrongList.push_back(raw);
        loaded++;
    }

    return loaded;
}
