#ifndef COMMON_H
#define COMMON_H

/*
 * Common.h —— 全局小工具（不是类，是到处都要用的普通函数）
 * 实验一、实验二里散落在各处的输入/输出/日期/哈希代码，统一收到这里。
 */

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <direct.h>
#endif

// 数据文件固定放在当前目录的 data 文件夹
inline const std::string USER_FILE = "data/users.txt";     // 用户信息
inline const std::string HISTORY_FILE = "data/history.txt"; // 练习记录

// 清屏（Windows 控制台）
inline void clearScreen()
{
    std::system("cls");
}

// 一条分隔线
inline void printLine(char ch = '-', int count = 70)
{
    std::cout << std::string(count, ch) << '\n';
}

// 标题
inline void printTitle(const std::string& title)
{
    printLine('=');
    std::cout << "  " << title << '\n';
    printLine('=');
}

// 暂停，等用户按回车
inline void pause()
{
    std::cout << "\n按 Enter 键继续...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// 读一整行（用户名、密码、回看命令用它）
inline std::string inputLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string text;
    std::getline(std::cin, text);
    return text;
}

// 函数模板：读一个数字并检查范围（菜单用 int，面积/周长用 double）
template <class T>
T inputNumber(const std::string& prompt, T low, T high)
{
    while (true)
    {
        std::istringstream parser(inputLine(prompt));
        T value;
        std::string extra;
        if ((parser >> value) && !(parser >> extra) && value >= low && value <= high)
        {
            return value;
        }
        std::cout << "输入不正确，请重新输入。\n";
    }
}

// 保留两位小数，去掉末尾多余的 0
inline std::string formatNumber(double value)
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    std::string text = out.str();
    while (!text.empty() && text.back() == '0')
    {
        text.pop_back();
    }
    if (!text.empty() && text.back() == '.')
    {
        text.pop_back();
    }
    return text;
}

// 今天的日期，作为一次练习的时间
inline std::string today()
{
    std::time_t now = std::time(0);
    std::tm local = {};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &local);
    return buffer;
}

// 密码哈希：把字符串变成一个整数，文件里不保存明文密码
inline unsigned long hashPassword(const std::string& password)
{
    unsigned long hash = 5381;
    for (char ch : password)
    {
        hash = hash * 33 + static_cast<unsigned char>(ch);
    }
    return hash;
}

// 创建 data 文件夹
inline void ensureDataDir()
{
#ifdef _WIN32
    _mkdir("data");
#else
    std::system("mkdir -p data");
#endif
}

#endif
