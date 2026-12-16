# 成员 A | 基础对象与数据持久化

版本：v1.2-D0 · 2026-12-16 · Grade Records Management System

**D0 责任调整：三人已确认（2026-12-16）。** D0 一次性实施责任由 C 转给 B；三人共同验收后交接 C，B 的临时公共骨架创建权限终止。启动 D0 仍需单独授权。其他 V1.2 技术决策、文件归属及后续分工不变。

**状态：P0 共 55 项已确认，尚未授权工程实施。** 本文取代 v1.2、v1.2-D0-r1、v1.1、v1.0 及 v0.1；所有测试尚未执行。v1.1 已调整文档责任：A 主责 README，B 主责演示脚本，C 提供构建/测试信息并保留集成与打包。v1.2 修正任务编号与保存/加载、菜单边界歧义，不改变既定功能和接口。公共技术契约以 `04_Common_Development_Specification.md` 为准。六个一级模块下的实际子操作数量待 TA 核实；课程具体截止时间和个人材料形式未明确。
## 01 任务概要与文件权限

**角色：Entity & Persistence Developer。** 核心不是只写 Getter，而是构造合法对象、维护课程与学生状态、保证数据保存/恢复一致性。A 实现两个核心类；文件读写采用普通 namespace 函数，不增加 FileManager 类。

| 工作包 | 文件 | 主要产出 |
|---|---|---|
| A1 | Student.h/.cpp | ID、姓名、构造、改名、验证 |
| A2 | Course.h/.cpp | 学分、权重、构造、名称与属性更新 |
| A3 | Persistence.h/.cpp | 完整单文件、保护式保存、严格加载 |
| A4 | tests/test_A.cpp | TA01–TA12 实际测试 |
| A5 | demo/sample_gradesystem.txt、提交 data/gradesystem.txt、docs/ClassDiagram.pdf、README.md | 样例、类图及 README |

除自己的文件，不修改 B/C 的代码；B 主导 D0 统一头文件，A 核对 Student/Course/Persistence，参与验收后从统一 main 基准开展 A1–A5。向 C 提交真实测试与问题；向 B 提交报告记录。共同准备 PPT、AI 使用记录及个人一页材料。

## 02 A1 Student — 具体开发细则

| ID | 任务 | 完成标准 |
|---|---|---|
| A1.1 | 私有 studentId/name，构造函数成员初始化列表 | ID 保留前导零，不可通过公开接口修改 |
| A1.2 | 构造函数调用静态合法性验证 | 非法抛 std::invalid_argument |
| A1.3 | const Getter | 返回 const string&，只读 |
| A1.4 | static isValidId/isValidName | ID 非空、ASCII 字母数字下划线连字符；名称去首尾空白后非空，禁止管道符/控制字符 |
| A1.5 | updateName | 验证后更新；非法 false、旧姓名不变 |

不检查重复学号（C 负责），不持有成绩列表，不计算平均分。ID 私有、无 setter，不用 const 数据成员阻碍 vector 的赋值/删除。

### 冻结接口 Student.h

```cpp
class Student {
private:
    std::string studentId;
    std::string name;
public:
    Student(const std::string& studentId,
            const std::string& name);
    const std::string& getId() const;
    const std::string& getName() const;
    bool updateName(const std::string& newName);
    static bool isValidId(const std::string& id);
    static bool isValidName(const std::string& name);
};
```

ID 非空，仅 ASCII 字母、数字、下划线、连字符；保留前导零，按完整字符串精确比较。姓名去除首尾空白后非空，允许内部空格；禁止 `|`、换行、回车及控制字符（存储格式补充约束，课程名同理）。构造和更新使用同一验证规则；无默认构造合法空对象，非法构造抛 invalid_argument。合法更新返回 true，非法 false 且旧值不变。ID 重复只由管理类判断。

## 03 A2 Course — 具体开发细则

