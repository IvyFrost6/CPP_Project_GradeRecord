# 公共开发规范 | Common Development Specification

版本：v1.2-D0 · 2026-12-16 · Grade Records Management System

**D0 责任调整：三人已确认（2026-12-16）。** D0 一次性实施责任由 C 转给 B；三人共同验收后交接 C，B 的临时公共骨架创建权限终止。启动 D0 仍需单独授权。其他 V1.2 技术决策、文件归属及后续分工不变。

**状态：P0-1 至 P0-7 共 55 项决策已确认；文档定稿。尚未授权开始工程实施。** 本文件取代 v1.2、v1.2-D0-r1、v1.1、v1.0 及 v0.1 的所有旧版规范；配套 00–03 分工文档与本规范同版。它是三个成员及其 AI 的行为契约，不是已经实现的代码。所有测试尚未运行。

## 阅读入口与优先级

- AI：先读本文件的约束、自己模块接口、数据规则与验收，再读 00 团队分工和自己的 01/02/03 文档。检查实际仓库与冻结头文件；不要从旧聊天或 v0.1 恢复已废弃方案。
- 课程硬性要求优先；已确认的规范定义行为，冻结的头文件定义签名，个人文档定义文件归属。若冲突或有遗漏，报告并协商，不能自行改变接口、扩展功能或替他人改代码。
- 本文的细化实现约定只落实既有决策；涉及范围、接口或重要策略的变化仍需三人批准。D0 公共骨架及后续实现须另获启动授权。

## 0. 课程约束与决策账本

来源：教师《C++ Final Project — Project requirements and grading》（2026-12-06），第 2–11 页。Windows g++、C++11、离线运行、2–3 人、虚构数据、4–6 个用户操作、至少两个协作类、每人实现行为或交互、至少五项测试、10–15 分钟展示。CLI 可获满分；继承仅在合适时采用。小组 60 分：功能 20、OOP 20、测试及可复现 20；个人 40 分：现场演示 10、课堂提问 10、个人贡献与互评 20。AI 辅助允许，但须注明来源、工具/人员、帮助、本人工作及验证；未用 AI 也须声明。第 11 页评分等级：Fully achieved（90–100%）强调独立完成、解释结果并检查边界；Achieved（60–89%）完成主要逻辑但有小缺漏；Partly achieved（30–59%）有可验证进展或在指导下完成；Not yet achieved（0–29%）理解或进展有限。正确推理与有价值的测试即使存在语法错误也可能获部分分；不承诺使用某技术即可高分。

| 阶段 | 已确认数量 | 决策范围 |
|---|---:|---|
| P0-1 | 7 | 场景、功能、计算、修改/删除、边界 |
| P0-2 | 7 | 四类、职责、关联、所有权、封装 |
| P0-3 | 8 | 类型、六个模块接口、失败及生命周期 |
| P0-4 | 7 | 单文件、保存保护、整体加载 |
| P0-5 | 8 | CLI、确认、输入、保存状态、演示 |
| P0-6 | 9 | 环境、文件、Git、并行、AI、课堂对齐 |
| P0-7 | 9 | 测试、保护、材料、答辩 |
| 合计 | 55 | 全部确认（课程外部限制待核实） |

**外部待确认**：六个一级模块下有多个实际子操作，不能宣称已满足老师的 4–6 user operations 限制；向 TA 核实，若不允许，三人共同缩减范围并修订规范。实际截止日期、展示日期、问答是否计入展示时间及个人一页材料提交格式未在 PPT 明确。不要套用其他课程项目的日期、C++17 或 Linux 规范。

## 1. P0-1 功能与业务规则

### P0-1.1 使用场景

教师/教务人员管理多学生、多课程、成绩。无登录或权限区分；所有数据虚构。

### P0-1.2 六个一级模块（修订版）

| 编号 | 一级菜单 | 二级操作 |
|---|---|---|
| F1 | Manage Students | Add / Edit Student Name / Delete / List All Students |
| F2 | Manage Courses | Add / Edit Course Name / Edit Course Credits / Edit Grading Weights / Delete / List All Courses |
| F3 | Manage Grade Records | Record / Update Grade；Delete Grade Record |
| F4 | Search Grades | Search by Student；Search by Course |
| F5 | Calculate Statistics | Student Weighted Average；Course Average |
| F6 | Save / Load Data | Save Data；Load Data |

主菜单 1–6；0 Exit。二级菜单按表中顺序编号，0 Back。实际子操作数量的课程合规性待 TA 核实。

### P0-1.3 成绩与权重

每门课程固定三个项目：Homework、Midterm、Final Exam；每项成绩为有限 double，范围 [0,100]。每门课程独立设置三个有限权重，内部为 [0,1]，权重和与 1 的绝对差不超过 1e-6。CLI 输入百分数，除以 100 后传给核心接口。总评 G = H*wH + M*wM + F*wF。权重修改影响该课程所有记录，原始成绩不变。

### P0-1.4 统计

