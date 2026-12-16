# 成员 B | 成绩逻辑与用户交互

版本：v1.2-D0 · 2026-12-16 · Grade Records Management System

**D0 责任调整：三人已确认（2026-12-16）。** D0 一次性实施责任由 C 转给 B；三人共同验收后交接 C，B 的临时公共骨架创建权限终止。启动 D0 仍需单独授权。其他 V1.2 技术决策、文件归属及后续分工不变。

**状态：P0 共 55 项已确认，尚未授权工程实施。** 本文取代 v1.2、v1.2-D0-r1、v1.1、v1.0 及 v0.1；所有测试尚未执行。v1.1 已调整文档责任：A 主责 README，B 主责演示脚本，C 提供构建/测试信息并保留集成与打包。v1.2 修正任务编号与保存/加载、菜单边界歧义，不改变既定功能和接口。公共技术契约以 `04_Common_Development_Specification.md` 为准。六个一级模块下的实际子操作数量待 TA 核实；课程具体截止时间和个人材料形式未明确。
## 01 任务概要与文件权限

**角色：Grade Logic & User Interaction Developer。** 核心 OOP 贡献是 GradeRecord 的合法状态、更新和与 Course 的实时计算协作，不是单纯编写菜单。Menu 为普通 namespace 函数，不创建 Application 类。

| 工作包 | 文件 | 主要产出 |
|---|---|---|
| D0（一次性） | 公共骨架、私有仓库与分支 | 三人共同验收并交接 C |
| B1 | GradeRecord.h/.cpp | 成绩构造、验证、更新、计算 |
| B2/B3 | Menu.h/.cpp | 六一级菜单、输入、确认、状态和持久化调用 |
| B4 | tests/test_B.cpp | TB01–TB09 断言及异常测试；TB10–12 CLI 实测 |
| B5 | tests/TestResults.md、demo/DemoScript.md | 汇总真实测试结果；主导演示脚本 |

D0 是额外的一次性工作，不改变 B1–B5 编号。责任调整已获三人确认；经单独授权启动后，B 主导私有仓库（邀请 A/C）、目录、六个公共头文件、build.bat、.gitignore、README 占位、规范及分支建设；可以临时创建必要的 A/C 所属公共骨架文件，不得实现他人业务逻辑或变更接口。三人核对验收后交接 C，记录 B 的真实 D0 贡献；交接后不修改 A/C 文件。D0 与全员核对 GradeRecord/Menu 接口；D1 先完成 GradeRecord，菜单辅助函数可并行；D2 基础类到位后交付；D3 使用真实 GradeManager/Persistence 完成 Menu。

## 02 B1 GradeRecord — 具体开发细则

| ID | 任务 | 验收 |
|---|---|---|
| B1.1 | 私有 studentId/courseId/三个原始分项 | ID 联合关联，不存 Student/Course 副本或长期指针 |
| B1.2 | 构造函数、静态分项验证 | 复用 A ID 验证；非有限/超范围抛 invalid_argument |
| B1.3 | const Getter | 输出原始成绩及关联 ID |
| B1.4 | updateScores 整体更新 | 三项均在 [0,100] 且有限；一项非法全不变 |
| B1.5 | calculateGrade(const Course&) const | 匹配 courseId；错误课程抛异常；按当前权重实时计算 |
| B1.6 | 模块测试 | 0/100、非法、更新失败、权重变化、错误课程 |

实际学生课程是否存在、联合键重复由 C 负责。总评不缓存，原始成绩不会随权重变更而改动。A 的 Course 提供权重 Getter，C 根据当前课程调用本方法；B 查询展示也调用同一方法，不另写公式。

### 冻结接口 GradeRecord.h

```cpp
class GradeRecord {
private:
    std::string studentId;
    std::string courseId;
    double homeworkScore;
    double midtermScore;
    double finalScore;
public:
    GradeRecord(const std::string& studentId,
                const std::string& courseId,
                double homeworkScore, double midtermScore,
                double finalScore);
    const std::string& getStudentId() const;
    const std::string& getCourseId() const;
    double getHomeworkScore() const;
    double getMidtermScore() const;
    double getFinalScore() const;
    bool updateScores(double homework, double midterm,
                      double finalExam);
    double calculateGrade(const Course& course) const;
    static bool isValidScore(double score);
    static bool areValidScores(double homework, double midterm,
                               double finalExam);
};
```