| ID | 任务 | 完成标准 |
|---|---|---|
| A2.1 | 定义私有 ID、名称、学分、三项权重 | 构造后合法，ID 不提供修改接口 |
| A2.2 | 构造函数/静态验证 | 任一参数非法抛 invalid_argument |
| A2.3 | 提供 const Getter | B/C 使用真实权重及学分 |
| A2.4 | updateName/updateCredits | 学分 isfinite 且 >0；拒绝时旧值不动 |
| A2.5 | areValidWeights | 三项各 isfinite、[0,1]，和与 1 差 <=1e-6 |
| A2.6 | updateWeights 三项整体更新 | 先全部验证，成功才修改；不逐项 setter |
| A2.7 | 构造及修改一致性测试 | 改权重 20/30/50→30/30/40 后 B 自动算新总评 |

权重内部小数 0–1，B 的 CLI 将百分数转换。Course 不持有成绩记录，不计算课程均分，不负责 ID 唯一性。没有独立删除学分功能。

### 冻结接口 Course.h

```cpp
class Course {
private:
    std::string courseId;
    std::string courseName;
    double credits;
    double homeworkWeight;
    double midtermWeight;
    double finalWeight;
public:
    Course(const std::string& courseId,
           const std::string& courseName,
           double credits, double homeworkWeight,
           double midtermWeight, double finalWeight);
    const std::string& getId() const;
    const std::string& getName() const;
    double getCredits() const;
    double getHomeworkWeight() const;
    double getMidtermWeight() const;
    double getFinalWeight() const;
    bool updateName(const std::string& newName);
    bool updateCredits(double newCredits);
    bool updateWeights(double homework, double midterm,
                       double finalExam);
    static bool isValidId(const std::string& id);
    static bool isValidName(const std::string& name);
    static bool isValidCredits(double credits);
    static bool areValidWeights(double homework, double midterm,
                                double finalExam);
};
```

课程 ID、名称规则同 Student；credits > 0 且 isfinite；三个权重各自 isfinite、0–1，`std::abs(h+m+f-1.0) <= 1e-6`。先验证完整参数再统一更新，不能逐个 setter 造成非法中间状态。构造非法抛异常，更新非法 false，不改变状态。无分项权重 setter。

## 04 A3 Persistence — 具体开发细则

| ID | 任务 | 验收 |
|---|---|---|
| A3.1 | 采用统一 V1 单文件格式 | `data/gradesystem.txt`，不再用三个文件 |
| A3.2 | 获取三组只读集合 | getStudents/getCourses/getGradeRecords；不能修改 private vector |
| A3.3 | 写入版本、区段、字段、END | 2/6/5 字段，保留原始分项、完整 double 精度 |
| A3.4 | 写入 tmp 并检查流 | 写入/关闭失败返回 false，旧文件不动 |
| A3.5 | 正式文件→bak→tmp 替换 | 不覆盖遗留 bak；失败恢复或保留备份；成功清理，异常见 04 §4.4 |
| A3.6 | 读取并严格解析 | CRLF/LF、完整数字、字段数、区段顺序、END；不静默修复 |
| A3.7 | 使用临时 GradeManager | 依 Student→Course→Record add 接口验证，完整成功才移动替换 |
| A3.8 | 失败处理与测试 | 不存在/坏文件/重复/孤立/非法数值均 false 且原内存不变；空系统合法 |
| A3.9 | 标准样例与恢复说明 | 样例依 04 §4.3；将遗留备份处置规则写入本人负责的 README |

### 冻结接口 Persistence.h

```cpp
namespace Persistence {
    bool saveData(const GradeManager& manager,
                  const std::string& directory);
    bool loadData(GradeManager& manager,
                  const std::string& directory);
}
```

