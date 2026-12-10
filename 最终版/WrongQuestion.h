#pragma once
#ifndef WRONG_QUESTION_H
#define WRONG_QUESTION_H

#include <string>
#include <vector>

// 前向声明：错题集只保存题目对象的指针，不需要完整定义
class GeometryItem;
class QuestionBank;

// 错题集
// 说明：
//   1. 不定义任何 struct，只用 vector 保存“答错的题目”的指针；
//   2. 指针指向的对象由题库集(QuestionBank)统一持有，错题集不负责释放；
//   3. 同一道题只记录一次；之后答对了会被自动移出错题集；
//   4. 每次增删都会自动写入文件，程序启动时自动导入，实现数据恢复。
class WrongQuestion {
public:
    // 记录一道错题（只登记指针，不接管所有权；重复登记会被忽略）
    static void add(GeometryItem* item);

    // 题目被答对后，把它从错题集中移除
    static void remove(GeometryItem* item);

    // 查看错题集（打印题目、用户答案、正确答案和得分）
    static void show();

    // 清空错题集
    static void clear();

    // 获取错题数量
    static int getCount();

    // 保存到文件，每行一道题：
    //   图形名 图形参数... 用户周长 用户面积
    // 成功返回 true
    static bool saveToFile(const std::string& filename = "wrong_questions.txt");

    // 从文件导入：先清空当前错题，再按文件内容重建题目对象（对象交给 bank 持有）
    // 返回导入的题目数量；文件打不开返回 -1
    static int loadFromFile(QuestionBank& bank,
                            const std::string& filename = "wrong_questions.txt");

private:
    static std::vector<GeometryItem*> wrongList;
};

#endif // WRONG_QUESTION_H
