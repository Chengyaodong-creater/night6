# 简单几何图形题库系统（C++ 面向对象程序设计 · 设计报告 2）

在实验一（`TriangleQuestion` 类）和实验二（`QuestionBank` 组合/依赖）的基础上完成的小型应用程序，
综合运用**继承与多态、STL 容器、文件输入输出流、用户管理**。

## 功能

1. **随机出题**：正方形、长方形、圆、三角形、等腰梯形、椭圆六种图形，类型和尺寸都随机，题目数量由用户输入（1~20）
2. **自动判分**：输入面积、周长，按 1% 误差判定（面积 1 分、周长 1 分）
3. **成绩汇总**：总题数、全对题数、得分、正确率、总用时
4. **回看**：`p` 上一题、`n` 下一题、`q` 返回
5. **用户管理**：注册、登录、注销（密码存哈希，不存明文）
6. **文件保存**：`data/users.txt`（用户与累计统计）、`data/history.txt`（每次练习的逐题记录）
7. **历史记录**：关闭程序后重新登录，仍能查看做过的题目和当时的正确率
8. **两个排行榜**：正确率榜、速度榜（平均每题用时），自己一行标 `← 我`
9. **重做错题**：回看某次练习后，可以只重做那次没全对的题（图形尺寸不变、答案清空），重做结果存为新记录，旧记录不受影响

## 类结构

| 类 | 说明 |
|---|---|
| `Question` | 题目基类（抽象类）：`name / known / formula / area / perimeter` 五个纯虚函数；判分、显示、存读、工厂在基类实现 |
| `SquareQuestion` `RectangleQuestion` `CircleQuestion` `TriangleQuestion` `TrapezoidQuestion` `EllipseQuestion` | 六个派生类，各自实现公式；三角形保留实验一的合法性验证与类型判断 |
| `QuestionBank` | 题库（整体类）：`std::vector<std::shared_ptr<Question>>` 基类指针容器，负责练习、回看、错题重做、成绩统计 |
| `User` / `UserManager` | 用户与用户管理：读写两个数据文件、注册登录、历史记录、两个排行榜 |
| `main.cpp` | 菜单与流程（登录/练习/历史/排行/注销） |

## 文件说明

```
GeometryBank.sln            解决方案（双击打开）
GeometryBank.vcxproj        工程文件（VS2022 / MSVC v143 / C++17）
Common.h                    输入、清屏、日期、密码哈希等工具函数
Question.h / Question.cpp   题目基类 + 六个派生类
QuestionBank.h / .cpp       题库：练习、回看、重做错题、成绩
UserManager.h / .cpp        用户、文件读写、历史记录、排行榜
main.cpp                    菜单与整体流程
代码说明.txt                 代码结构 + 设计报告要求逐条对照
运行步骤.txt                 从打开到运行的详细步骤
代码讲解.md                 逐文件讲解 + 答辩讲稿 + 常见提问
```

## 编译运行

- 环境：Visual Studio 2022，MSVC v143，C++17
- 打开 `GeometryBank.sln` → 平台选 **x64**、配置选 **Debug** → 按 **F5**
- 首次运行会自动创建 `data` 文件夹和演示账号：`xiaoming` / `123456`

## 数据文件

运行后会在当前目录生成 `data` 文件夹（已在 `.gitignore` 中忽略）：

```
data/users.txt     用户名 密码哈希 总题数 正确题数 总用时
data/history.txt   SESSION 用户名 日期 / Q 类型 a b c 用户面积 用户周长 是否作答 用时 / END
```

- 一次练习写成一个 `SESSION … END` 块，块内一行一道题
- 文件里只存**用户答案**，对错在读回时用公式重新计算，避免数据自相矛盾

## 说明

- 控制台程序，中文按 UTF-8 输出（`main.cpp` 中设置了控制台代码页）
- `build/`、`.vs/`、`data/` 都是本地产物，不提交到仓库（见 `.gitignore`）
- 题目对象用 `shared_ptr` 管理：题库与历史记录共享只读的题目对象，无需手写深拷贝与析构