依赖 C 的 GradeManager（准确签名见 04 §3.5）和 B 的 GradeRecord：读取三个 const vector，使用 Getter 序列化；加载通过 addStudent、addCourse、addGradeRecord。临时 manager 完整验证后 `manager = std::move(temporaryManager)`，不绕过封装，不做合并导入，不修改 C 公共接口。任何普通失败返回 false；不 cin/cout/cerr、不做确认、不缓存总评、不负责 Dirty Flag。B 负责用户提示。保留失败情况下唯一可能恢复的文件。

### 数据文件格式（标准样例）

```text
GRADE_RECORDS_V1

[STUDENTS]
S001|Alice
S002|Bob
S003|Charlie

[COURSES]
CS101|C++ Programming|3|0.2|0.3|0.5
MA101|Discrete Mathematics|4|0.1|0.4|0.5
EN101|Academic English|2|0.3|0.3|0.4

[GRADE_RECORDS]
S001|CS101|90|80|95
S001|MA101|85|90|92
S002|CS101|75|82|88
S002|EN101|80|85|90

[END]
```

字段顺序：Student `studentId|name`；Course `courseId|courseName|credits|homeworkWeight|midtermWeight|finalWeight`；GradeRecord `studentId|courseId|homeworkScore|midtermScore|finalScore`。字段数量分别 2、6、5。头、三个区段、结束标识按上述顺序各出现一次；允许空行、允许区段无记录；完全空白文件非法；结束后不得有非空额外内容。读写兼容 Windows CRLF 与 LF；解析完整字段，不能接受 90abc；空字段、非法数值、NaN/Inf 拒绝。按统一小数点解析、保存，建议 classic locale；数值保存用 `std::setprecision(std::numeric_limits<double>::max_digits10)`，不使用固定两位小数。姓名与课程名禁止分隔符、换行及控制字符，无引号转义机制；正式测试英文虚构数据。不得写入派生总评、平均成绩、Dirty Flag。

### 保存与加载契约

1. 确认不存在未解决的 `gradesystem.bak`；若状态不明或存在，停止保存并保留文件，不覆盖唯一可能有效的旧数据。检查路径错误，不能把不可访问简单当作不存在。
2. 将全部数据写至 `gradesystem.tmp`，检查打开、写入、flush/close 状态；失败返回 false，旧正式文件不动。
3. 若有正式文件，先将其重命名为 `gradesystem.bak`；失败立即停止。
4. 将 `.tmp` 重命名为正式 `.txt`。失败时尝试恢复 `.bak`；恢复失败保留 `.bak`，不得继续删除；返回 false。
5. 新正式文件成功提交后尝试清理本次产生的 `.bak`。无论清理成功或失败，`saveData()` 均返回 true；失败时保留 `.bak`，不得回滚已提交的新文件。正式文件未成功提交才返回 false。保存前发现遗留 `.bak` 或无法确认其不存在，返回 false 且保全文件。Persistence 不直接输出；Menu 依据 bool 报告提交结果，失败时通用提示检查目录/权限及遗留备份，README 说明人工恢复。无需新增返回类型或文件检测接口；不能声称已区分备份清理失败。

使用 C++11 可用文件操作（例如 `<cstdio>` rename/remove、必要的错误码检查）；Windows 不假定 rename 能覆盖已有目标。测试失败路径。仅面向单进程正常 I/O 失败，非数据库级原子性，不保证崩溃/断电恢复。遗留 tmp/bak 不自动当作正式数据加载，不自动删除可能唯一可恢复的备份。

### P0-4.5 加载流程（A）

读取正式文件到临时 GradeManager；按 Student → Course → GradeRecord 顺序，用 addStudent/addCourse/addGradeRecord 验证及构造。任何解析、格式、业务失败或 I/O 错误返回 false，正式 manager 保持完整原状态。完整读到 END 并确认没有额外非空内容后，才整体替换。用值语义的移动赋值（如 `manager = std::move(temporaryManager)`，包含 `<utility>`）落实整体提交，避免逐条覆盖；C 应保持管理类及元素可赋值/移动。不是合并导入。加载成功后旧指针/引用失效。