复用 Student::isValidId、Course::isValidId 验证 ID 格式；真实存在性由管理类检查。成绩必须 isfinite 且 [0,100]。构造非法抛异常；updateScores 全部合法才更新，否则 false、三项保持原值。calculateGrade 检查 course.getId() 与自身 courseId 一致，不匹配抛 invalid_argument；正确时按当前权重计算，不改任何对象，不缓存。

## 03 B2 Menu — 具体开发细则

```cpp
namespace Menu {
    void run(GradeManager& manager,
             const std::string& dataDirectory);
}
```

| ID | 任务 | 验收 |
|---|---|---|
| B2.1 | 主菜单与二级菜单 | 六一级模块，0 Exit/0 Back；循环不递归，不清屏 |
| B2.2 | 通用输入帮助函数 | getline 全行、完整 int/double 解析、EOF 安全退出 |
| B2.3 | 输入和业务验证分层 | 菜单检查格式，复用静态验证，核心类/manager 最终独立验证 |
| B2.4 | 学生管理菜单 | 添加、改名、删除前确认和关联数、只读列表 |
| B2.5 | 课程管理菜单 | 添加、改名、改学分、改权重确认、级联确认、列表 |
| B2.6 | 成绩菜单 | 添加/修改分支、已有记录显示与确认、三分项输入、删除确认 |
| B2.7 | 查询/统计 | 调 C 查询，按当前 Course 计算总评；平均调用 C 输出引用，不自己重复统计公式 |
| B2.8 | 英文输出与格式化 | 正常 cout、错误/警告 cerr；两位小数；不能编造失败原因 |

菜单及绑定接口（准确签名见 04 §3）：

| 一级模块 | 二级操作 | 调用 |
|---|---|---|
| Manage Students | Add / Edit Student Name / Delete / List All Students | addStudent、updateStudentName、findStudent、countStudentRecords、deleteStudent、getStudents |
| Manage Courses | Add / Edit Course Name / Edit Course Credits / Edit Grading Weights / Delete / List All Courses | addCourse、updateCourseName/Credits/Weights、findCourse、countCourseRecords、deleteCourse、getCourses |
| Manage Grade Records | Record / Update Grade；Delete Grade Record | findGradeRecord、addGradeRecord、updateGradeRecord、deleteGradeRecord |
| Search Grades | Search by Student；Search by Course | findStudent/findCourse、getRecordsByStudent/Course、calculateGrade |
| Calculate Statistics | Student Weighted Average；Course Average | calculateStudentAverage、calculateCourseAverage；记录数与学分展示 |
| Save / Load Data | Save Data；Load Data | Persistence::saveData/loadData |

学生/课程列表遍历 const vector；成绩表包含原始分项和实时 Overall；统计无记录显示 INFO，不把失败当 0 分。只读指针和引用即时使用，任何修改前复制需继续用的 ID/值，修改后重新查找。Menu 不直接改对象私有字段，不写文件、不实现 C 的级联或统计规则。百分数除以 100 一次，权重输出乘 100。非法输入如 abc/90abc/NaN/Inf/空/越界应明确拒绝；普通错误重问当前步骤，EOF 不死循环。

## 04 B3 操作确认、启动与未保存管理

| 操作 | 确认规则 |
|---|---|
| 添加学生/课程/成绩 | 无额外确认 |
| 修改学生/课程名称、学分 | 无额外确认，展示结果 |
| 修改权重 | 显示旧/新权重、受影响记录数；确认后调用 |
| 修改已有成绩 | 显示旧成绩，确认后更新 |
| 删除任一对象/成绩 | 显示目标；学生/课程显示级联记录数；明确 Y/N |
| 手动保存 | 通常无确认；启动加载失败保护标记为 true 时必须确认 |
| 手动加载 | 有未保存修改时确认将替换当前状态 |
| 退出 | 有未保存修改时 Save and Exit / Exit Without Saving / Cancel |

取消或非法确认输入不得触发修改；Y/N 大小写均可，非合法选择重问，EOF 安全取消。确认由 Menu 发起；业务接口执行前仍验证。核心类/管理类不读取用户输入。

### P0-5.5 Dirty Flag 与 P0-7.7 覆盖保护

Menu::run 内维护 `bool hasUnsavedChanges` 和 `bool initialLoadFailed`，初始 dirty=false，启动 loadData 失败时 protection=true。不是对象内字段，不持久化。所有修改成功（包括同值更新）可保守标 dirty=true；失败、取消、只读操作不改变标记。

