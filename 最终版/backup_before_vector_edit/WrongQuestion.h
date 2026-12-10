#
#pragma once

#include <vector>
#include <string>

// 错题记录结构体：只存数据副本，不存指针，彻底避免内存管理问题
struct QuestionRecord {
    std::string shapeName;      // 图形名称
    double userPerimeter;       // 用户输入的周长
    double correctPerimeter;    // 正确周长
    double userArea;            // 用户输入的面积
    double correctArea;         // 正确面积
    int score;                  // 得分
};

class WrongQuestion {
public:
    // 添加错题到错题集（传入数据副本，不存指针）
    static void add(const QuestionRecord& record);

    // 查看错题集（打印所有错题信息）
    static void show();

    // 清空错题集
    static void clear();

    // 获取错题数量
    static int getCount();

private:
    static std::vector<QuestionRecord> wrongList;
};