学生平均 = Σ(总评 × 学分) / Σ学分，仅包括该生已有成绩的课程；课程平均 = 该课程已录入总评的算术平均。学分为有限正数。无记录或对象不存在返回失败，不输出虚假 0；真实 0 分应正常返回。用完整 double 精度计算，展示两位小数，不提前舍入。对极端数值应避免输出非有限结果；普通课程学分数据不需要复杂数值算法。若统计中间值或最终值非有限，返回 false 且 result 不变；不产生虚假统计。

### P0-1.5 唯一性及更新

学生 ID、课程 ID 各自唯一；(studentId, courseId) 联合唯一。添加已有记录不能自动覆盖；菜单先查找并展示已有分项，询问是否更新；确认后提交全部三个新成绩。修改不存在记录失败；三项必须全部合法才更新，任何非法参数、取消操作均不改变原状态。

### P0-1.6A/B/C/D 修改、删除、自动刷新（已替代原不可修改方案）

| 对象 | 允许修改 | 删除行为 |
|---|---|---|
| Student | 姓名；ID 不可编辑 | 确认后删除学生与全部关联成绩 |
| Course | 名称、学分、三个权重整体修改；ID 不可编辑 | 确认后删除课程与全部关联成绩 |
| GradeRecord | 三个原始分项整体修改；关联 ID 不可编辑 | 确认后删除指定记录 |

删除前展示对象及关联成绩数量；取消、找不到对象、非法操作时不改变系统。删除学生不删除课程；删除课程不删除学生；无关成绩保持不变。删除成绩不删除其学生或课程。学分不是独立实体，不提供删除学分操作；修改为合法正学分即可。GradeRecord 不存总评，GradeManager 不存平均值，不新增 Refresh 菜单；查询和统计时按当前课程规则即时计算。保存文件也只保存原始数据。

### P0-1.7 范围排除

不实现 GUI、登录、角色权限、网络、数据库、云同步、GPA、排名、图表、Excel 导入导出、学期、选课、成绩修改历史、复杂备份与自定义评分项目。无第三方依赖；不扩展六个一级模块。

## 2. P0-2 类设计与所有权

| 决策 | 类/模块 | 负责人 | 职责与边界 |
|---|---|---|---|
| P0-2.1 | 四个核心类 | ABC | Student、Course、GradeRecord、GradeManager；Persistence/Menu 为普通命名空间函数，main 为入口 |
| P0-2.2 | Student | A | 私有 ID、姓名；验证、构造、改名；不存成绩集合、不查重复 |
| P0-2.3 | Course | A | 私有 ID、课程名、学分、三个权重；构造/验证/属性更新；权重整体更新，不存名单或成绩 |
| P0-2.4 | GradeRecord | B | 私有两个 ID、三个原始成绩；验证、更新、与当前 Course 协作计算；不存对象副本或长期指针 |
| P0-2.5 | GradeManager | C | 三个 vector；对象增改删、唯一性、引用完整性、查询、统计及受控数据访问 |
| P0-2.6 | 值语义 | C 主责 | main 局部 manager 拥有容器，容器拥有对象，自动管理生命周期；临时引用不转移所有权 |
| P0-2.7 | 封装 | ABC | 属性 private；无继承需求，不强加虚函数、友元、运算符重载、自定义模板或 new/delete |

依赖图（箭头表示调用/依赖，不表示所有权）：

```text
main (C) --> Menu (B) --> Persistence (A)
                 |              |
                 +------> GradeManager (C)
                               |
                +--------------+--------------+
                v              v              v
            Student (A)    Course (A)   GradeRecord (B)
                ^              ^              |
                +--------------+--------------+
                    ID 验证 / 课程规则读取
```

GradeManager 按值持有三个 vector。添加、加载时构造对象；删除、替换、退出时容器管理销毁。vector 重新分配时元素地址可能变化。ID 的不可编辑性由无公开 ID setter、私有字段和受控操作保证，不把 ID 声明为 const 数据成员（否则 vector erase/赋值可能无法工作）。不自定义无意义析构、复制构造或赋值；string/vector 自己管理资源，保留正常值语义。

## 3. P0-3 公共接口（冻结依据）

### P0-3.1 基本约定

C++11；PascalCase 类名、camelCase 函数及变量；`std::string` ID/名称，`double` 学分、权重、成绩，`std::vector` 集合，`std::size_t` 计数。头文件独立可包含，Include Guards 使用非保留名称（如 `GRADE_RECORDS_STUDENT_H`），直接包含需要的标准头；项目头用双引号 include；头文件禁止 `using namespace std;`。每个 .cpp 包含自身 .h；不 include .cpp。只读方法 const，只读对象参数优先 const&。以下为完整公共类声明契约；头文件保护和 include 按实际依赖补齐，私有辅助函数允许协商补充。

### P0-3.2 Student.h（A）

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

### P0-3.3 Course.h（A）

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

### P0-3.4 GradeRecord.h（B）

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

### P0-3.5 GradeManager.h（C）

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

业务方法不得 cin/cout/cerr，不依赖 Menu/Persistence，不处理用户确认；调用对象自己的验证/更新，不复制业务规则。涉及传入的 ID/名称可能借用自内部元素时，先复制需跨容器修改使用的参数（尤其删除及级联），避免悬空引用。普通失败前验证全部条件，返回 false 保持原状态。内部需要修改时使用私有查找或循环，不对只读指针 const_cast。简单 for 循环足够，删除时避免迭代器失效（可用理解得了的 erase 循环或 erase-remove）。统计若发现不一致不得悄悄忽略孤立记录。普通非法操作应可恢复；内存耗尽等灾难性系统异常不承诺完整事务恢复。

