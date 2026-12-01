#include "Question.h"

#include <algorithm>
#include <cmath>

using namespace std;

// ============================================================
// 基类：判分、显示、存读
// ============================================================

// 录入用户答案并判分：面积对 1 分、周长对 1 分，允许 1% 误差（外加 0.1 绝对误差，
// 这样学生用 3.14 代替 π 也不会被判错）
void Question::setAnswer(double area, double perimeter, int sec)
{
    m_up = area;
    m_us = perimeter;
    m_sec = sec;
    m_done = true;
    m_aok = fabs(area - this->area()) <= this->area() * 0.01 + 0.1;
    m_pok = fabs(perimeter - this->perimeter()) <= this->perimeter() * 0.01 + 0.1;
}

void Question::show() const
{
    cout << "图形：" << name() << "\n"
         << "已知：" << known() << "\n"
         << "提示：" << formula() << "\n";
}

void Question::showAnswer() const
{
    cout << "正确答案：面积 = " << formatNumber(area())
         << "，周长 = " << formatNumber(perimeter()) << "\n";
    if (!m_done) return;

    cout << "你的答案：面积 = " << formatNumber(m_up)
         << "，周长 = " << formatNumber(m_us) << "\n"
         << "判定：" << (right() ? "面积、周长都正确"
             : (m_aok ? "面积对、周长错"
             : (m_pok ? "面积错、周长对" : "面积、周长都错"))) << "\n";
}

// 存盘格式：类型 a b c 用户面积 用户周长 是否作答 用时
string Question::save() const
{
    ostringstream out;
    out << m_type << ' ' << m_a << ' ' << m_b << ' ' << m_c << ' '
        << m_up << ' ' << m_us << ' ' << (m_done ? 1 : 0) << ' ' << m_sec;
    return out.str();
}

// 从一行文本恢复：先按类型造图形，再把用户答案读回去
shared_ptr<Question> Question::load(const string& line)
{
    istringstream in(line);
    int type = 0, done = 0, sec = 0;
    double a = 0, b = 0, c = 0, up = 0, us = 0;
    if (!(in >> type >> a >> b >> c >> up >> us >> done)) return nullptr;
    in >> sec; // 旧记录可能没有用时，读不到就是 0

    shared_ptr<Question> q = create(type, a, b, c);
    if (q && done) q->setAnswer(up, us, sec);
    return q;
}

// 工厂：检查尺寸是否合法，再创建对应的派生类对象
shared_ptr<Question> Question::create(int type, double a, double b, double c)
{
    if (type < SQUARE || type > ELLIPSE) return nullptr;
    if (a <= 0) return nullptr;

    switch (type)
    {
    case SQUARE:
        return make_shared<SquareQuestion>(a);

    case RECTANGLE:
        if (b <= 0) return nullptr;
        return make_shared<RectangleQuestion>(a, b);

    case CIRCLE:
        return make_shared<CircleQuestion>(a);

    case TRIANGLE:
        if (!TriangleQuestion::isTri(a, b, c)) return nullptr;
        return make_shared<TriangleQuestion>(a, b, c);

    case TRAPEZOID:
        if (b <= 0 || c <= 0 || a == b) return nullptr;
        if (a > b) swap(a, b); // 统一成"上底小、下底大"
        return make_shared<TrapezoidQuestion>(a, b, c);

    default: // ELLIPSE
        if (b <= 0 || a == b) return nullptr;
        if (a < b) swap(a, b); // 统一成"半长轴在前"
        return make_shared<EllipseQuestion>(a, b);
    }
}

// 随机生成一道题：类型随机，尺寸也随机
shared_ptr<Question> Question::random()
{
    switch (rand() % 6 + 1)
    {
    case SQUARE:
        return create(SQUARE, rand() % 12 + 2, 0, 0);

    case RECTANGLE:
        return create(RECTANGLE, rand() % 12 + 2, rand() % 12 + 2, 0);

    case CIRCLE:
        return create(CIRCLE, rand() % 9 + 1, 0, 0);

    case TRIANGLE:
        while (true) // 随机三条边，直到能组成三角形
        {
            int a = rand() % 9 + 3;
            int b = rand() % 9 + 3;
            int c = rand() % 9 + 3;
            if (TriangleQuestion::isTri(a, b, c)) return create(TRIANGLE, a, b, c);
        }

    case TRAPEZOID:
    {
        int top = rand() % 8 + 2;
        int bottom = top + rand() % 6 + 1; // 保证下底 > 上底
        return create(TRAPEZOID, top, bottom, rand() % 8 + 2);
    }

    default: // ELLIPSE
    {
        int b = rand() % 6 + 2;
        return create(ELLIPSE, b + rand() % 6 + 1, b, 0);
    }
    }
}

// ============================================================
// 圆
// ============================================================
double CircleQuestion::area() const
{
    return 3.141592653589793 * m_a * m_a;
}

double CircleQuestion::perimeter() const
{
    return 2 * 3.141592653589793 * m_a;
}

// ============================================================
// 三角形（实验一的功能保留：合法性验证 + 类型判断）
// ============================================================
bool TriangleQuestion::isTri(double a, double b, double c)
{
    return a > 0 && b > 0 && c > 0 &&
           a + b > c && a + c > b && b + c > a;
}

// 判断类型：等边 / 等腰直角 / 等腰 / 直角 / 一般
string TriangleQuestion::type() const
{
    const double eps = 1e-6;
    bool eq = fabs(m_a - m_b) < eps && fabs(m_b - m_c) < eps;
    bool iso = fabs(m_a - m_b) < eps || fabs(m_a - m_c) < eps || fabs(m_b - m_c) < eps;

    // 最长边的平方等于另两边平方和 -> 直角
    double mx = max(max(m_a, m_b), m_c);
    double sum = m_a * m_a + m_b * m_b + m_c * m_c;
    bool rt = fabs(2 * mx * mx - sum) < eps;

    if (eq)        return "等边";
    if (iso && rt) return "等腰直角";
    if (iso)       return "等腰";
    if (rt)        return "直角";
    return "一般";
}

double TriangleQuestion::area() const // 海伦公式
{
    double s = (m_a + m_b + m_c) / 2;
    return sqrt(s * (s - m_a) * (s - m_b) * (s - m_c));
}

// ============================================================
// 等腰梯形
// ============================================================
double TrapezoidQuestion::leg() const
{
    double half = (m_b - m_a) / 2;
    return sqrt(m_c * m_c + half * half);
}

string TrapezoidQuestion::known() const
{
    return "上底 = " + formatNumber(m_a) + "，下底 = " + formatNumber(m_b) +
           "，高 = " + formatNumber(m_c) + "，腰 = " + formatNumber(leg());
}

// ============================================================
// 椭圆
// ============================================================
double EllipseQuestion::area() const
{
    return 3.141592653589793 * m_a * m_b;
}

// 椭圆周长没有初等公式，用 Ramanujan 近似（题目提示里写了同一个公式）
double EllipseQuestion::perimeter() const
{
    return 3.141592653589793 *
           (3 * (m_a + m_b) - sqrt((3 * m_a + m_b) * (m_a + 3 * m_b)));
}
