# 成员 C | 系统管理与业务集成

版本：v1.2-D0 · 2026-12-16 · Grade Records Management System

**D0 责任调整：三人已确认（2026-12-16）。** D0 一次性实施责任由 C 转给 B；三人共同验收后交接 C，B 的临时公共骨架创建权限终止。启动 D0 仍需单独授权。其他 V1.2 技术决策、文件归属及后续分工不变。

**状态：P0 共 55 项已确认，尚未授权工程实施。** 本文取代 v1.2、v1.2-D0-r1、v1.1、v1.0 及 v0.1；所有测试尚未执行。v1.1 已调整文档责任：A 主责 README，B 主责演示脚本，C 提供构建/测试信息并保留集成与打包。v1.2 修正任务编号与保存/加载、菜单边界歧义，不改变既定功能和接口。公共技术契约以 `04_Common_Development_Specification.md` 为准。六个一级模块下的实际子操作数量待 TA 核实；课程具体截止时间和个人材料形式未明确。
## 01 任务概要与文件权限

**角色：System Logic & Integration Developer。** 核心 OOP 贡献是 GradeManager 统一拥有实体对象、管理关联、协调真实业务、实现删除及统计。main 只是附加集成任务；不增加无实际职责的 Manager 类。

| 工作包 | 文件 | 主要产出 |
|---|---|---|
| C1/C2 | GradeManager.h/.cpp | 三集合、查询、唯一性、关联、修改、级联、统计 |
| C3 | main.cpp、build.bat、run_tests.bat、.gitignore | D0 核对与接收交接；入口、Windows 构建、测试与协作 |
| C4 | tests/test_C.cpp | TC01–TC15 及主导 TI01–TI08 |
| C5 | 最终提交包 | 集成验收、打包；向 A/B 提供技术信息 |

D0 由 B 主导统一骨架及私有 GitHub 建设，C 核对公共头文件、脚本与分支，参与三人验收并接收仓库维护及集成责任；不重复建设已验收骨架。之后不改 A/B 所属实现。C 负责集成协调，各 owner 修自己的模块，不能把全部 Debug 压给 C。

## 02 C1 GradeManager — 实体与集合

| ID | 任务 | 验收 |
|---|---|---|
| C1.1 | 按值拥有三个私有 vector | Student/Course/GradeRecord；自动生命周期，无 new/delete |
| C1.2 | addStudent/addCourse | 复用 A 静态验证；重复 ID false；合法才构造加入 |
| C1.3 | findStudent/findCourse | 临时只读指针，未找到 nullptr |
| C1.4 | updateStudentName | 查找后调用 A 的 updateName；非法/不存在 false |
| C1.5 | updateCourseName/Credits/Weights | 调用 A 更新方法；三个权重整体修改 |
| C1.6 | getStudents/getCourses/getGradeRecords | const vector&，供菜单列表与 A 保存；不能外部直接改 |
| C1.7 | countStudentRecords/countCourseRecords | 统计删除影响数；不存在/无记录为 0，find 区分 |

避免把 ID 声明为 const 成员导致 vector erase/赋值不可行。无长期裸指针关系、无自定义无意义析构或复制构造。Menu/Persistence 只通过公共接口。GradeManager 不直接交互、不读写文件；内部修改使用自己的循环或私有查找，不 const_cast。

## 03 C2 GradeManager — 业务协调与统计

| ID | 任务 | 验收 |
|---|---|---|
| C2.1 | addGradeRecord | student/course 都存在、联合键唯一、分项合法，任何失败 false |
| C2.2 | find/updateGradeRecord | 精确联合键；已有才能更新，调用 B 的 updateScores，不自动覆盖 |
| C2.3 | deleteGradeRecord | 删除指定记录；不删除实体；不存在 false |
| C2.4 | deleteStudent/deleteCourse | 检查对象存在，移除所有关联记录再删除实体；无关数据保持；确认由 B 负责 |
| C2.5 | getRecordsByStudent/Course | 返回记录副本，空集合表示无匹配；不泄漏可写内部容器 |
| C2.6 | calculateStudentAverage | 当前 Course 学分和 B 的实时总评；学分加权 |
| C2.7 | calculateCourseAverage | 当前 Course 的所有记录总评算术平均 |
| C2.8 | 失败和引用管理 | 不存在/无记录统计 false，输出引用不变；真实零分合法；修改后旧指针/引用不再使用 |
| C2.9 | 持久化协作 | 允许 A 以 add 接口完整恢复临时对象并整体移动赋值；不引入额外 API |

