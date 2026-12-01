#ifndef QUESTION_H
#define QUESTION_H

#include "Common.h"

#include <memory>
#include <string>

/*
 * 题目基类（抽象类）—— 由实验一的 TriangleQuestion 推广而来
 *
 * 实验一：TriangleQuestion 一个类，只会算三角形；
 * 项目：把"一道几何题"抽象成基类 Question，六种图形各写一个派生类
 *       （正方形、长方形、圆、三角形、等腰梯形、椭圆），
 *       题库里用基类指针 vector 组织多道题 —— 这就是继承 + 多态。
 *
 * 数据成员放在基类：类型编号 1~6、三个尺寸 a/b/c、用户答案、用时；
 * 派生类只负责：图形名、已知条件、公式提示、面积、周长（虚函数）。
 *
 * 尺寸约定：
 *   正方形 a=边长；长方形 a=长 b=宽；圆 a=半径；
 *   三角形 a/b/c=三边；等腰梯形 a=上底 b=下底 c=高；
 *   椭圆 a=半长轴 b=半短轴。
 */
class Question
{
public:
    virtual ~Question() {}

    // 派生类必须实现的五个纯虚函数
    virtual std::string name() const = 0;     // 图形名字
    virtual std::string known() const = 0;    // 已知条件
    virtual std::string formula() const = 0;  // 公式提示
    virtual double area() const = 0;          // 正确答案：面积
    virtual double perimeter() const = 0;     // 正确答案：周长

    // 类型编号（1~6，存文件时用）
    int typeId() const { return m_type; }

    // 用户作答与判分
    void setAnswer(double area, double perimeter, int sec);
    bool right() const { return m_done && m_aok && m_pok; }
    int  points() const { return (m_aok ? 1 : 0) + (m_pok ? 1 : 0); }
    int  seconds() const { return m_sec; }

    // 复制一道"同类型、同尺寸、答案清空"的新题（重做错题用，不会改到原题）
    std::shared_ptr<Question> fresh() const
    {
        return create(m_type, m_a, m_b, m_c);
    }

    // 输出
    void show() const;        // 题目：图形、已知条件、公式提示
    void showAnswer() const;  // 答案：正确答案、你的答案、判定

    // 存成一行文本 / 从一行文本恢复
    std::string save() const;
    static std::shared_ptr<Question> load(const std::string& line);

    // 工厂：按类型编号和尺寸创建图形；尺寸不合法返回空指针
    static std::shared_ptr<Question> create(int type, double a, double b, double c);
    // 随机生成一道题
    static std::shared_ptr<Question> random();

protected:
    Question(int type, double a, double b, double c)
        : m_type(type), m_a(a), m_b(b), m_c(c) {}

    int    m_type;   // 1~6
    double m_a, m_b, m_c;

private:
    double m_up = 0;     // 用户答案：面积
    double m_us = 0;     // 用户答案：周长
    int    m_sec = 0;    // 本题用时（秒）
    bool   m_done = false;
    bool   m_aok = false;
    bool   m_pok = false;
};

// 六种图形的类型编号
const int SQUARE = 1;
const int RECTANGLE = 2;
const int CIRCLE = 3;
const int TRIANGLE = 4;
const int TRAPEZOID = 5;
const int ELLIPSE = 6;

// ============================================================
// 1. 正方形
// ============================================================
class SquareQuestion : public Question
{
public:
    explicit SquareQuestion(double a) : Question(SQUARE, a, 0, 0) {}

    std::string name() const override { return "正方形"; }
    std::string known() const override { return "边长 a = " + formatNumber(m_a); }
    std::string formula() const override { return "面积 = a×a，周长 = 4×a"; }
    double area() const override { return m_a * m_a; }
    double perimeter() const override { return 4 * m_a; }
};

// ============================================================
// 2. 长方形
// ============================================================
class RectangleQuestion : public Question
{
public:
    RectangleQuestion(double a, double b) : Question(RECTANGLE, a, b, 0) {}

    std::string name() const override { return "长方形"; }
    std::string known() const override
    {
        return "长 = " + formatNumber(m_a) + "，宽 = " + formatNumber(m_b);
    }
    std::string formula() const override { return "面积 = 长×宽，周长 = 2×(长+宽)"; }
    double area() const override { return m_a * m_b; }
    double perimeter() const override { return 2 * (m_a + m_b); }
};

// ============================================================
// 3. 圆
// ============================================================
class CircleQuestion : public Question
{
public:
    explicit CircleQuestion(double r) : Question(CIRCLE, r, 0, 0) {}

    std::string name() const override { return "圆"; }
    std::string known() const override { return "半径 r = " + formatNumber(m_a); }
    std::string formula() const override { return "面积 = πr²，周长 = 2πr"; }
    double area() const override;
    double perimeter() const override;
};

// ============================================================
// 4. 三角形 —— 保留实验一的合法性验证和类型判断
// ============================================================
class TriangleQuestion : public Question
{
public:
    TriangleQuestion(double a, double b, double c) : Question(TRIANGLE, a, b, c) {}

    static bool isTri(double a, double b, double c); // 合法性验证（实验一保留）
    std::string type() const;                        // 等边/等腰/等腰直角/直角/一般

    std::string name() const override { return "三角形（" + type() + "）"; }
    std::string known() const override
    {
        return "三边 a = " + formatNumber(m_a) + "，b = " + formatNumber(m_b) +
               "，c = " + formatNumber(m_c);
    }
    std::string formula() const override { return "面积 = 海伦公式，周长 = a+b+c"; }
    double area() const override;      // 海伦公式
    double perimeter() const override { return m_a + m_b + m_c; }
};

// ============================================================
// 5. 等腰梯形
// ============================================================
class TrapezoidQuestion : public Question
{
public:
    TrapezoidQuestion(double top, double bottom, double height)
        : Question(TRAPEZOID, top, bottom, height) {}

    double leg() const; // 腰

    std::string name() const override { return "等腰梯形"; }
    std::string known() const override;
    std::string formula() const override
    {
        return "面积 = (上底+下底)×高÷2，周长 = 上底+下底+2×腰";
    }
    double area() const override { return (m_a + m_b) * m_c / 2; }
    double perimeter() const override { return m_a + m_b + 2 * leg(); }
};

// ============================================================
// 6. 椭圆
// ============================================================
class EllipseQuestion : public Question
{
public:
    EllipseQuestion(double a, double b) : Question(ELLIPSE, a, b, 0) {}

    std::string name() const override { return "椭圆"; }
    std::string known() const override
    {
        return "半长轴 a = " + formatNumber(m_a) + "，半短轴 b = " + formatNumber(m_b);
    }
    std::string formula() const override
    {
        return "面积 = πab，周长 ≈ π[3(a+b) − √((3a+b)(a+3b))]（Ramanujan 近似）";
    }
    double area() const override;
    double perimeter() const override;
};

#endif