### P0-3.6 错误契约

| 情况 | 契约 |
|---|---|
| Student/Course/GradeRecord 构造非法参数 | throw std::invalid_argument |
| GradeRecord 与错误 Course 计算 | throw std::invalid_argument |
| 常见业务失败/保存加载失败 | false；不把正常拒绝当程序崩溃 |
| 查询不到对象 | nullptr |
| 查询无记录 | 空 vector |
| 平均不可计算 | false，输出引用不变 |
| 自动测试与内部调试 | assert；不用于用户输入验证 |

调用方预先使用公开验证接口，管理类仍独立检查全部条件。文件加载时复用业务接口，捕获预期 invalid_argument 并返回 false。Menu 处理预期异常及提示，不编造失败原因；main 可作为意外 std::exception 的最终诊断边界，非正常退出返回非零。无需 ErrorCode 或自定义异常类。

### P0-3.7 临时引用与依赖

返回指针只供即时读取，不能 delete、长期保存或跨添加、删除、加载等修改继续使用；字符串 Getter 和集合 const& 同理。修改前先复制需继续使用的 ID/值，修改后重新查找。GradeRecord 通过 ID 关联，不存长期引用；Course 参数为临时 const&。基础类不依赖管理层；GradeManager 依赖实体与成绩；Persistence 依赖 GradeManager；Menu 依赖 GradeManager、Persistence；main 依赖 Menu 与 GradeManager。无循环 include 或链接依赖。

### P0-3.8 辅助模块及入口

```cpp
// Persistence.h (A)
namespace Persistence {
    bool saveData(const GradeManager& manager,
                  const std::string& directory);
    bool loadData(GradeManager& manager,
                  const std::string& directory);
}
// Menu.h (B)
namespace Menu {
    void run(GradeManager& manager,
             const std::string& dataDirectory);
}
```

main.cpp（C）创建空 GradeManager 局部对象，目录参数固定 `data`，调用 `Menu::run(manager, dataDirectory)`，正常返回 0。启动加载与退出确认由 Menu 负责；main 不重复实现。辅助函数尽量留在所属 .cpp 内，不新增公开接口。

## 4. P0-4 数据存储规范

### P0-4.1 / P0-4.2 技术与组织

纯文本，标准库 ifstream/ofstream/getline/stringstream；无 JSON 库、数据库、filesystem（C++17）。单一 `data/gradesystem.txt` 保存全部状态，替代 v0.1 三文件设计。目录由仓库/提交包预先提供，程序从根目录启动。

### P0-4.3 精确文件格式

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

字段顺序：Student `studentId|name`；Course `courseId|courseName|credits|homeworkWeight|midtermWeight|finalWeight`；GradeRecord `studentId|courseId|homeworkScore|midtermScore|finalScore`。字段数量分别 2、6、5；拒绝末尾分隔符与空字段。头、三个区段、结束标识按上述顺序各出现一次；允许空行、允许区段无记录；完全空白文件非法；结束后不得有非空额外内容。读写兼容 Windows CRLF 与 LF；解析完整字段，不能接受 90abc；空字段、非法数值、NaN/Inf 拒绝。按统一小数点解析、保存，建议 classic locale；数值保存用 `std::setprecision(std::numeric_limits<double>::max_digits10)`，不使用固定两位小数。姓名与课程名禁止分隔符、换行及控制字符，无引号转义机制；正式测试英文虚构数据。不得写入派生总评、平均成绩、Dirty Flag。

### P0-4.4 保存流程（A）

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

### P0-4.7 职责与手动恢复

A 实现格式、文件 I/O、临时 manager 加载、保护及示例数据；C 提供只读集合和业务接口，保持关联；B 负责 Save/Load 菜单、确认、结果。Persistence 不进行交互、不访问 private 容器、不计算成绩。README 说明：出现遗留 bak 或恢复失败时先停止程序，另行复制保全 txt/tmp/bak，人工检查有效内容及版本，确认后才恢复合法文件至正式路径；不要盲删或覆盖备份。

## 5. P0-5 CLI 与错误处理

### P0-5.1 / P0-5.2 界面

全英文菜单、提示、错误；代码命名英文，注释及 README 英文为主。简洁、无清屏 `system("cls")`、颜色控制或特殊 Unicode 依赖。菜单结构见 1.2。列表使用只读集合遍历，显示 ID、名称，课程附学分与权重；查询显示原始三分项及实时 Overall、对应对象和记录数量；统计展示学生/课程及记录数、总学分（学生）、平均值。无数据提示，不除零。固定路径，不让用户选任意文件或多个存档。

### P0-5.3 输入

统一 getline 读整行，再严格解析整数/浮点；拒绝空、abc、90abc、NaN/Inf；菜单选项必须为完整整数且有效。允许带空格名称；先检查非法控制/分隔符，按核心验证规则处理。百分比只转换一次；Menu 可复用静态验证函数给友好提示，核心类与 manager 仍独立验证。普通非法输入重新询问当前步骤。EOF 安全退出，取消未完成操作、不循环；若已有未保存修改，输出明确警告，不在无确认时自动覆盖磁盘。输入辅助函数复用而非大量重复代码。