数据关联只通过 ID。每次计算找到当前课程，并由 GradeRecord::calculateGrade 计算；C 不自行重复总评权重公式。所有普通失败不得改变原有状态；删除前检查存在性，删除迭代时避免使用已失效 iterator；普通 for 循环足够。检查无孤立记录。对极端数据避免非有限统计输出；不添加复杂生产级事务。

### 冻结接口 GradeManager.h

```cpp
class GradeManager {
private:
    std::vector<Student> students;
    std::vector<Course> courses;
    std::vector<GradeRecord> records;
public:
    bool addStudent(const std::string& id,
                    const std::string& name);
    bool updateStudentName(const std::string& id,
                           const std::string& newName);
    bool deleteStudent(const std::string& id);
    const Student* findStudent(const std::string& id) const;
    std::size_t countStudentRecords(const std::string& id) const;

    bool addCourse(const std::string& id,
                   const std::string& name, double credits,
                   double homeworkWeight, double midtermWeight,
                   double finalWeight);
    bool updateCourseName(const std::string& id,
                          const std::string& newName);
    bool updateCourseCredits(const std::string& id,
                             double newCredits);
    bool updateCourseWeights(const std::string& id,
                             double homework, double midterm,
                             double finalExam);
    bool deleteCourse(const std::string& id);
    const Course* findCourse(const std::string& id) const;
    std::size_t countCourseRecords(const std::string& id) const;

    bool addGradeRecord(const std::string& studentId,
                        const std::string& courseId,
                        double homework, double midterm,
                        double finalExam);
    bool updateGradeRecord(const std::string& studentId,
                           const std::string& courseId,
                           double homework, double midterm,
                           double finalExam);
    bool deleteGradeRecord(const std::string& studentId,
                           const std::string& courseId);
    const GradeRecord* findGradeRecord(
        const std::string& studentId,
        const std::string& courseId) const;

    std::vector<GradeRecord> getRecordsByStudent(
        const std::string& studentId) const;
    std::vector<GradeRecord> getRecordsByCourse(
        const std::string& courseId) const;
    bool calculateStudentAverage(const std::string& studentId,
                                 double& result) const;
    bool calculateCourseAverage(const std::string& courseId,
                                double& result) const;
    const std::vector<Student>& getStudents() const;
    const std::vector<Course>& getCourses() const;
    const std::vector<GradeRecord>& getGradeRecords() const;
};
```

| 接口组 | 业务契约 |
|---|---|
| addStudent / addCourse | 检查 ID 唯一及实体验证；仅合法时构造并加入，失败 false |
| updateStudentName / updateCourseName / updateCourseCredits / updateCourseWeights | 查找对象，调用其更新方法；找不到或非法 false |
| deleteStudent / deleteCourse | 先检查存在；删除所有相关成绩再删除对应实体；不存在 false，无关数据不动 |
| findStudent / findCourse / findGradeRecord | 找到返回非拥有只读指针；未找到 nullptr |
| countStudentRecords / countCourseRecords | 返回关联记录数量；不存在或无记录为 0，调用方用 find 区分 |
| addGradeRecord | 两个 ID 必须存在、联合键不存在、分项合法；否则 false |
| updateGradeRecord | 已有联合键且合法才调用 updateScores；否则 false |
| deleteGradeRecord | 仅删除精确联合键；不存在 false |
| getRecordsByStudent / getRecordsByCourse | 返回记录副本 vector；无匹配为空 vector，调用方可先 find 区分对象不存在 |
| calculateStudentAverage / calculateCourseAverage | 调用当前 Course 与 GradeRecord 计算；无对象或无记录 false 且 result 不变；成功写 result 并 true |
| getStudents / getCourses / getGradeRecords | 内部集合 const&，只读短期借用，供列表、保存和测试 |

业务方法不得 cin/cout/cerr，不依赖 Menu/Persistence，不处理用户确认；调用对象自己的验证/更新，不复制业务规则。普通失败前验证全部条件，返回 false 保持原状态。内部需要修改时使用私有查找或循环，不对只读指针 const_cast。简单 for 循环足够，删除时避免迭代器失效（可用理解得了的 erase 循环或 erase-remove）。统计若发现不一致不得悄悄忽略孤立记录。普通非法操作应可恢复；内存耗尽等灾难性系统异常不承诺完整事务恢复。

## 04 C3 公共骨架、程序集成与 Git

