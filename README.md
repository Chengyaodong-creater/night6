# 简单几何图形题库系统（C++ 面向对象程序设计 · 设计报告 2）

在实验一（TriangleQuestion 类）、实验二（QuestionBank 组合/依赖）基础上完成的小型应用程序：
**继承 + 多态 + STL vector + 文件输入输出流 + 用户管理 + 排行榜**。

## 功能

1. 随机出题：正方形、长方形、圆、三角形、等腰梯形、椭圆六种图形，类型和尺寸都随机
2. 用户自己输入每次练习的题目数（1~20）
3. 键盘输入面积、周长，程序按 1% 误差判分（面积 1 分、周长 1 分）
4. 练习结束汇总成绩：总题数、全对题数、得分、正确率、总用时
5. 回看题目：`p` 上一题、`n` 下一题、`q` 返回
6. 用户管理：注册、登录、注销（密码存哈希，不存明文）
7. 文件保存：`data/users.txt`（用户与累计统计）、`data/history.txt`（每次练习的逐题记录）
8. 关闭程序后重新登录，仍能查看做过的题目和当时的正确率
9. 两个排行榜：正确率榜、速度榜（平均每题用时），自己那一行标 `← 我`

## 类结构

| 类 | 说明 |
|---|---|
| `Question` | 题目基类（抽象类）：名字、已知条件、公式提示、面积、周长五个纯虚函数；判分、显示、存读在基类实现 |
| `SquareQuestion` / `RectangleQuestion` / `CircleQuestion` / `TriangleQuestion` / `TrapezoidQuestion` / `EllipseQuestion` | 六个派生类，各自实现公式；三角形保留实验一的合法性验证与类型判断 |
| `QuestionBank` | 题库（整体类）：`std::vector<std::shared_ptr<Question>>` 基类指针容器，负责练习、回看、成绩 |
| `User` / `UserManager` | 用户与用户管理：`users.txt`、`history.txt` 读写，注册登录，历史记录，两个排行榜 |

## 编译运行

- 环境：Visual Studio 2022，MSVC v143，C++17
- 打开 `GeometryBank.sln`，平台选 **x64**、配置选 **Debug**，按 **F5**
- 也可以直接运行 `build/x64/Debug/GeometryBank.exe`（首次运行会自动创建 `data` 文件夹）
- 演示账号：`xiaoming` / `123456`

## 数据文件

```
data/users.txt     用户名 密码哈希 总题数 正确题数 总用时
data/history.txt   SESSION 用户 日期 / Q 类型 a b c 用户面积 用户周长 是否作答 用时 / END
```

删掉 `data` 文件夹即可清空重来。

## 说明

- 程序是控制台程序，中文按 UTF-8 输出（`main.cpp` 里设置了控制台代码页）
- `build/`、`data/`、`.vs/` 是编译产物和本地数据，不需要提交到仓库
