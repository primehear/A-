#pragma once
#ifndef QUESTION_BANK_H
#define QUESTION_BANK_H

#include <memory>
#include <vector>
#include "GeometryItem.h"

// 题库集：用 vector 统一保存所有题目（多态存储），
// 每道题用 unique_ptr 管理生命周期，题目对象随题库析构自动释放。足够安全，自动释放内存。且所有权唯一。
// 错题集(WrongQuestion)只保存指向题库中题目对象的指针，不负责释放。
class QuestionBank {
public:
    QuestionBank() = default;                           // 题库集初始为空：题目全部来自自己出题/随机出题

    void addQuestion(std::unique_ptr<GeometryItem> q);  // 追加一道题，接管其所有权

    int  getCount() const;                              // 题目数量
    bool isEmpty() const;                               // 题库是否为空
    GeometryItem* getQuestion(int index) const;         // 下标从 0 开始，越界返回 nullptr

    void showQuestions() const;                         // 打印题库目录
    bool practice(int index);                           // 按下标取题作答（0 开始）

    // 随机出题：连续出 count 道题（图形、数据都随机），
    // 每道题生成后加入题库集并立即让用户作答。
    void askRandomQuestions(int count);

    // 根据图形名 + 数据创建题目对象（从文件恢复错题时使用）；失败返回 nullptr
    std::unique_ptr<GeometryItem> createFromData(const std::string& shapeName,
                                                 const std::vector<double>& params) const;

private:
    // 随机生成一道题（图形和数据都随机，生成的数据一定合法）
    static std::unique_ptr<GeometryItem> createRandomQuestion();

	std::vector<std::unique_ptr<GeometryItem>> m_questions;
};

#endif // QUESTION_BANK_H