| ID | 任务 | 验收 |
|---|---|---|
| C3.1 | D0 核对与接收交接 | B 建设六个 .h、目录、build.bat、.gitignore、README 占位、规范；C 核对并参与共同验收，不重复建设，不写假业务实现 |
| C3.2 | 私有 GitHub 交接与后续维护 | B 建仓与分支，C 确认具有后续管理所需权限并接收维护责任；main、feature/member-a/b/c；从同一 main 开始，轻量 PR；不强推 |
| C3.3 | 冻结公共接口 | 修改签名或行为需协商并同步规范；C 不能擅自改别人接口 |
| C3.4 | D2 依赖合并 | A Student/Course → B GradeRecord → C GradeManager，三人并行编写 |
| C3.5 | D3 main.cpp | 创建空 manager，dataDirectory="data"，Menu::run；正常 return 0；加载/退出在 B Menu |
| C3.6 | build.bat（D0 由 B 创建，C 后续维护） | Windows g++ C++11、-Wall -Wextra -pedantic；正确传递失败码 |
| C3.7 | run_tests.bat | 分别编译/运行三个测试，失败停止/非零；不运行旧 exe；不将手动 CLI 当自动 PASS |
| C3.8 | .gitignore（D0 由 B 创建，C 后续维护） | 忽略 exe/o/obj/tmp/bak/tests/output/.vscode/data/gradesystem.txt；保留 data/.gitkeep、demo 样例 |
| C3.9 | 集成与缺陷协调 | 各 owner 修本模块，记录真实依赖和未执行测试；最终 Windows 验收 |

主程序标准命令：

```bat
g++ -std=c++11 -Wall -Wextra -pedantic Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp Menu.cpp main.cpp -o GradeRecords.exe
```

启动/退出逻辑由 B；C 不重复编写加载，保持 main 简洁。必要时 main 捕获意外 std::exception 并输出致命诊断；普通输入和文件失败不能导致程序崩溃。每个测试拥有独立 main，链接依赖按实际代码核对；避免包含 .cpp、重复 main、缺少定义等链接错误。

## 05 C4 测试清单（全部 NOT RUN）

| ID | 测试 | 预期结果 |
|---|---|---|
| TC01 | 添加学生及课程；管理层调用实体更新 | 成功；对象可查询；非法修改失败不变 |
| TC02 | 重复学号、重复课程号 | false；集合不变 |
| TC03 | 查询不存在学生/课程/记录 | nullptr；计数 0、查询空集合 |
| TC04 | 不存在学生时录入 | false，无孤立记录 |
| TC05 | 不存在课程时录入 | false，无孤立记录 |
| TC06 | 重复联合键添加 | false，不覆盖 |
| TC07 | 修改已有记录 | 合法成功，非法拒绝且旧值不变 |
| TC08 | 修改/删除不存在记录、实体 | false；状态不变 |
| TC09 | 按学生查询；修改返回副本 | 正确匹配，副本修改不影响系统 |
| TC10 | 按课程查询 | 正确匹配 |
| TC11 | 学生学分加权平均；修改学分 | 公式正确，重新查询即更新 |
| TC12 | 课程算术平均；修改权重 | 公式正确，重新查询即更新 |
| TC13 | 无成绩/对象不存在时统计；实际 0 分 | false 且输出参数不变；真实 0 返回 true |
| TC14 | 删除学生和删除课程两个方向 | 删除关联成绩，不删除对方实体和无关记录 |
| TC15 | 删除单条记录及级联删除后统计 | 无孤立记录，统计实时反映剩余数据 |

C 主导系统测试：

| ID | 测试 | 预期结果 |
|---|---|---|
| TI01 | 从空系统创建学生、课程、成绩并列表/查询 | 真实完整工作流，数量/字段正确 |
| TI02 | 正常及非法录入、修改 | 拒绝无效值，原状态不变 |
| TI03 | 权重与学分变更 | 对照 04 §7.4 的预期值独立重算，无刷新菜单 |
| TI04 | 取消删除、确认删除单记录/学生/课程 | 一致性、无关数据不变 |
| TI05 | 保存、退出、重启、自动加载 | 原始数据与当前计算结果均恢复 |
| TI06 | 加载坏文件（包括原系统非空） | 原内存及 dirty 状态不变；文件不被加载动作修改 |
| TI07 | 未保存退出、加载及启动失败覆盖保护 | 确认矩阵有效；取消/失败不丢数据 |
| TI08 | Windows g++ C++11 离线从干净提交包构建 | 无项目自身警告；可运行；测试可复现 |

统一样例与数学预期见 04 §4.3 和 §7.4；每场景恢复初态。特别注意两个方向的级联、删除单条记录、学分修改、空平均/真实 0、查询副本、非法修改、取消、保存重启及坏文件。三人均参与系统测试；不能只依赖 AI 自称测试通过。测试目录隔离；C 自己测试实际 manager 逻辑；A/B 交付依赖未完成时可先编译源文件并标 BLOCKED。

