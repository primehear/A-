#include <iostream>
#include <memory>
#include <limits>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "GeometryItem.h"
#include "TriangleItem.h"
#include "SquareItem.h"
#include "RectangleItem.h"
#include "CircleItem.h"
#include "RhombusItem.h"
#include "ParallelogramItem.h"
#include "QuestionBank.h"
#include "WrongQuestion.h"

namespace {//匿名命名空间，等价于static；
           //用于避免和别的文件里的同名函数冲突
           //表明这些函数是“本文件私有工具”，不是对外接口。

    // ---- 输入辅助：读失败时清空缓冲区，避免死循环 ----
    void clearInput() {
        std::cin.clear();//清除错误状态标志
        //丢弃缓冲区里直到换行符之前的所有字符，防止同一批坏输入被反复读取导致死循环；
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        //打印提示
        std::cout << "输入格式错误，请重新输入。" << std::endl;
    }
    //一组重载的读取函数
    bool readValues(int& a) {
        if (std::cin >> a) return true;
        if (std::cin.eof()) return false;       
        clearInput();
        return false;
    }

    bool readValues(int& a, int& b, int& c) {
        if (std::cin >> a >> b >> c) return true;
        if (std::cin.eof()) return false;
        clearInput();
        return false;
    }

    bool readValues(double& a) {
        if (std::cin >> a) return true;
        if (std::cin.eof()) return false;
        clearInput();
        return false;
    }

    bool readValues(double& a, double& b) {
        if (std::cin >> a >> b) return true;
        if (std::cin.eof()) return false;
        clearInput();
        return false;
    }

    bool readValues(double& a, double& b, double& c) {
        if (std::cin >> a >> b >> c) return true;
        if (std::cin.eof()) return false;
        clearInput();
        return false;
    }

    void showMenu() {
        std::cout << "\n===== 简单几何图形题库系统 =====\n"
                  << " 1-三角形       2-正方形       3-长方形\n"
                  << " 4-圆形         5-菱形         6-平行四边形\n"
                  << " 7-随机出题（随机图形 + 随机数据）\n"
                  << " 8-查看错题集   9-清空错题集\n"
                  << "10-从文件导入错题集\n"
                  << " 0-退出程序（错题自动保存）\n";
    }

    //工厂函数
    // 根据编号读入数据并创建题目对象；返回 nullptr 表示输入有误
    std::unique_ptr<GeometryItem> createByChoice(int choice) {
        switch (choice) {
        case 1: {
            int a = 0, b = 0, c = 0;
            std::cout << "请输入三角形的三边长度（整数）：";
            if (!readValues(a, b, c)) return nullptr;
            return std::make_unique<TriangleItem>(a, b, c);
        }
        case 2: {
            double side = 0.0;
            std::cout << "请输入正方形的边长：";
            if (!readValues(side)) return nullptr;
            return std::make_unique<SquareItem>(side);
        }
        case 3: {
            double length = 0.0, width = 0.0;
            std::cout << "请输入长方形的长和宽：";
            if (!readValues(length, width)) return nullptr;
            return std::make_unique<RectangleItem>(length, width);
        }
        case 4: {
            double radius = 0.0;
            std::cout << "请输入圆形的半径：";
            if (!readValues(radius)) return nullptr;
            return std::make_unique<CircleItem>(radius);
        }
        case 5: {
            double d1 = 0.0, d2 = 0.0, side = 0.0;
            std::cout << "请输入菱形的两条对角线长和边长：";
            if (!readValues(d1, d2, side)) return nullptr;
            return std::make_unique<RhombusItem>(d1, d2, side);
        }
        case 6: {
            double base = 0.0, side = 0.0, height = 0.0;
            std::cout << "请输入平行四边形的底、斜边和高：";
            if (!readValues(base, side, height)) return nullptr;
            return std::make_unique<ParallelogramItem>(base, side, height);
        }
        default:
            return nullptr;
        }
    }

} // namespace

int main() {
#ifdef _WIN32
    // 控制台统一用 UTF-8 编码，避免中文乱码；
    // 用 Win32 接口代替 system("chcp 65001")，不会额外启动子进程。
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    QuestionBank bank;            // 题库集：初始为空，答题过程中自动收集题目
    std::cout << "\n欢迎使用简单几何图形题库系统！" << std::endl;

    // 启动时从文件恢复错题集（文件由 WrongQuestion 在每次变化后自动保存）
    int restored = WrongQuestion::loadFromFile(bank);
    if (restored < 0) {
        std::cout << "未找到错题文件 wrong_questions.txt，本次从空错题集开始。"
                  << std::endl;
    }
    else {
        std::cout << "已从 wrong_questions.txt 恢复 " << restored << " 道错题。"
                  << std::endl;
    }

    while (true) {
        showMenu();
        std::cout << "请输入编号：";

        int choice = -1;
        if (!readValues(choice)) {
            if (std::cin.eof()) {      // 输入结束（如重定向输入读完）
                std::cout << "\n输入结束，程序退出。" << std::endl;
                break;
            }
            continue;                  // 输入不是整数，重新显示菜单
        }

        if (choice == 0) {
            std::cout << "感谢使用，再见！" << std::endl;
            break;
        }

        if (choice >= 1 && choice <= 6) {
            // 自己出题：创建后加入题库集，由题库集统一持有，再立即作答
            std::unique_ptr<GeometryItem> question = createByChoice(choice);
            if (question == nullptr) {
                continue;
            }
            bank.addQuestion(std::move(question));
            std::cout << "[系统] 题目已加入题库集，现在开始作答。" << std::endl;
            bank.practice(bank.getCount() - 1);   // 刚加入的题在最后
        }
        else if (choice == 7) {
            // 随机出题：先问要出几道，再逐题随机生成并作答
            int count = 0;
            std::cout << "请问要随机出几道题？（1~50，输入 0 取消）：";
            if (!readValues(count)) {
                continue;
            }
            if (count == 0) {
                std::cout << "已取消随机出题。" << std::endl;
                continue;
            }
            if (count < 0 || count > 50) {
                std::cout << "题量需要在 1~50 之间，请重新选择。" << std::endl;
                continue;
            }
            bank.askRandomQuestions(count);
        }
        else if (choice == 8) {
            WrongQuestion::show();
        }
        else if (choice == 9) {
            WrongQuestion::clear();
        }
        else if (choice == 10) {
            // 从文件重新导入：会先清空当前错题集，再按文件内容重建
            int imported = WrongQuestion::loadFromFile(bank);
            if (imported < 0) {
                std::cout << "导入失败：找不到 wrong_questions.txt。" << std::endl;
            }
            else {
                std::cout << "已从文件导入 " << imported
                          << " 道错题（原有错题已清空）。" << std::endl;
            }
        }
        else {
            std::cout << "暂无该选项，请重新选择。" << std::endl;
        }
    }

    return 0;
}
