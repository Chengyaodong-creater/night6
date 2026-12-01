#include <iostream>

#ifdef _WIN32
#include <windows.h> // SetConsoleOutputCP / SetConsoleCP，解决控制台中文乱码
#endif

#include "UserManager.h"

using namespace std;

// 一次完整的练习：输入题目数 -> 随机出题 -> 作答判分 -> 存文件 -> 回看
void practiceOnce(UserManager& manager, const string& user)
{
    clearScreen();
    printTitle("开始练习");
    int count = inputNumber("本次练习几道题（1~20）：", 1, 20);

    QuestionBank bank(user, today()); // 一场练习 = 一个题库对象
    for (int i = 0; i < count; ++i)
    {
        bank.addRandom(); // 随机生成题目，以基类指针存进 vector
    }

    bank.practice(); // 逐题作答并判分

    clearScreen();
    bank.showScore();              // 汇总成绩
    manager.addRecord(bank);       // 写 history.txt，并更新 users.txt
    cout << "记录已保存到 " << HISTORY_FILE << "\n";
    pause();

    bank.review(); // 最后可以按 p/n 回看本次题目
}

// 历史记录：列出每次练习，选一个回看（关闭程序再登录也能看）
void showHistory(UserManager& manager, const string& user)
{
    vector<const QuestionBank*> list = manager.historyOf(user);

    clearScreen();
    printTitle("历史记录 — " + user);
    if (list.empty())
    {
        cout << "还没有练习记录。\n";
        pause();
        return;
    }

    cout << "序号  日期        题数  全对  正确率  用时\n";
    printLine();
    for (size_t i = 0; i < list.size(); ++i)
    {
        cout << i + 1 << "     " << list[i]->date() << "   "
             << list[i]->num() << "     " << list[i]->rightCount() << "     "
             << formatNumber(list[i]->accuracy()) << "%    "
             << list[i]->seconds() << "秒\n";
    }
    printLine();

    int pick = inputNumber("选择要回看的记录（0 返回）：", 0, (int)list.size());
    if (pick == 0) return;
    list[pick - 1]->review(); // 先回看这一场

    // 回看完，可以只重做这一场里做错的题（尺寸和当时一样，答案清空）
    QuestionBank redo(user, today());
    redo.addWrongFrom(*list[pick - 1]);
    if (redo.num() == 0)
    {
        cout << "\n这次练习全部答对，没有需要重做的题。\n";
        pause();
        return;
    }

    string answer = inputLine("这次有 " + to_string(redo.num()) +
                              " 道题没全对，要重做一遍吗？(y/n)：");
    if (answer != "y" && answer != "Y") return;

    redo.practice();          // 只出错的题
    clearScreen();
    redo.showScore();         // 重做后的成绩
    manager.addRecord(redo);  // 重做也是一次练习，存进历史、更新统计
    cout << "记录已保存到 " << HISTORY_FILE << "\n";
    pause();
}

// 排行榜：正确率榜 / 速度榜
void showRank(UserManager& manager, const string& user)
{
    clearScreen();
    printTitle("排行榜");
    cout << "  1. 正确率榜\n"
         << "  2. 速度榜（平均每题用时）\n"
         << "  0. 返回\n";
    printLine();

    int choice = inputNumber("请选择：", 0, 2);
    if (choice == 0) return;

    bool byAccuracy = (choice == 1);
    vector<const User*> rows = manager.rank(byAccuracy);

    clearScreen();
    printTitle(byAccuracy ? "正确率排行榜" : "速度排行榜");
    if (rows.empty())
    {
        cout << "还没有人做过题，先练习一次吧。\n";
        pause();
        return;
    }

    cout << "名次  用户              题数  正确率  平均每题\n";
    printLine();
    for (size_t i = 0; i < rows.size(); ++i)
    {
        cout << i + 1 << "     " << rows[i]->name << "  "
             << rows[i]->totalQ << "     "
             << formatNumber(rows[i]->accuracy()) << "%    "
             << formatNumber(rows[i]->avgSeconds()) << "秒";
        if (rows[i]->name == user) cout << "  ← 我";
        cout << "\n";
    }
    printLine();
    pause();
}

int main()
{
#ifdef _WIN32
    // 控制台改成 UTF-8，中文才不会乱码
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    srand(static_cast<unsigned>(time(0))); // 随机数种子（每次运行题目都不同）
    ensureDataDir();                       // 创建 data 文件夹

    UserManager manager;
    manager.load(); // 读 users.txt、history.txt

    string user; // 当前登录用户，空字符串表示未登录
    while (true)
    {
        if (user.empty())
        {
            // ---------- 主菜单（未登录） ----------
            clearScreen();
            printTitle("几何图形题库系统（未登录）");
            cout << "  1. 登录\n"
                 << "  2. 注册\n"
                 << "  0. 退出\n";
            printLine();

            int choice = inputNumber("请选择：", 0, 2);
            if (choice == 0) break;

            if (choice == 1)
            {
                string name = inputLine("用户名：");
                string pwd = inputLine("密码：");
                if (manager.login(name, pwd) != nullptr)
                {
                    user = name;
                    cout << "登录成功，欢迎 " << name << "！\n";
                }
                else
                {
                    cout << "用户名或密码错误。\n";
                }
                pause();
            }
            else
            {
                string name = inputLine("用户名（3~20 个字符）：");
                string pwd = inputLine("密码（至少 6 位）：");
                string pwd2 = inputLine("再输一次密码：");
                if (pwd != pwd2)
                {
                    cout << "两次密码不一致。\n";
                    pause();
                    continue;
                }

                string err;
                if (manager.reg(name, pwd, err))
                {
                    user = name;
                    cout << "注册成功，已自动登录。\n";
                }
                else
                {
                    cout << err << "\n";
                }
                pause();
            }
        }
        else
        {
            // ---------- 用户菜单 ----------
            clearScreen();
            printTitle("用户菜单 — " + user);
            cout << "  1. 开始练习\n"
                 << "  2. 查看历史记录\n"
                 << "  3. 查看排行榜\n"
                 << "  4. 注销\n";
            printLine();

            int choice = inputNumber("请选择：", 1, 4);
            if (choice == 1) practiceOnce(manager, user);
            else if (choice == 2) showHistory(manager, user);
            else if (choice == 3) showRank(manager, user);
            else
            {
                user.clear();
                cout << "已注销，返回主菜单。\n";
                pause();
            }
        }
    }

    cout << "谢谢使用，再见！\n";
    return 0;
}