### P0-5.4 确认矩阵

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

### P0-5.7 输出流及精度

| 类型 | 输出流 | 示例 |
|---|---|---|
| 成功 | cout | [OK] Student added successfully. |
| 信息/取消 | cout | [INFO] Operation cancelled. |
| 错误 | cerr | [ERROR] Invalid menu option. |
| 破坏性警告 | cerr | [WARNING] This will delete 5 grade records. |

成绩、学分、平均值 fixed/setprecision(2)；权重乘 100，显示两位小数加 %。存储和计算不舍入。错误示例：Student ID already exists / Course not found / Score must be between 0 and 100 / Grading weights must total 100% / Failed to load data. Current data unchanged.；无记录用 INFO。只有能够可靠判定原因才显示具体消息，否则通用失败。saveData 返回 true 即正式文件已提交，正常清除标记；返回 false 时提示检查目录、权限和遗留备份，不断言具体失败原因；恢复指引见 README。四类和 Persistence 不直接输出用户交互；Menu 负责，main 仅可输出意外致命诊断。

### P0-5.8 演示支持

使用 `demo/sample_gradesystem.txt` 与 `demo/DemoScript.md`，不创建 Demo Mode 或硬编码重置。复制独立样例恢复演示初始状态，不覆盖唯一数据。正式流程见 7.9。

## 6. P0-6 并行开发与课堂知识对齐

### P0-6.1 环境与编译

Windows 10/11，MinGW-w64 g++，C++11，UTF-8 源码，离线可运行。编辑器与 AI 可自行选择；记录正式验收 g++ 版本（`g++ --version`）。WSL 可用于个人辅助，但不能替代 Windows 验收。不使用 CMake、Make 依赖或第三方库。

```bat
g++ -std=c++11 -Wall -Wextra -pedantic Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp Menu.cpp main.cpp -o GradeRecords.exe
```

C 提供 `build.bat`（从项目根目录运行，传递失败退出码；不得在编译失败后运行旧 exe）；README 保留完整命令。PowerShell 执行 `./GradeRecords.exe` 或 `./build.bat`，CMD 执行 `GradeRecords.exe`。最终消除项目自身警告，不强制 -Werror。可选 -g 调试。

### P0-6.2 文件结构和唯一负责人

```text
GradeRecords/
  Student.h / Student.cpp          A
  Course.h / Course.cpp            A
  Persistence.h / Persistence.cpp  A
  GradeRecord.h / GradeRecord.cpp  B
  Menu.h / Menu.cpp                B
  GradeManager.h / GradeManager.cpp C
  main.cpp                         C
  build.bat / run_tests.bat         C
  .gitignore                       C
  README.md                        A (主责)
  data/.gitkeep                     C (目录)
  data/gradesystem.txt              A (提交初始文件)
  tests/test_A.cpp                  A
  tests/test_B.cpp                  B
  tests/test_C.cpp                  C
  tests/TestResults.md              B (汇总)
  tests/output/                    本地日志，不跟踪
  demo/sample_gradesystem.txt       A
  demo/DemoScript.md                B (主导)
  docs/00_Team_Assignment.md        共同确认
  docs/01_Member_A.md               共同确认
  docs/02_Member_B.md               共同确认
  docs/03_Member_C.md               共同确认
  docs/04_Common_Development_Specification.md 共同确认
  docs/ClassDiagram.pdf             A
  docs/AI_USAGE.md                  各自记录、共同汇总
  Presentation.pptx                共同制作
```

不建立复杂 src/include 层级。测试源码各自拥有独立 main；不参与正式 exe 的链接。最终提交包另包含个人材料（每人一页）。每位成员负责自己代码，其他人可阅读、调用、测试并反馈。共享文档修改协商，C 组织最终打包。

### P0-6.3 头文件冻结

D0 责任调整已获三人确认；经单独授权启动后，由 B 主导建立私有仓库（邀请 A/C）并生成六个 .h、目录、build.bat、.gitignore、README 占位文件（A 主责编写）及规范。仅 D0 期间 B 可创建必要公共骨架文件，不得实现他人业务或改变公共接口。三人共同检查签名、include 与文件归属，确认初始 main 基准及三条个人分支后交接 C（确认 C 具有后续仓库管理所需权限）；B 记录实际贡献，临时权限终止。此后各 owner 实现自己的 .cpp；不要求预先生成全部假实现。编译仅头文件可用语法检查/独立编译验证；缺少实现的链接测试标 BLOCKED。需要临时 mock 时置于独立测试环境，不提交为正式功能。

公共签名、错误行为、模型或新增类变更须共同确认并同步规范与头文件。内部 .cpp 辅助函数可独立添加；私有头文件变化须告知其他成员。变更消息含涉及类、现状/拟改接口、理由、影响模块和测试。若发现文档/头文件冲突，停止受影响任务，先协商，禁止 AI 静默选择解释。

### P0-6.4 GitHub 协作