| 事件 | hasUnsavedChanges | initialLoadFailed |
|---|---|---|
| 启动加载成功 | false | false |
| 启动加载失败 | false | true |
| 成功增改删 | true | 不变 |
| 失败/取消/查询统计 | 不变 | 不变 |
| 后续加载成功 | false | false |
| 保存成功（正式文件已提交，即使 bak 清理失败） | false | false |
| 保存或加载失败 | 不变 | 不变 |

所有保存入口（含 Save and Exit）必须走同一个保护确认流程。启动没有加载数据时，提示可能存在损坏/不可读文件、保存可能覆盖旧数据；即使首次无文件也多一次确认。拒绝确认不保存。Save and Exit 只有保存成功才退出；失败或取消返回菜单。Exit Without Saving 仅放弃内存修改，不修改文件。加载成功整体替换，加载失败内存与标记保持不变。

### P0-5.6 启动与退出

`Menu::run()` 的前置条件：传入新创建、三集合均为空的 GradeManager（正式应用入口）；测试也须遵守。main 创建空 manager 并调用 Menu::run；Menu 自动尝试加载。成功显示数据数量；失败统一提示 `No saved data was loaded. Starting with an empty system.`，并提示检查可能存在的文件，不谎称文件不存在或损坏的具体原因。正常进入菜单。只在用户明确选择或保存成功后退出；EOF 为不能继续输入的例外。启动加载失败后的保存确认见 5.5。

### 输出与错误契约

| 类型 | 输出流 | 示例 |
|---|---|---|
| 成功 | cout | [OK] Student added successfully. |
| 信息/取消 | cout | [INFO] Operation cancelled. |
| 错误 | cerr | [ERROR] Invalid menu option. |
| 破坏性警告 | cerr | [WARNING] This will delete 5 grade records. |

成绩、学分、平均值 fixed/setprecision(2)；权重乘 100，显示两位小数加 %。存储和计算不舍入。错误示例：Student ID already exists / Course not found / Score must be between 0 and 100 / Grading weights must total 100% / Failed to load data. Current data unchanged.；无记录用 INFO。只有能够可靠判定原因才显示具体消息，否则通用失败。saveData 返回 true 即正式文件已提交，正常清除标记；返回 false 时提示检查目录、权限和遗留备份，不断言具体失败原因；恢复指引见 README。四类和 Persistence 不直接输出用户交互；Menu 负责，main 仅可输出意外致命诊断。

## 05 B4 测试清单（全部 NOT RUN）

| ID | 测试 | 预期结果 |
|---|---|---|
| TB01 | 合法 GradeRecord 构造；非法关联 ID 或非法初始分项 | 合法字段正确；非法构造抛异常 |
| TB02 | 成绩 0 | 合法 |
| TB03 | 成绩 100 | 合法 |
| TB04 | 负值、超 100、NaN/Inf | 拒绝 |
| TB05 | 合法三项成绩修改 | true，三个分项正确 |
| TB06 | 三项中有一项非法 | false，所有旧值不变 |
| TB07 | 正常总评；小数成绩 | 当前权重计算正确 |
| TB08 | 更新权重后再次计算 | 89.50 → 89.00；原始分项不变 |
| TB09 | 传入其他课程计算 | invalid_argument |
| TB10 | CLI 非数字、90abc、菜单越界、百分比、EOF | 提示/重问；转换一次；EOF 不死循环 |
| TB11 | 用户取消成绩修改、权重修改、删除；取消级联删除 | 无业务修改，标记不变 |
| TB12 | Dirty Flag、未保存退出/加载、启动加载失败的首次保存（含 Save and Exit）、保存失败/取消、正常成功 | 依确认矩阵与标记状态机；无未授权覆盖；保存失败不退出 |

