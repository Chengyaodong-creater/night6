#ifndef QUESTION_BANK_H
#define QUESTION_BANK_H

#include "Question.h"

#include <vector>

/*
 * 题库类（整体类）—— 实验二的 QuestionBank 升级版
 *
 * 实验二：vector<TriangleQuestion>，只能装三角形题；
 * 项目　：改成 vector<shared_ptr<Question>>，装的是"基类指针"，
 *         里面可以是正方形、长方形、圆、三角形、等腰梯形、椭圆任意一种 ——
 *         vector + 基类指针 + 虚函数 = 多态容器。
 *
 * 组合关系：题库拥有题目容器 m_qs（has-a）
 * 依赖关系：add() 以基类指针为参数，练习时通过基类指针调用虚函数（use-a）
 *
 * 一个题库对象现在代表"某个用户某一天做的一次练习"：
 * 用户名 + 日期 + 若干道题。
 */
class QuestionBank
{
private:
    std::string m_owner;                          // 用户名
    std::string m_date;                           // 练习日期
    std::vector<std::shared_ptr<Question>> m_qs;  // 题目容器（基类指针 vector）

public:
    QuestionBank(const std::string& owner = "", const std::string& date = "");

    void add(std::shared_ptr<Question> q); // 加题（依赖：基类指针参数）
    void addRandom();                      // 随机生成一道题加进题库
    void addWrongFrom(const QuestionBank& src); // 把 src 里没全对的题复制成空白题加进来
    int  num() const;                      // 题目数量

    std::string owner() const;
    std::string date() const;
    const std::vector<std::shared_ptr<Question>>& all() const;

    int    rightCount() const; // 全对题数
    int    points() const;     // 得分（面积、周长各 1 分）
    int    maxPoints() const;  // 满分
    int    seconds() const;    // 总用时
    double accuracy() const;   // 正确率（百分制）

    void practice();      // 练习：逐题显示、录入答案、判分
    void review() const;  // 回看：p 上一题、n 下一题、q 返回
    void showScore() const; // 输出成绩
};

#endif