私有仓库：`main`（B 在 D0 建立，交接后由 C 维护公共骨架及已验证集成版本）、`feature/member-a`、`feature/member-b`、`feature/member-c`。各人从同一 main 版本开始；`git switch main` / `git pull` / `git switch -c feature/member-a`（分支已存在时直接 switch）。按实际文件 `git add`，清晰 commit，push 自己分支。用轻量 PR 交付；合并前同步 main 并验证。C 主导按依赖合并，禁止未经验证直接推 main、强推共享分支、重写其他成员文件。未交付依赖造成未运行测试须标 BLOCKED；阶段性 PR 可记录，不能声称完整功能稳定。无 CI/CD 或额外分支体系。

.gitignore 至少排除：`*.exe`、`*.o`、`*.obj`、`*.tmp`、`*.bak`、`tests/output/`、`.vscode/`、`data/gradesystem.txt`。保留 `data/.gitkeep` 和 `demo/sample_gradesystem.txt`；最终提交包另放合法初始 `data/gradesystem.txt`（不是运行产生的私有数据）。测试专用临时数据不得提交到正式 data。

### P0-6.5 开发阶段与交付顺序

| 阶段 | A | B | C | 阶段门槛 |
|---|---|---|---|---|
| D0 | 核对实体/文件接口 | 主导建仓、骨架、分支及冻结头文件；核对成绩/Menu 接口 | 核对管理器、脚本、仓库并接收交接 | 全员确认规范、骨架与同一 main 基准 |
| D1 | Student、Course；规划解析 | GradeRecord；菜单输入辅助 | GradeManager；设计业务测试 | 并行编写，基础类优先 |
| D2 | 交付 Student/Course | 基于 A 交付 GradeRecord | 基于 A/B 交付 GradeManager | 核心类集成 |
| D3 | Persistence、样例、测试 | Menu、确认、Dirty Flag、测试 | main、脚本、集成测试 | 完整程序可编译 |
| D4 | 修复 A 模块 | 修复 B 模块 | 主导集成与 Windows 验收 | 共同完成测试、文档、答辩 |

D2 是依赖交付顺序，不是三人串行等待：B/C 可以基于统一声明先编写并独立编译，链接等真实依赖到位后执行。C 在 D0 核对并接收接口、脚本和仓库；A 的 Persistence 需管理类；B 的 Menu 需管理类与 Persistence；不建立复杂 mock 框架。

### P0-6.6 AI 执行约束

每人给自己的 AI 教师 Final Project PDF、本规范、团队文档、个人文档、统一头文件及最新代码；可附相关 Lecture PDF。AI 应：先核对版本与权限，给出短方案，按模块实现，真实编译/测试，修复实际问题，解释核心代码，列出修改文件、测试证据、依赖与未解决事项。优先普通循环、清晰函数、可理解 C++11，不为了缩短代码采用陌生 lambda/模板。可读其他模块但只写本成员负责文件（B 经批准的 D0 公共骨架创建权限为唯一临时例外，交接后终止）；不修改冻结接口、不扩大范围、不引入库/高版本语法、不伪造测试或贡献。不确定先报告，不能假定依赖完成。合并前成员本人核查方案与输出。

### P0-6.7 模块交付

交付需符合签名、任务范围、可用依赖下编译、实际执行测试、无已知核心错误、真实记录及成员理解。无法运行明确 BLOCKED/NOT RUN；不能用 AI 的完成声明替代证据。重要交付/PR 记录 owner、完成任务、修改文件、依赖版本、实际命令及结果、待集成测试、已知问题。每个 owner 修复自己的模块，跨模块问题共同解决；C 不默认替所有成员 debug。测试不通过不得作为最终稳定交付，无 GitHub Actions。

### P0-6.8 AI 学习、个人贡献与披露

成员需能不看源码解释职责、核心函数输入/输出/流程、设计原因、私有属性、对象协作与生命周期、边界失败状态、测试、简单修改和手写伪代码。至少一次独立模拟答辩；先自己写伪代码再让 AI 检查，非要求独立重写全部项目。AI 可给个人代码学习指南（职责、核心函数、C++ 知识、执行实例、Bug、伪代码练习、问答、修改练习），以实际代码为准。

AI_USAGE.md 字段：Member | Task / File | AI Tool or Person | Assistance | Own Work | Verification | External Source（如适用）。记录真实 AI/他人帮助、本人决策/审核/修改/验证，外部代码引用来源；未用 AI 明确声明。不可把阅读 AI 生成代码描述为独立编写，不虚构任何运行结果。Git commit 辅助记录而非个人贡献的唯一依据。

### P0-6.9 课堂知识对齐（Course Alignment）

根据用户上传的六份 Lecture PDF（共 158 页），检查文本主题及相关关键示例；另核对 Final Project 11 页要求。课程知识用来解决实际问题，不是为覆盖术语而扩大系统。教师 PPT 的示例不是要求逐字复制的代码规范。