### P0-4.6 异常矩阵

| 失败场景 | 期望 |
|---|---|
| 文件不存在、打不开、读失败 | false，内存不变 |
| 版本不符、区段缺失/重复/错序、无 END、额外内容 | false，内存不变 |
| 字段数错误、非法字符/数值、非法权重/学分/成绩 | false，内存不变 |
| 重复 ID、重复联合键、孤立记录 | false，内存不变 |
| 合法空系统 | true，完整替换为空系统 |
| 保存异常 | false（提交前失败），尽可能保留旧正式文件或备份 |

不得跳过坏行、自动修复、部分加载。第一次运行无数据是正常情况；Menu 统一处理 loadData 的 bool。

## 05 A4 测试清单（全部 NOT RUN）

| ID | 测试 | 预期结果 |
|---|---|---|
| TA01 | 合法 Student 构造；前导零 ID、带内部空格姓名 | 属性正确、ID 无损 |
| TA02 | 空/非法 ID、空白姓名、分隔符或控制字符 | invalid_argument；不产生非法对象 |
| TA03 | 合法学生改名 | true；ID 不变 |
| TA04 | 非法姓名修改 | false；旧姓名不变 |
| TA05 | 合法 Course 构造、合法课程改名 | 学分、名称、三权重正确 |
| TA06 | 非法学分（0、负、NaN/Inf）、非法初始权重；非法课程名/ID | 构造抛异常或修改 false；旧状态不变 |
| TA07 | 修改合法学分 | true；新学分正确 |
| TA08 | 合法权重整体修改，包括 0/1 边界 | true；三个权重正确 |
| TA09 | 权重不合计为 1、负值、超 1、NaN/Inf | false；三权重均保持旧值 |
| TA10 | 保存及重新加载；合法空系统；带小数数值往返 | 三类数据完整恢复，精度保留，加载是替换不是合并 |
| TA11 | 非法文件：缺失/不可读、错误版本、区段缺失/重复/错序、字段数错误（包括末尾分隔符及空字段）、90abc、NaN/Inf、重复 ID/联合键、孤立记录、非法权重/成绩、无 END、尾部垃圾 | false；完整原 manager 不变；不跳坏行 |
| TA12 | 写入/替换失败、遗留 bak、恢复失败、提交成功但 bak 清理失败 | 提交前失败返回 false 并尽可能保留旧文件；提交后清理失败返回 true，保留新正式文件与 bak；不覆盖遗留 bak；难以触发的路径说明验证限制 |

TA11 必须分别在合法文件的 STUDENTS 区段替换一行为 `S001|Alice|`、`S001||Alice`、`S001|`，每次重新初始化原 manager，验证加载 false 且完整状态不变。分割须保留尾部空字段（或显式拒绝末尾分隔符），不能依赖 getline 恰好返回全部字段。

