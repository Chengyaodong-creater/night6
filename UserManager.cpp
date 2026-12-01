#include "UserManager.h"

#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

// ---------- users.txt：一行一个用户 ----------
void UserManager::loadUsers()
{
    ifstream in(USER_FILE);
    string line;

    while (getline(in, line))
    {
        if (line.empty() || line[0] == '#') continue;

        istringstream parser(line);
        User user;
        parser >> user.name >> user.password >> user.totalQ >> user.correctQ >> user.totalSec;
        if (!user.name.empty()) m_users.push_back(user);
    }

    if (m_users.empty()) // 第一次运行：给一个演示账号，方便直接登录
    {
        User demo;
        demo.name = "xiaoming";
        demo.password = hashPassword("123456");
        m_users.push_back(demo);
        saveUsers();
    }
}

void UserManager::saveUsers() const
{
    ofstream out(USER_FILE);
    if (!out)
    {
        cout << "无法写入 " << USER_FILE << "\n";
        return;
    }

    out << "# 用户名 密码哈希 总题数 正确题数 总用时\n";
    for (size_t i = 0; i < m_users.size(); ++i)
    {
        out << m_users[i].name << ' ' << m_users[i].password << ' '
            << m_users[i].totalQ << ' ' << m_users[i].correctQ << ' '
            << m_users[i].totalSec << '\n';
    }
}

// ---------- history.txt：SESSION 开头、END 结尾，中间一行一道题 ----------
void UserManager::loadHistory()
{
    ifstream in(HISTORY_FILE);
    string line;
    bool reading = false;
    QuestionBank bank;

    while (getline(in, line))
    {
        if (line.empty() || line[0] == '#') continue;

        if (line.compare(0, 8, "SESSION ") == 0)
        {
            istringstream parser(line.substr(8));
            string owner, date;
            parser >> owner >> date;
            bank = QuestionBank(owner, date); // 一次练习 = 一个题库对象
            reading = true;
        }
        else if (line == "END" && reading)
        {
            m_history.push_back(bank);
            reading = false;
        }
        else if (line.compare(0, 2, "Q ") == 0 && reading)
        {
            shared_ptr<Question> q = Question::load(line.substr(2));
            if (q) bank.add(q);
        }
    }
}

void UserManager::saveHistory() const
{
    ofstream out(HISTORY_FILE);
    if (!out)
    {
        cout << "无法写入 " << HISTORY_FILE << "\n";
        return;
    }

    out << "# 练习记录\n";
    for (size_t i = 0; i < m_history.size(); ++i)
    {
        out << "SESSION " << m_history[i].owner() << ' ' << m_history[i].date() << '\n';
        const vector<shared_ptr<Question>>& qs = m_history[i].all();
        for (size_t j = 0; j < qs.size(); ++j)
        {
            out << "Q " << qs[j]->save() << '\n';
        }
        out << "END\n";
    }
}

void UserManager::load()
{
    loadUsers();
    loadHistory();
}

User* UserManager::find(const string& name)
{
    for (size_t i = 0; i < m_users.size(); ++i)
    {
        if (m_users[i].name == name) return &m_users[i];
    }
    return nullptr;
}

// 注册：检查格式、查重，通过后存哈希并写文件
bool UserManager::reg(const string& name, const string& pwd, string& err)
{
    if (name.size() < 3 || name.size() > 20 || name.find(' ') != string::npos)
    {
        err = "用户名要是 3~20 个字符，且不能有空格。";
        return false;
    }
    if (pwd.size() < 6)
    {
        err = "密码至少 6 位。";
        return false;
    }
    if (find(name) != nullptr)
    {
        err = "用户名已存在。";
        return false;
    }

    User user;
    user.name = name;
    user.password = hashPassword(pwd);
    m_users.push_back(user);
    saveUsers();
    return true;
}

// 登录：比较密码哈希
User* UserManager::login(const string& name, const string& pwd)
{
    User* user = find(name);
    if (user == nullptr) return nullptr;
    if (user->password != hashPassword(pwd)) return nullptr;
    return user;
}

// 一次练习结束：存 history.txt，同时更新该用户的累计统计并写 users.txt
void UserManager::addRecord(const QuestionBank& bank)
{
    m_history.push_back(bank);
    saveHistory();

    User* user = find(bank.owner());
    if (user != nullptr)
    {
        user->totalQ += bank.num();
        user->correctQ += bank.rightCount();
        user->totalSec += bank.seconds();
        saveUsers();
    }
}

// 取某个用户的全部练习记录，最近的排前面
vector<const QuestionBank*> UserManager::historyOf(const string& name) const
{
    vector<const QuestionBank*> list;
    for (size_t i = 0; i < m_history.size(); ++i)
    {
        if (m_history[i].owner() == name) list.push_back(&m_history[i]);
    }
    reverse(list.begin(), list.end());
    return list;
}

// 两个排行榜：正确率从高到低 / 平均每题用时从少到多
vector<const User*> UserManager::rank(bool byAccuracy) const
{
    vector<const User*> rows;
    for (size_t i = 0; i < m_users.size(); ++i)
    {
        if (m_users[i].totalQ > 0) rows.push_back(&m_users[i]); // 做过题才上榜
    }

    sort(rows.begin(), rows.end(), [byAccuracy](const User* x, const User* y)
    {
        return byAccuracy ? x->accuracy() > y->accuracy()
                          : x->avgSeconds() < y->avgSeconds();
    });
    return rows;
}