| 讲义/页码（PDF 页） | 知识 | 项目落点 |
|---|---|---|
| Lecture 08 Functions pp.2–9 | 函数复用；声明/定义分离；Include Guards | .h / .cpp / main；输入、查找、解析辅助函数 |
| Lecture 08 pp.12–31 | 值传递、指针、引用、const&、bool+输出引用 | 查询临时指针；calculateGrade(const Course&)；calculateStudentAverage(id, result) |
| Lecture 08 pp.33–38 | inline | 无性能需求，不强制 inline，保留 .cpp 实现 |
| Lecture 09 Arguments pp.2–16 | 默认参数、重载、函数模板与特化 | 可在私有辅助函数确有需要时使用；不重写冻结接口 |
| Lecture 09 pp.17–26 | 函数指针/引用、递归 | 本项目线性集合与菜单循环足够，不引入回调框架或递归菜单 |
| Lecture 11 Classes & Objects II pp.1–7 | this、const/static | 构造与更新；const Getter/查询；static 验证，不造全局静态计数 |
| Lecture 11 pp.8–20 | 运算符重载、friend | 无实际需求，不强行重载或破坏封装 |
| Lecture 12 Derived Classes & Inheritance pp.2–11 | 继承、构造/析构、访问控制 | private 属性、成员初始化列表；本项目无 is-a，使用组合与协作 |
| Lecture 12 pp.12–19 | 虚函数及多态 | 无多态所有权需求；string/vector 自动管理，普通值语义 |
| Lecture 13 Class Templates pp.2–21 | 模板实例化、参数、特化、OpenCV 示例 | std::vector<Student/Course/GradeRecord>；使用标准类模板，不强制自写模板 |
| Lecture 14 Assert & Exceptions pp.2–7 | stdout/stderr、重定向 | cout/cerr、测试日志 |
| Lecture 14 pp.8–11 | assert、NDEBUG | 测试断言；不代替用户验证、不放必要副作用 |
| Lecture 14 pp.12–25 | bool+输出引用、throw/try/catch、异常传播、std::exception | 构造异常；业务 false；异常测试；意外错误边界 |
| Lecture 14 pp.26–28 | noexcept、nothrow new | 不随意标 noexcept，不需手动 new/delete |

明确规范：每个核心类 .h 声明与 .cpp 实现分离；头文件 Include Guards；成员初始化列表优先；private 数据、const 查询、static 验证、合理 this；引用参数减少复制，输出参数明确；常见拒绝用返回值，构造非法使用异常；测试使用 assert/try-catch；Menu 的 cout/cerr 分离；不强行增加继承、友元、运算符重载、递归、自定义模板。标准库模板使用不是自定义模板实现，答辩须如实说明。每人的学习指南将实际代码映射到上述章节。无需把课堂示例全部搬进项目。

## 7. P0-7 测试与最终验收

### P0-7.1 / P0-7.2 策略与断言

模块测试（各 owner）、集成测试（C 主导）、系统/CLI 测试（三人）。标准库 `<cassert>`、`<cmath>`、`<stdexcept>` 及手动操作，不引入第三方测试框架。测试断言在没有 NDEBUG 的构建下运行，禁止把业务修改只放在 assert 表达式中。浮点断言用容差（常规样例 1e-6）。验证失败必须同时核对返回值和旧状态；try-catch 检查预期异常类型，不能误捕所有异常后标 PASS。每个测试有独立初始条件，不能受前一次删除或修改影响；持久化测试使用独立测试目录，严禁破坏正式 data 或 demo 样本。

### P0-7.3 成员测试清单（39 个编号，全部 NOT RUN）

表内同一编号的多个子场景都要覆盖；可共用测试函数或合并执行，不强制一项一个函数。另补充已批准规则的漏项为同一测试的子场景，而非新增项目范围。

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

A/B/C 可在依赖尚未交付时单独编译源文件、先运行无依赖测试子集。正式完整命令见 7.5；不因暂时缺少依赖而伪造通过。

### P0-7.4 标准验收数据和系统测试

使用 4.3 的完整文本样例：3 名学生、3 门课程、4 条记录，Charlie 无成绩。以下为独立按公式核算的预期值，而非软件实际结果。

| 记录 | 原始成绩 H/M/F | 总评 |
|---|---|---:|
| S001 / CS101 | 90 / 80 / 95 | 89.50 |
| S001 / MA101 | 85 / 90 / 92 | 90.50 |
| S002 / CS101 | 75 / 82 / 88 | 83.60 |
| S002 / EN101 | 80 / 85 / 90 | 85.50 |

| 统计 | 初始 | CS101 权重改为 30/30/40% 后 |
|---|---:|---:|
| Alice CS101 总评 | 89.50 | 89.00 |
| Bob CS101 总评 | 83.60 | 82.30 |
| CS101 平均 | 86.55 | 85.65 |
| Alice 学分加权平均 | 90.07 | 89.86 |
| Bob 学分加权平均 | 84.36 | 83.58 |
| Charlie 平均 | 无成绩 | 无成绩 |

独立从初始数据将 CS101 学分 3 改 5（权重不变），Alice 平均为 (89.5×5+90.5×4)/9 = 89.9444...，显示 89.94。独立从初始数据删除 CS101，剩 3 学生、2 课程、2 成绩记录，Alice 平均 90.50，Bob 平均 85.50，Charlie 无成绩。独立删除 Alice，剩 2 学生、3 课程、2 成绩记录，CS101 平均 83.60，MA101 无成绩。不要把这些独立测试串联成同一初始状态。

