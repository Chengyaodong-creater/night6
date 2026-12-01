#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include "QuestionBank.h"

#include <vector>

// 一个用户：名字、密码哈希、累计统计（排行榜要用）
struct User
{
    std::string name;
    unsigned long password = 0; // 密码哈希，文件里不存明文
    int totalQ = 0;             // 累计做题数
    int correctQ = 0;           // 累计全对题数
    int totalSec = 0;           // 累计用时

    double accuracy() const
    {
        return totalQ ? 100.0 * correctQ / totalQ : 0;
    }
    double avgSeconds() const
    {
        return totalQ ? double(totalSec) / totalQ : 0;
    }
};

/*
 * 用户管理类 —— 文件输入输出流 + 排行榜
 *
 * 需要文件流的两个地方（图片扩展需求）：
 *   1) 用户信息：users.txt      一行一个用户：名字 密码哈希 总题数 正确题数 总用时
 *   2) 练习记录：history.txt    一次练习一个 SESSION 块，块内一行一道题
 * 关闭程序后重新登录，load() 把两个文件读回来，就能看历史题目和正确率。
 */
class UserManager
{
private:
    std::vector<User> m_users;            // 所有用户
    std::vector<QuestionBank> m_history;  // 所有练习记录（每个记录就是一个题库对象）

    void loadUsers();
    void loadHistory();
    void saveUsers() const;
    void saveHistory() const;
    User* find(const std::string& name);

public:
    void load(); // 启动时调用：读两个文件

    bool  reg(const std::string& name, const std::string& pwd, std::string& err);
    User* login(const std::string& name, const std::string& pwd);

    void addRecord(const QuestionBank& bank); // 存一次练习 + 更新用户统计
    std::vector<const QuestionBank*> historyOf(const std::string& name) const;
    std::vector<const User*> rank(bool byAccuracy) const; // 两个排行榜
};

#endif