编译 B 的 GradeRecord 断言测试（根目录）：

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_B.cpp Student.cpp Course.cpp GradeRecord.cpp -o test_B.exe
```

TB10–12 以完整 CLI 手动执行或输入脚本复现；若 test_B.cpp 调用 Menu，需额外链接 GradeManager.cpp Persistence.cpp Menu.cpp，与 C 同步脚本。测试不定义 NDEBUG；浮点按容差；非法更新需查三个旧分项。对每个确认取消和保存失败检查状态标记；用独立数据目录或临时测试副本，不覆盖正式样例。启动无数据、坏文件及保存保护标记须包括 Save and Exit 入口。EOF 安全退出且不无确认写文件。

## 06 B5 测试报告、演示脚本、交接与答辩

| 交付 | 具体要求 |
|---|---|
| TestResults.md | 汇总 A/B/C 与 TI01–TI08；字段：ID、Owner、Type、Starting State、Input/Action、Expected、Actual、Status、Evidence；实际命令和 g++ 版本 |
| demo/DemoScript.md | B 主责：合法样例启动、创建/录入、非法修改不变、改权重、统计、取消及确认级联删除、保存重启；排练前恢复独立样例；A 核对数据与恢复，C 核对集成，三人共同排练 |
| CLI 测试记录 | 真实终端输出、代表性截图/日志；未执行 NOT RUN，依赖缺失 BLOCKED |
| PR 交接 | GradeRecord 先交付，Menu 等依赖；说明实际测试与剩余问题 |
| 个人一页 | 手写本人实现部分的核心伪代码及互评；真实 AI 记录 |

报告不得只写预期值，必须记录实际结果。测试断言中止后未执行的用例不能标通过。未通过问题由责任人修复。可记录代表性截图，不需每项截图。使用公共标准数据和预期结果 04 §4.3、§7.4。

| 课堂知识 | 实际代码与自测问题 |
|---|---|
| L08 函数与引用 | 输入函数如何复用？const Course& 有什么优势？ |
| L11 const/static | 为什么 calculateGrade 是 const？验证函数为何 static？ |
| L12 封装与协作 | 为什么 GradeRecord 不保存课程副本？怎样拒绝非法更新且不破坏状态？ |
| L13 标准类模板 | 如何使用 vector<GradeRecord> 查询副本？ |
| L14 错误流与异常 | cout/cerr 区别？何时 throw、false、assert？EOF 怎样处理？ |
| 状态逻辑 | Dirty Flag 如何变化？启动加载失败为何需要首次保存确认？ |

至少一次不看代码模拟问答，自己手写成绩更新/总评或确认流程伪代码，独立修改一个简单输入规则，能解释一次 A/B/C 调用。建议现场 B 介绍成绩逻辑、非法录入和修改后的实时查询。

## 共同执行规则

README.md 由 A 主责，demo/DemoScript.md 由 B 主责；C 提供构建/测试和集成信息，仍主导验收打包。三人复核，不重复撰写。

- C++11 / Windows g++ (MinGW-w64) / 离线 CLI / 虚构数据 / 无第三方库；从项目根目录编译运行。英文界面与代码命名，注释和 README 英文为主。
- D0 责任调整已获三人确认；经单独授权启动后，由 B 主导一次性公共骨架建设（含六个 .h、目录、build.bat、.gitignore、README 占位、规范、私有仓库与分支）；A/C 共同核对，三人验收同一 main 基准后交接 C（确认 C 具有后续仓库管理所需权限）。仅 D0 期间 B 获得必要公共文件创建权限；交接后恢复原文件归属，C 负责后续仓库、脚本维护和集成。当前是文档交付，不是实施授权。
- AI 开发输入：老师 Final Project PDF、04 公共规范、00 全组分工、本人任务 MD、冻结头文件与最新代码；相关 Lecture PDF 用作课程参考。AI 只写本人负责文件（B 经单独授权的 D0 公共骨架创建为唯一临时例外，交接后终止）；可以阅读、调用和测试其他模块，发现冲突先报告。公共签名/行为、范围及重要设计变更须协商；不重复实现其他模块，不引入额外类或高版本语法。
- 按模块先说明短方案，再实现、编译、真实测试、修复、解释代码、记录交接。不能将未执行/缺依赖测试写为 PASS。可用独立测试临时模拟，不能当正式功能提交。代码优先清晰普通循环和函数，适度 const/static/引用/异常，不强制继承、模板或运算符重载。
- 采用 .h 声明、.cpp 实现、main 入口、Include Guards；头文件无 using namespace std；构造函数建立合法状态，私有字段受控更新。用 cout 输出正常信息、cerr 输出错误；业务模块不直接交互；测试用 assert 和 try-catch，普通错误用返回值而非 abort。
- 每位成员提供 AI 使用记录（工具/人员、任务/文件、帮助、自身贡献、验证、外部来源）；未使用 AI 也明确声明。自己验证、理解与独立写伪代码，不能把纯阅读 AI 代码当独立编写。