| ID | 场景 | 通过标准 |
|---|---|---|
| TI01 | 从空系统创建学生、课程、成绩并列表/查询 | 真实完整工作流，数量/字段正确 |
| TI02 | 正常及非法录入、修改 | 拒绝无效值，原状态不变 |
| TI03 | 权重与学分变更 | 对照上表独立重算，无刷新菜单 |
| TI04 | 取消删除、确认删除单记录/学生/课程 | 一致性、无关数据不变 |
| TI05 | 保存、退出、重启、自动加载 | 原始数据与当前计算结果均恢复 |
| TI06 | 加载坏文件（包括原系统非空） | 原内存及 dirty 状态不变；文件不被加载动作修改 |
| TI07 | 未保存退出、加载及启动失败覆盖保护 | 确认矩阵有效；取消/失败不丢数据 |
| TI08 | Windows g++ C++11 离线从干净提交包构建 | 无项目自身警告；可运行；测试可复现 |

系统测试全部 NOT RUN。测试失败需修复重测或标明阻塞；不把未执行结果写为 PASS。

### P0-7.5 测试脚本与 Debug

每个测试源码独立 main；从根目录分别编译，不能与正式 main 或其他测试 main 一起链接。命令（Windows CMD/PowerShell，单行）：

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_A.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp Persistence.cpp -o test_A.exe
```

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_B.cpp Student.cpp Course.cpp GradeRecord.cpp -o test_B.exe
```

```bat
g++ -std=c++11 -Wall -Wextra -pedantic -I. tests/test_C.cpp Student.cpp Course.cpp GradeRecord.cpp GradeManager.cpp -o test_C.exe
```

B 的上述测试程序主要为 GradeRecord；TB10–12 为真实 CLI 手动/脚本测试。若 test_B.cpp 调用 Menu，必须额外链接 GradeManager.cpp Persistence.cpp Menu.cpp，C 同步 run_tests.bat 并将实际命令交 A 更新 README。实际实现完成后核对所有链接依赖。运行 `test_A.exe`、`test_B.exe`、`test_C.exe`（PowerShell 加 `./`）。C 的 run_tests.bat 依次编译并运行，检测编译/测试退出状态，失败返回非零，不运行旧 exe；不声称手动 CLI 用例也自动通过。无 NDEBUG；可选 -g。

CMD 日志示例（先创建 tests/output）：

```cmd
test_A.exe > tests\output\test_A.log 2> tests\output\test_A_error.log
```

| 错误 | 定位方式 |
|---|---|
| 编译错误 | 查看 g++ 诊断、文件/行号、类型与 include |
| 链接错误 | 检查声明/定义一致性、遗漏 .cpp、重复 main |
| 运行时错误 | cerr、异常、必要时调试器/堆栈 |
| 逻辑错误 | 对比预期、断言、重现初始状态 |
| 普通非法输入 | 正常返回值和提示，不当作程序崩溃 |

### P0-7.6 真实测试报告

`tests/TestResults.md` 由 B 汇总、全员核对。每项字段：Test ID、Owner、Type (Normal/Boundary/Invalid/Integration)、Starting State、Input/Action、Expected Result、Actual Result、Status、Evidence（函数/命令/日志/必要截图）。状态只允许 PASS（已执行且符合预期）、FAIL（已执行不符）、NOT RUN、BLOCKED（明确依赖/环境）。记录 g++ 版本和实际运行命令。断言失败可能提前终止同一程序，未执行后续项目不能算通过。可为代表性场景保存截图，不要求每项截图。示例预期不是实际结果。

### P0-7.7 文件与安全验收

实现并验证 4.4–4.7、5.5 的全部保护；特别检查启动 loadData false 后两种保存入口都需确认、取消保留状态、保存失败不清标记；遗留 bak 不覆盖，恢复失败不删除最后可恢复副本。提交包须有 data/gradesystem.txt 与 demo 独立样例；Git 只跟踪 data/.gitkeep 和 demo 样例，不跟踪运行文件。普通失败保护不等同崩溃原子性；手工恢复见 README。

### P0-7.8 交付与验收

| ID | 交付物 | 主责 | 性质 |
|---|---|---|---|
| D01 | 源码与头文件 | ABC | 课程要求 |
| D02 | 虚构数据文件 | A | 课程要求 |
| D03 | README.md | A（C 提供构建/测试信息，B 提供 CLI 说明） | 课程要求 |
| D04 | 类图或职责表（ClassDiagram.pdf） | A | 课程要求 |
| D05 | TestResults.md 或 PDF | B | 课程要求 |
| D06 | AI_USAGE.md、外部来源记录 | ABC | 课程要求 |
| D07 | Presentation.pptx | ABC | 课程要求 |
| D08/D09 | 每人一页：本人实现部分手写伪代码与组员贡献互评 | 各自 | 课程要求 |
| D10 | build.bat | C | 项目补充 |
| D11 | run_tests.bat | C | 项目补充 |
| D12 | 三个测试源码 | ABC | 项目补充 |
| D13 | DemoScript.md | B 主导，A/C 配合 | 项目补充 |

