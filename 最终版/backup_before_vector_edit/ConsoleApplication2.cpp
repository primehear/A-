
#include <iostream>
#include "GeometryItem.h"
#include "TriangleItem.h"
#include "SquareItem.h"
#include "RectangleItem.h"
#include "CircleItem.h"
#include "RhombusItem.h"
#include "ParallelogramItem.h"
#include "WrongQuestion.h"
using namespace std;

int main() {
    system("chcp 65001"); // 设置控制台为UTF-8编码，避免中文乱码
    cout << "===== 简单几何图形题库系统 =====" << endl;
    cout << "请选择图形：1-三角形  2-正方形  3-长方形  4-圆形  5-菱形  6-平行四边形" << endl;
    cout << " 7-查看错题集" << endl;
    cout << " 8-清空错题集" << endl;
	cout << "0-退出程序" << endl;
    cout << "请输入编号：";

    int choice;
    cin >> choice;
    if (cin.fail()) {// 检查输入是否为整数
        cout << "输入格式错误，请输入整数编号。" << endl;
        return 1;
    }

    // 先处理错题集查看/清空
    if (choice == 7) {
        WrongQuestion::show();
        return 0;
    }
    if (choice == 8) {
        WrongQuestion::clear();
        return 0;
    }

    // 关键：用基类指针持有对象，运行时多态决定调用哪个子类
    GeometryItem* item = nullptr;

    if (choice == 1) {
        int a, b, c;
        cout << "请输入三角形的三边长度：";
        cin >> a >> b >> c;
        if (cin.fail()) {
            cout << "输入格式错误，请输入整数。" << endl;
            return 1;
        }
        item = new TriangleItem(a, b, c);//创建三角形对象
    }
    else if (choice == 2) {
        double side;
        cout << "请输入正方形的边长：";
        cin >> side;
        if (cin.fail()) {
            cout << "输入格式错误，请输入数字。" << endl;
            return 1;
        }
        item = new SquareItem(side);//创建正方形对象
    }
    else if (choice == 3)
    {
        double length, width;
        cout << "请输入长方形的长和宽";
        cin >> length >> width;
        if (cin.fail()) {
            cout << "输入格式错误，请输入数字。" << endl;
            return 1;
        }
        item = new RectangleItem(length, width);//创建长方形对象
    }
    else if (choice == 4) {
        double radius;
        cout << "请输入圆形的半径";
        cin >> radius;
        if (cin.fail()) {
            cout << "输入格式错误，请输入数字。" << endl;
            return 1;
        }
        item = new CircleItem(radius);//创建圆形对象
    }
    else if (choice == 5) {
        double d1, d2, side;
        cout << "请输入菱形的两对角线长和边长";
        cin >> d1 >> d2 >> side;
        if (cin.fail()) {
            cout << "输入格式错误，请输入数字。" << endl;
            return 1;
        }
        item = new RhombusItem(d1, d2, side);//创建菱形对象
    }
    else if (choice == 6) {
        double base_, side, hight;
        cout << "请输入平行四边形的底边长，侧边长和高";
        cin >> base_ >> side >> hight;
        if (cin.fail()) {
            cout << "输入格式错误，请输入数字。" << endl;
            return 1;
        }
        item = new ParallelogramItem(base_, side, hight);//创建平行四边形对象
    }
    else {
        cout << "暂无该图形。" << endl;
        return 1;
    }

    item->printShape();          // 多态：调用对应子类的打印
    if (item->isValid()) {
        item->checkUserAnswer(); // 基类统一判分流程
    }
    delete item;//释放内存

    return 0;
}