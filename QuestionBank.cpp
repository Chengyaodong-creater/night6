#include "QuestionBank.h"

#include <ctime>
#include <iostream>

using namespace std;

QuestionBank::QuestionBank(const string& owner, const string& date)
    : m_owner(owner), m_date(date)
{
}

// 加题：参数是基类指针（依赖关系 use-a）
void QuestionBank::add(shared_ptr<Question> q)
{
    if (!q) return;          // 空指针不加
    m_qs.push_back(q);       // 组合：题目对象交给题库的 vector 管理
}

// 随机生成一道题（题目数量由用户自己输入，每道题都是随机的类型和尺寸）
void QuestionBank::addRandom()
{
    add(Question::random());
}

// 重做错题：把 src（一条历史记录）里没全对的题，各复制一道"空白题"加进本场。
// 用 fresh() 复制，所以重做时不会改掉历史记录里"你当时的答案"。
void QuestionBank::addWrongFrom(const QuestionBank& src)
{
    const vector<shared_ptr<Question>>& qs = src.all();
    for (size_t i = 0; i < qs.size(); ++i)
    {
        if (!qs[i]->right()) add(qs[i]->fresh());
    }
}

int QuestionBank::num() const
{
    return (int)m_qs.size();
}

string QuestionBank::owner() const { return m_owner; }
string QuestionBank::date() const { return m_date; }

const vector<shared_ptr<Question>>& QuestionBank::all() const
{
    return m_qs;
}

// 下面的统计都通过基类指针调用虚函数，不用关心具体是哪种图形
int QuestionBank::rightCount() const
{
    int count = 0;
    for (size_t i = 0; i < m_qs.size(); ++i)
    {
        if (m_qs[i]->right()) ++count;
    }
    return count;
}

int QuestionBank::points() const
{
    int sum = 0;
    for (size_t i = 0; i < m_qs.size(); ++i)
    {
        sum += m_qs[i]->points();
    }
    return sum;
}

int QuestionBank::maxPoints() const
{
    return 2 * num();
}

int QuestionBank::seconds() const
{
    int sum = 0;
    for (size_t i = 0; i < m_qs.size(); ++i)
    {
        sum += m_qs[i]->seconds();
    }
    return sum;
}

double QuestionBank::accuracy() const
{
    if (m_qs.empty()) return 0;
    return 100.0 * rightCount() / num();
}

// 练习：一题一题显示、输入面积和周长、立刻判分（实验二的 practice() 升级版）
void QuestionBank::practice()
{
    if (m_qs.empty())
    {
        cout << "题库为空，无法练习。\n";
        return;
    }

    for (size_t i = 0; i < m_qs.size(); ++i)
    {
        clearScreen();
        printTitle("第 " + to_string(i + 1) + " / " + to_string(m_qs.size()) + " 题");
        m_qs[i]->show();
        printLine();

        clock_t begin = clock();
        double area = inputNumber("请输入面积：", 0.01, 1000000000.0);
        double perimeter = inputNumber("请输入周长：", 0.01, 1000000000.0);
        int sec = (int)((clock() - begin) / CLOCKS_PER_SEC);

        m_qs[i]->setAnswer(area, perimeter, sec); // 录入答案并判分
        cout << '\n';
        m_qs[i]->showAnswer();
        pause();
    }
}

// 回看：p 上一题、n 下一题、q 返回
void QuestionBank::review() const
{
    if (m_qs.empty()) return;

    size_t index = 0;
    while (true)
    {
        clearScreen();
        printTitle("回看（" + m_date + "）— 第 " + to_string(index + 1) +
                   " / " + to_string(m_qs.size()) + " 题");
        m_qs[index]->show();
        m_qs[index]->showAnswer();
        printLine();
        cout << "[p] 上一题   [n] 下一题   [q] 返回\n";

        string cmd = inputLine("请选择：");
        if (cmd == "q" || cmd == "Q") return;
        if ((cmd == "p" || cmd == "P") && index > 0) --index;
        if ((cmd == "n" || cmd == "N") && index + 1 < m_qs.size()) ++index;
    }
}

// 成绩汇总
void QuestionBank::showScore() const
{
    printTitle("本次成绩");
    cout << "总题数：" << num() << "\n"
         << "全对题数：" << rightCount() << "\n"
         << "得分：" << points() << " / " << maxPoints() << "\n"
         << "正确率：" << formatNumber(accuracy()) << "%\n"
         << "总用时：" << seconds() << " 秒\n";
}