### 独立测试命令（根目录）

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_C.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp -o test_C.exe
```

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_A.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp -o test_A.exe
```

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_B.cpp Student.cpp Course.cpp GradeRecord.cpp -o test_B.exe
```

运行各 exe（PowerShell `./test_C.exe` 等）。若 B 自动测试实际调用 Menu，增加 GradeManager/Persistence/Menu 链接依赖；TB10–12 另用完整 CLI 实测。测试不定义 NDEBUG。记录 Windows g++ 版本、命令、结果、失败修复与证据；交 B 汇总。正式程序无项目自身编译警告。

## 06 C5 集成验收、协作支持和打包

| 任务 | 完成标准 |
|---|---|
| README 协作 | A 主责；C 提供实际构建、运行、测试命令及 g++ 版本、集成说明，复核可复现性，不承担全文编写 |
| 演示脚本协作 | B 主责；C 核对业务统计、级联删除、集成流程并参加排练 |
| 最终提交 | 源码与头文件、data 初始文件、README、类图、测试结果、AI/来源记录、PPT；个人一页单独；补充脚本、测试源码与 demo |
| 最终验收 | 干净 Windows g++ C++11 离线构建运行；无关键 FAIL/BLOCKED；三人各自可解释核心代码与贡献 |

内部 00–04 规范不等于老师要求的正式提交包；C 核对所有课程交付，A/B 提供真实产出，不能把测试预期当实际结果。日期和个人提交形式待 TA。课程 4–6 user operations 的含义仍需核实，若不允许扩展则共同调整。

## 07 课堂知识与答辩

| 课堂知识 | 实际代码与自测问题 |
|---|---|
| L08 参数与返回 | 为什么统计用 bool + double& 而不是返回 0？临时指针为何要判 nullptr？ |
| L08 声明/定义 | 编译错误与链接错误有什么区别？多个 main 为什么冲突？ |
| L11 const | 为什么 find/Getter/统计用 const？为何不直接开放 vector？ |
| L12 所有权与生命周期 | 谁拥有 Student/Course？vector 扩容或删除后指针为什么可能失效？为什么不用继承？ |
| L13 类模板 | vector<Student> 与 vector<Course> 如何由模板生成类型？ |
| L14 assert/异常 | 如何验证错误操作前后状态不变？正常拒绝与异常有什么区别？ |
| 业务协作 | 级联删除为何必要？修改权重/学分如何让统计自然更新？ |

至少一次不看源码回答，独立手写级联或统计伪代码，能修改一个简单业务规则，追踪 A/B/C 跨模块调用。建议现场 C 介绍项目、业务统计、集成和结论。个人一页包含本人实现部分手写伪代码与组员互评；如实披露 AI 帮助和验证。

## 共同执行规则

README.md 由 A 主责，demo/DemoScript.md 由 B 主责；C 提供构建/测试和集成信息，仍主导验收打包。三人复核，不重复撰写。

- C++11 / Windows g++ (MinGW-w64) / 离线 CLI / 虚构数据 / 无第三方库；从项目根目录编译运行。英文界面与代码命名，注释和 README 英文为主。
- D0 责任调整已获三人确认；经单独授权启动后，由 B 主导一次性公共骨架建设（含六个 .h、目录、build.bat、.gitignore、README 占位、规范、私有仓库与分支）；A/C 共同核对，三人验收同一 main 基准后交接 C（确认 C 具有后续仓库管理所需权限）。仅 D0 期间 B 获得必要公共文件创建权限；交接后恢复原文件归属，C 负责后续仓库、脚本维护和集成。当前是文档交付，不是实施授权。
- AI 开发输入：老师 Final Project PDF、04 公共规范、00 全组分工、本人任务 MD、冻结头文件与最新代码；相关 Lecture PDF 用作课程参考。AI 只写本人负责文件（B 经单独授权的 D0 公共骨架创建为唯一临时例外，交接后终止）；可以阅读、调用和测试其他模块，发现冲突先报告。公共签名/行为、范围及重要设计变更须协商；不重复实现其他模块，不引入额外类或高版本语法。
- 按模块先说明短方案，再实现、编译、真实测试、修复、解释代码、记录交接。不能将未执行/缺依赖测试写为 PASS。可用独立测试临时模拟，不能当正式功能提交。代码优先清晰普通循环和函数，适度 const/static/引用/异常，不强制继承、模板或运算符重载。
- 采用 .h 声明、.cpp 实现、main 入口、Include Guards；头文件无 using namespace std；构造函数建立合法状态，私有字段受控更新。用 cout 输出正常信息、cerr 输出错误；业务模块不直接交互；测试用 assert 和 try-catch，普通错误用返回值而非 abort。
- 每位成员提供 AI 使用记录（工具/人员、任务/文件、帮助、自身贡献、验证、外部来源）；未使用 AI 也明确声明。自己验证、理解与独立写伪代码，不能把纯阅读 AI 代码当独立编写。