编译完整 A 测试（依赖 A/B/C 已交付；根目录）：

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_A.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp -o test_A.exe
```

运行 test_A.exe（PowerShell `./test_A.exe`）。D1 可先独立测试 Student/Course；未到位的真实依赖标 BLOCKED。测试目录与 data 隔离；不在正式样例制造坏文件；测试构造异常用 try-catch，浮点用容差，非法更新检验所有旧值；真实执行并把结果交 B。无法在当前环境安全触发 I/O 失败的情况说明限制，不标 PASS。最终 Windows 验收不可用 Linux 替代。

## 06 A5 文档、交接与答辩

| 交付 | 具体要求 |
|---|---|
| ClassDiagram.pdf | 四个核心类、属性/主要方法、GradeManager 按值拥有三个 vector；GradeRecord 通过 ID 关联，calculateGrade 依赖 Course；不虚构继承 |
| sample_gradesystem.txt | 完整标准虚构样例，独立副本；正式包另放 data/gradesystem.txt |
| README.md | A 主责英文文档：Overview、Features、Requirements、Structure、Build/Run、Data Format、Testing、Team Contributions、Limitations、References；C 提供实际编译/运行/测试命令、g++ 版本及集成信息，B 提供 CLI 说明；说明根目录、样例恢复、遗留备份人工处理及 AI 记录入口；三人复核 |
| 测试记录 | 初态、输入、预期、实际、状态、证据，交 B 汇总 |
| PR 交接 | A1/A2 优先交付；A3 等核心 manager 真实依赖；记录文件、依赖、命令与已知问题 |
| 个人一页 | 本人手写伪代码（权重整体更新、加载等真实负责部分）与互评；AI 帮助如实记录 |

| 课堂知识 | 实际代码与自测问题 |
|---|---|
| L08 声明/定义、引用 | 为什么 .h/.cpp 分开？为何只读 manager 用 const&？ |
| L11 static/const/this | 为什么验证函数不用对象即可调用？Getter const 的作用？ |
| L12 访问控制/初始化 | 为什么私有 ID 无 setter？为什么不需要手动析构？ |
| L13 vector 模板 | 为什么临时 manager 的对象集合可以整体移动替换？ |
| L14 异常/断言 | 非法构造为什么 throw、正常修改为何 false？为何 assert 只用于测试/调试？ |
| 数据完整性 | 为什么权重一起修改？为什么加载先用临时对象？tmp/bak 失败怎么保护旧数据？ |

至少一次不看源代码回答问题；独立手写一个核心函数伪代码，能修改简单验证规则并预测结果，解释一次 B/C 调用 A 的完整流程。建议现场 A 介绍类设计与保存重启恢复。不要背诵 AI 文案代替理解。

## 共同执行规则

README.md 由 A 主责，demo/DemoScript.md 由 B 主责；C 提供构建/测试和集成信息，仍主导验收打包。三人复核，不重复撰写。

- C++11 / Windows g++ (MinGW-w64) / 离线 CLI / 虚构数据 / 无第三方库；从项目根目录编译运行。英文界面与代码命名，注释和 README 英文为主。
- D0 责任调整已获三人确认；经单独授权启动后，由 B 主导一次性公共骨架建设（含六个 .h、目录、build.bat、.gitignore、README 占位、规范、私有仓库与分支）；A/C 共同核对，三人验收同一 main 基准后交接 C（确认 C 具有后续仓库管理所需权限）。仅 D0 期间 B 获得必要公共文件创建权限；交接后恢复原文件归属，C 负责后续仓库、脚本维护和集成。当前是文档交付，不是实施授权。
- AI 开发输入：老师 Final Project PDF、04 公共规范、00 全组分工、本人任务 MD、冻结头文件与最新代码；相关 Lecture PDF 用作课程参考。AI 只写本人负责文件（B 经单独授权的 D0 公共骨架创建为唯一临时例外，交接后终止）；可以阅读、调用和测试其他模块，发现冲突先报告。公共签名/行为、范围及重要设计变更须协商；不重复实现其他模块，不引入额外类或高版本语法。
- 按模块先说明短方案，再实现、编译、真实测试、修复、解释代码、记录交接。不能将未执行/缺依赖测试写为 PASS。可用独立测试临时模拟，不能当正式功能提交。代码优先清晰普通循环和函数，适度 const/static/引用/异常，不强制继承、模板或运算符重载。
- 采用 .h 声明、.cpp 实现、main 入口、Include Guards；头文件无 using namespace std；构造函数建立合法状态，私有字段受控更新。用 cout 输出正常信息、cerr 输出错误；业务模块不直接交互；测试用 assert 和 try-catch，普通错误用返回值而非 abort。
- 每位成员提供 AI 使用记录（工具/人员、任务/文件、帮助、自身贡献、验证、外部来源）；未使用 AI 也明确声明。自己验证、理解与独立写伪代码，不能把纯阅读 AI 代码当独立编写。