README 由 A 主责，C 提供实际构建、运行、测试命令及环境信息，B 提供 CLI 说明，三人复核。英文为主：Overview、Features、Requirements、Structure、Build/Run、Data Format、Testing、Team Contributions、Limitations、References；说明 g++ 版本、根目录运行、样例恢复、遗留备份人工检查、测试日志及 AI 记录入口。内部 00–04 开发文档与课程正式提交包分开，不要求全部提交老师。

| Gate | 验收条件 |
|---|---|
| ENV/BUILD | Windows g++ C++11 离线，成功编译且无项目自身警告 |
| FUNC/OOP | 已批准功能全部运行；四个类有实质行为与协作 |
| STATE/RELATION | 非法/取消不改变数据；联合键唯一，无孤立记录 |
| CALC/DELETE | 实时总评/统计正确；删除与级联正确 |
| FILE/ERROR | 保存重启恢复、失败保护、非法输入不崩溃 |
| TEST | 必做测试真实执行通过；无关键 BLOCKED/FAIL |
| DOC/AI | 正式材料齐全；真实 AI 披露及个人贡献 |
| DEFENSE | 每人能解释本人核心实现和一次跨模块流程 |

### P0-7.9 展示与个人答辩

演示脚本由 B 主导，A 核对数据及持久化，C 核对业务及集成，三人共同排练。建议 13 分钟：介绍 C 1min；类设计 A 2min；成绩逻辑 B 2min；三人 live demo 4min；测试 2min；保存恢复 A 1min；总结 C 1min。真实操作：加载样例→查看学生/课程→录入→非法修改并查旧值→改权重并重算→学分加权统计→取消/确认级联删除→保存重启。展示代表性测试结果；排练前恢复独立样例。不要保证老师计分或问答时长。

每人自测 V1 职责与设计、V2 核心函数追踪、V3 独立手写伪代码、V4 非法输入/Bug 解释与修复、V5 独立简单代码修改。至少一次不看源码模拟问答；能讲清实际代码中的 Lecture 08/11/12/13/14 等知识及为何未强加继承。本人材料如实写个人实现、AI 帮助及验证；不是只背 AI 解说。

## 8. 定稿审查记录（Final Review）

已对照本会话 P0-1–7 全部决策、原 00–03 v0.1 分工、教师 Final Project PPT 及六份 Lecture 讲义，检查功能范围、职责、接口、依赖、文件格式、异常、测试和文档一致性。以下是定稿中明确落实的勘误/细化，不增加核心功能或公共接口：

| 检查项 | 定稿处理 |
|---|---|
| 旧版与新版冲突 | 三文件改为单文件；不可编辑实体改为允许指定字段与级联删除；保存/重启由 Menu 统一调用；六一级模块为暂定课程范围 |
| 头文件及 ID 语义 | 保留 .h、Include Guards、独立 .cpp；ID 私有无 setter，而非 const 成员，保证 vector 删除及 manager 赋值可行。已对文档声明块进行本地 g++ -std=c++11 -fsyntax-only 检查，通过；不是 Windows 编译/链接或软件测试 |
| 失败保护 | 临时 manager 成功后移动替换；遗留 bak 不盲覆盖；首次保护贯穿普通保存与退出保存；明确 EOF 行为 |
| 验证一致性 | 文件与菜单复用实体规则；名称禁止分隔/控制字符；完整数值解析；有限值及浮点容差 |
| 测试覆盖 | 39 个成员编号和 8 个系统编号；补足单条删除、两个级联方向、真实零分、学分重算、首存保护等同编号子测试 |
| 数值 | 标准样例及修改权重后的结果已用 Decimal 独立复算；小数显示不改变原始数据 |
| 课程对齐 | 6 份 Lecture 的主题及相关示例检查；自然使用 const/static/引用/异常/断言；不以知识点数量代替设计质量 |
| 工程边界 | 仍需 D0 启动授权、实际 Windows 编译及运行测试；未声称代码已实现或测试通过 |

最终未决：TA 对子操作数量的认可、日期和个人材料形式；文件替换行为及真实 I/O 失败路径要在 Windows g++ 实现后验收；极端浮点数值与灾难性异常不作生产级保证。若组员认为细化规则与共同决定有偏差，应在 D0 前协商，不自行分叉规范。


### 版本记录

V1.1 历史记录（当时 D0 由 C 负责，现已由 V1.2-D0 调整）：README.md 从 C 移交 A；demo/DemoScript.md 从 C 移交 B。C 保留 D0 骨架、构建/测试脚本、集成、Windows 验收与最终打包，提供实测技术信息。原 55 项技术及业务决策、接口、测试清单和课程要求不变；本次不授权工程实施。

V1.2 勘误：统一 A1–A5、B1–B5、C1–C5；明确保存提交与备份清理的 bool 语义、末尾空字段测试及 Menu::run 空管理器前置条件；优化 PDF 分页。核心分工、公共签名、55 项既定决策及 39+8 测试编号不变；不授权实施。

V1.2-D0：三人已确认 D0 一次性建设由 C 转为 B，仅调整 D0 责任及临时创建权限、验收和交接边界；其他 V1.2 内容不变。未授权工程实施。
