# Grade Records Management System · 项目架构与答辩参考

**D0 快照 · 2026-12-17 · V1.2-D0**
六个头文件已存在。七个 `.cpp` 的职责和依赖按[公共开发规范](04_Common_Development_Specification.md)整理，待实现后核对。本文供团队学习和准备答辩，正式类图 `docs/ClassDiagram.pdf` 由 A 负责。

## 1. 先看全图

**4 个类、2 个命名空间、1 个程序入口**，分布在 6 个头文件和 7 个源文件中。每个框代表一个文件。🔵 蓝色归 A，🟢 绿色归 B，🟠 橙色归 C。

| 图中连线 | 从箭头起点读到箭头终点 | 例子 |
|---|---|---|
| 粗实线 | 源文件包含自己的头文件，并实现其中声明的函数 | `GradeRecord.cpp` 实现 `GradeRecord.h` 中的成员函数 |
| 普通实线 | 起点文件直接包含终点头文件 | `GradeManager.h` 包含 `GradeRecord.h` |
| 虚线 | 起点文件只前置声明终点头文件中定义的类 | `GradeRecord.h` 写有 `class Course;` |

```mermaid
flowchart TB
    MAIN["main.cpp<br/>━━━━━━━━━━━━━━<br/>int main()"]

    MH["Menu.h<br/>━━━━━━━━━━━━━━<br/>namespace Menu<br/>run()"]
    MC["Menu.cpp"]

    PH["Persistence.h<br/>━━━━━━━━━━━━━━<br/>namespace Persistence<br/>saveData()<br/>loadData()"]
    PC["Persistence.cpp"]

    GH["GradeManager.h<br/>━━━━━━━━━━━━━━<br/>class GradeManager<br/>━━━━━━━━━━━━━━<br/>vector Student<br/>vector Course<br/>vector GradeRecord<br/>━━━━━━━━━━━━━━<br/>学生管理函数<br/>课程管理函数<br/>成绩管理函数<br/>查询与统计函数"]
    GC["GradeManager.cpp"]

    SH["Student.h<br/>━━━━━━━━━━━━━━<br/>class Student<br/>━━━━━━━━━━━━━━<br/>studentId<br/>name<br/>━━━━━━━━━━━━━━<br/>构造函数<br/>读取函数<br/>修改函数<br/>验证函数"]
    SC["Student.cpp"]

    CH["Course.h<br/>━━━━━━━━━━━━━━<br/>class Course<br/>━━━━━━━━━━━━━━<br/>courseId<br/>courseName<br/>credits<br/>三个权重<br/>━━━━━━━━━━━━━━<br/>构造函数<br/>读取函数<br/>修改函数<br/>验证函数"]
    CC["Course.cpp"]

    RH["GradeRecord.h<br/>━━━━━━━━━━━━━━<br/>class GradeRecord<br/>━━━━━━━━━━━━━━<br/>studentId<br/>courseId<br/>三个分数<br/>━━━━━━━━━━━━━━<br/>构造函数<br/>读取函数<br/>修改函数<br/>验证函数<br/>总评计算函数"]
    RC["GradeRecord.cpp"]

    MAIN --> MH
    MAIN --> GH

    MC ==>|实现| MH
    MC --> GH
    MC --> PH

    PC ==>|实现| PH
    PC --> GH

    GC ==>|实现| GH

    GH --> SH
    GH --> CH
    GH --> RH

    SC ==>|实现| SH
    CC ==>|实现| CH
    RC ==>|实现| RH

    RC --> SH
    RC --> CH

    RH -.->|前置声明| CH
    MH -.->|前置声明| GH
    PH -.->|前置声明| GH

    classDef memberA fill:#dbeafe,stroke:#2563eb,color:#172554
    classDef memberB fill:#dcfce7,stroke:#16a34a,color:#14532d
    classDef memberC fill:#ffedd5,stroke:#ea580c,color:#7c2d12

    class SH,SC,CH,CC,PH,PC memberA
    class RH,RC,MH,MC memberB
    class GH,GC,MAIN memberC
```

**顺着绿色的两个模块读图。** `GradeRecord.cpp` 需要 A 的学生 ID 验证和课程权重接口。`Menu.cpp` 需要 C 的管理器接口和 A 的文件读写接口。B 负责的这两个模块通过管理器中的成绩对象联系起来。图中箭头描述的是代码依赖，运行时的数据归属见第 6 节。

## 2. 文件索引

```text
CPP_GradeRecord/
│
├── Student.h                ┐
├── Student.cpp              ┘ Student 类
│
├── Course.h                 ┐
├── Course.cpp               ┘ Course 类
│
├── GradeRecord.h            ┐
├── GradeRecord.cpp          ┘ GradeRecord 类
│
├── GradeManager.h           ┐
├── GradeManager.cpp         ┘ GradeManager 类
│
├── Persistence.h            ┐
├── Persistence.cpp          ┘ Persistence 命名空间
│
├── Menu.h                   ┐
├── Menu.cpp                 ┘ Menu 命名空间
│
└── main.cpp                   程序入口
```

以 `Student` 为例，`Student.h` 里的 `class Student { ... };` 已经定义了类的结构。将来的 `Student.cpp` 会给 `Student::getName`、`Student::updateName` 等成员函数写函数体。两个文件共同描述同一个类。

| 负责人 | 已有声明 | 计划实现 | 主要职责 |
|---|---|---|---|
| A | [Student.h](../Student.h) | `Student.cpp` | 学生资料及验证 |
| A | [Course.h](../Course.h) | `Course.cpp` | 课程资料、学分与权重 |
| B | [GradeRecord.h](../GradeRecord.h) | `GradeRecord.cpp` | 单条记录的原始成绩、更新与总评 |
| C | [GradeManager.h](../GradeManager.h) | `GradeManager.cpp` | 多个对象的查找、关联、增删改与统计 |
| A | [Persistence.h](../Persistence.h) | `Persistence.cpp` | 内存数据与文件之间的读写 |
| B | [Menu.h](../Menu.h) | `Menu.cpp` | 英文 CLI、输入、确认和未保存状态 |
| C | — | `main.cpp` | 创建管理器，启动菜单 |

## 3. 四个类的成员清单

每棵树先列 `private` 字段，再按职责列出 `public` 函数。括号内的省略号表示有参数，精确类型、返回值和 `const` 限定可点开对应头文件查看。`static` 验证函数可用类名调用，如 `Student::isValidId(id)`。

### 3.1 Student · A · [Student.h](../Student.h)

一个对象只保存一名学生的 ID 和姓名。`isValidId` 检查 ID 格式，`GradeManager` 查看整个学生集合才能判断 ID 是否重复。

```text
Student
│
├── private 成员变量（2 个）
│   ├── studentId           学生 ID
│   └── name                学生姓名
│
└── public 成员函数（6 个）
    │
    ├── 构造函数
    │   └── Student(...)
    │
    ├── Getter 读取
    │   ├── getId()
    │   └── getName()
    │
    ├── 修改
    │   └── updateName(...)
    │
    └── static 验证
        ├── isValidId(...)
        └── isValidName(...)
```

### 3.2 Course · A · [Course.h](../Course.h)

一门课的学分和三个权重属于 `Course`。同一门课的所有成绩记录共用这套规则，因此修改权重只需更新对应的课程对象。

```text
Course
│
├── private 成员变量（6 个）
│   ├── courseId            课程 ID
│   ├── courseName          课程名称
│   ├── credits             学分
│   ├── homeworkWeight      作业权重
│   ├── midtermWeight       期中权重
│   └── finalWeight         期末权重
│
└── public 成员函数（14 个）
    │
    ├── 构造函数
    │   └── Course(...)
    │
    ├── Getter 读取
    │   ├── getId()
    │   ├── getName()
    │   ├── getCredits()
    │   ├── getHomeworkWeight()
    │   ├── getMidtermWeight()
    │   └── getFinalWeight()
    │
    ├── 修改
    │   ├── updateName(...)
    │   ├── updateCredits(...)
    │   └── updateWeights(...)
    │
    └── static 验证
        ├── isValidId(...)
        ├── isValidName(...)
        ├── isValidCredits(...)
        └── areValidWeights(...)
```

### 3.3 GradeRecord · B · [GradeRecord.h](../GradeRecord.h)

一条记录保存两个 ID 和三个原始分数。它用 ID 关联学生与课程，计算时临时借用一门课的权重。

```text
GradeRecord
│
├── private 成员变量（5 个）
│   ├── studentId           学生 ID
│   ├── courseId            课程 ID
│   ├── homeworkScore       作业成绩
│   ├── midtermScore        期中成绩
│   └── finalScore          期末成绩
│
└── public 成员函数（10 个）
    │
    ├── 构造函数
    │   └── GradeRecord(...)
    │
    ├── Getter 读取
    │   ├── getStudentId()
    │   ├── getCourseId()
    │   ├── getHomeworkScore()
    │   ├── getMidtermScore()
    │   └── getFinalScore()
    │
    ├── 修改
    │   └── updateScores(...)
    │
    ├── 计算
    │   └── calculateGrade(...)
    │
    └── static 验证
        ├── isValidScore(...)
        └── areValidScores(...)
```

**看懂 `calculateGrade` 的两个 `const`。**

```cpp
double calculateGrade(const Course& course) const;
```

`const Course&` 让函数只读地借用课程。末尾的 `const` 让函数可以在只读成绩记录上调用。总评作为 `double` 返回，记录中只存原始分数，所以重新计算时会使用课程当前的权重。

### 3.4 GradeManager · C · [GradeManager.h](../GradeManager.h)

管理器把同一类对象集中在一个集合里。读下面的函数名时，先看它操作的是学生、课程还是成绩，再看它处理单个对象还是整个集合。

```text
GradeManager
│
├── private 成员变量（3 个）
│   ├── std::vector<Student> students
│   ├── std::vector<Course> courses
│   └── std::vector<GradeRecord> records
│
└── public 成员函数（23 个）
    │
    ├── 学生管理（5 个）
    │   ├── addStudent(...)
    │   ├── updateStudentName(...)
    │   ├── deleteStudent(...)
    │   ├── findStudent(...)
    │   └── countStudentRecords(...)
    │
    ├── 课程管理（7 个）
    │   ├── addCourse(...)
    │   ├── updateCourseName(...)
    │   ├── updateCourseCredits(...)
    │   ├── updateCourseWeights(...)
    │   ├── deleteCourse(...)
    │   ├── findCourse(...)
    │   └── countCourseRecords(...)
    │
    ├── 成绩管理（4 个）
    │   ├── addGradeRecord(...)
    │   ├── updateGradeRecord(...)
    │   ├── deleteGradeRecord(...)
    │   └── findGradeRecord(...)
    │
    ├── 成绩查询（2 个）
    │   ├── getRecordsByStudent(...)
    │   └── getRecordsByCourse(...)
    │
    ├── 平均分计算（2 个）
    │   ├── calculateStudentAverage(...)
    │   └── calculateCourseAverage(...)
    │
    └── 集合读取（3 个）
        ├── getStudents()
        ├── getCourses()
        └── getGradeRecords()
```

**两个相似函数为什么参数不同？** `GradeManager::updateGradeRecord` 需要学生 ID 和课程 ID 来定位记录，还要接收三个分数。调用 `record.updateScores(...)` 时，`record` 已经指定那条记录，所以只需传三个分数。

## 4. 两个命名空间与入口

### 4.1 Persistence · A · [Persistence.h](../Persistence.h)

```cpp
namespace Persistence {
    bool saveData(const GradeManager& manager,
                  const std::string& directory);

    bool loadData(GradeManager& manager,
                  const std::string& directory);
}
```

`saveData` 接收 `const GradeManager&`，通过只读集合取得数据。`loadData` 的管理器参数少了一个 `const`，因为加载成功后要用临时管理器整体替换原数据。两者通过 `bool` 把结果交给菜单。

### 4.2 Menu · B · [Menu.h](../Menu.h)

```cpp
namespace Menu {
    void run(GradeManager& manager,
             const std::string& dataDirectory);
}
```

**为什么整个菜单只公开一个函数？** `main` 只需知道如何启动菜单。输入解析、提示和确认等细节可以封装在 `Menu.cpp` 内部。下面列的是规划中的职责，具体辅助函数名和拆分方式待实现时确定。

```text
Menu.cpp
│
├── 对外公开
│   └── Menu::run()
│
└── 内部辅助功能（未来实现）
    ├── 输入处理
    ├── 菜单显示
    ├── 学生管理交互
    ├── 课程管理交互
    ├── 成绩管理交互
    ├── 查询与统计交互
    ├── 保存与加载交互
    └── 退出处理
```

### 4.3 main.cpp · C

程序从 `main()` 开始。按规范，它创建一个空的 `GradeManager`，设置目录 `"data"`，调用 `Menu::run(manager, dataDirectory)`，正常结束时返回 `0`。`run` 通过引用操作这个管理器。启动加载和退出确认都归菜单负责，其他模块无需包含 `main.h`。

## 5. 文件之间怎样建立联系

### 5.1 同一个函数，声明和定义分别写在哪里？

[GradeRecord.h](../GradeRecord.h) 的类定义中有这一行：

```cpp
double calculateGrade(const Course& course) const;
```

未来 `GradeRecord.cpp` 将包含以下项目头，并在类外给这个函数写定义。这里仅展示定义开头，省略函数体。

```cpp
#include "GradeRecord.h"
#include "Student.h"
#include "Course.h"

double GradeRecord::calculateGrade(const Course& course) const
// 后接函数体
```

`GradeRecord::` 指明函数属于哪个类。参数类型和末尾的 `const` 必须和头文件匹配。这样编译器才能把这段定义和类里的声明对应起来。

### 5.2 为什么 GradeManager.cpp 能调用 GradeRecord 的函数？

```text
GradeManager.cpp  →  包含 GradeManager.h  →  包含 GradeRecord.h
GradeRecord.cpp   ──────────────────────→  包含 GradeRecord.h
```

两份源文件都能读到同一份声明。管理器找到可修改的成绩对象后，可以通过 `record.updateScores(homework, midterm, finalExam)` 调用它的方法。`record` 决定修改哪条记录，三个参数传入新分数，`bool` 返回值告诉管理器修改是否成功。函数体由 `GradeRecord.cpp` 提供，链接过程见第 7 节。

### 5.3 已有头文件的直接依赖

| 头文件 | 标准头 | 项目头或前置声明 |
|---|---|---|
| `Student.h`、`Course.h` | `<string>` | 无 |
| `GradeRecord.h` | `<string>` | `class Course;` |
| `GradeManager.h` | `<cstddef>`、`<string>`、`<vector>` | 包含 `Course.h`、`GradeRecord.h`、`Student.h` |
| `Menu.h`、`Persistence.h` | `<string>` | `class GradeManager;` |

`GradeRecord.h` 声明 `double calculateGrade(const Course& course) const;`。引用参数只需编译器认识 `Course` 这个类型名。未来函数体要调用 `course.getFinalWeight()` 时，需要包含 `Course.h`，让编译器看到该成员的声明。`GradeManager` 按值持有三种实体的集合，在本项目的 C++11 环境中直接包含三个完整类定义。

每个头文件都有独立的 Include Guard。例如同一个源文件先包含 `GradeRecord.h`，再通过 `GradeManager.h` 间接包含它，宏 `GRADE_RECORDS_GRADERECORD_H` 会使第二次包含跳过已经读过的类定义。

### 5.4 七个源文件预计包含哪些项目头？

| 源文件 | 预计直接包含 |
|---|---|
| `Student.cpp`、`Course.cpp` | 分别包含自己的 `Student.h`、`Course.h` |
| `GradeRecord.cpp` | `GradeRecord.h`、`Student.h`、`Course.h` |
| `GradeManager.cpp` | `GradeManager.h`，其中已包含三个实体头 |
| `Persistence.cpp` | `Persistence.h`、`GradeManager.h` |
| `Menu.cpp` | `Menu.h`、`GradeManager.h`、`Persistence.h` |
| `main.cpp` | `GradeManager.h`、`Menu.h` |

`#include` 让编译器看到声明。调用方通过参数传入数据，通过返回值或输出引用取得结果。每个 `.cpp` 单独编译，源文件之间避免 `#include` 对方的 `.cpp`。

## 6. 谁持有对象，谁借用数据

`main` 中的局部变量 `manager` 拥有三个集合。下面用两名学生、两门课程和三条记录示意内存中的对象。样例只展示关联字段。

```text
GradeManager manager
├── students  · std::vector<Student>
│   ├── Student      S001
│   └── Student      S002
├── courses   · std::vector<Course>
│   ├── Course       CS101
│   └── Course       MA101
└── records   · std::vector<GradeRecord>
    ├── GradeRecord  S001 + CS101
    ├── GradeRecord  S001 + MA101
    └── GradeRecord  S002 + CS101
```

`S001` 在 `students` 中只出现一次，却能关联两条记录。同理，两条 `CS101` 记录共用一门课程。管理器与集合之间体现了组合（Composition），记录与学生、课程之间通过 ID 建立关联。

一条记录用两个 ID 建立关联。`record.calculateGrade(course)` 由记录提供分数，参数 `course` 提供当前权重。已有匹配的两个对象时，可以直接计算单条总评。若要计算课程平均分，`GradeManager::calculateCourseAverage` 负责查找课程、汇总多条记录的总评，再通过 `double& result` 交回结果。

[GradeManager.h](../GradeManager.h) 提供三种数据访问方式。

| 函数 | 返回类型 | 调用方拿到什么 |
|---|---|---|
| `findStudent(...)` | `const Student*` | 指向管理器中已有学生的只读指针。找不到时返回 `nullptr`。 |
| `getRecordsByStudent(...)` | `std::vector<GradeRecord>` | 匹配记录的独立副本。修改副本不会改变管理器中的记录。 |
| `getStudents()` | `const std::vector<Student>&` | 内部学生集合的只读引用，访问时无需复制整个集合。 |

`vector` 扩容、删除元素或加载时整体替换数据，都可能使指向元素的旧指针失效。需要跨修改保留的信息先复制，修改后再查找。`main` 中的管理器离开作用域时，三个集合及其元素随之销毁。

## 7. 从声明到可执行文件

以 `updateScores` 为例，下面是源文件交付后的编译与链接关系。目标文件名用于说明中间步骤，[build.bat](../build.bat) 通过一次 g++ 命令完成构建。

```text
              GradeRecord.h
          声明 updateScores()
               ▲         ▲
               │         │
       编写调用时可见    定义函数时可见
               │         │
               │         │
GradeManager.cpp         GradeRecord.cpp
  调用 updateScores()      定义 updateScores()
               │         │
               ▼         ▼
GradeManager.o           GradeRecord.o
               │         │
               └────┬────┘
                    │
                 链接器  ← 其余五个源文件的目标代码
                    │
                    ▼
             GradeRecords.exe
```

- 头文件检查使用 `-fsyntax-only`，能验证声明和依赖，无需生成可执行文件。
- D0 阶段缺少七个源文件，`build.bat` 在读取源文件时失败。脚本通过 `exit /b %errorlevel%` 将失败码传给调用者。
- 当调用方能看到正确声明，编译器可以检查参数。若程序调用了该函数，但所有参与链接的目标代码都没有匹配的定义，链接器会报告缺失的符号。

## 8. 答辩自测

第 1 节展示文件依赖。下图按设计展示运行时的调用和数据归属。箭头表示函数调用，树枝表示对象持有的成员。

```text
main.cpp（C）创建一个空的 GradeManager 对象 manager
    │
    └──→ Menu::run(manager, dataDirectory)  [Menu.cpp · B]
           │
           ├──→ manager 的业务函数（增删改查、统计）
           │
           ├──→ Persistence::saveData(manager, directory)
           │      保存时读取传入的 manager      [Persistence.cpp · A]
           │
           └──→ Persistence::loadData(manager, directory)
                  加载成功后替换 manager 的数据  [Persistence.cpp · A]

同一个 manager（GradeManager · C）按值持有三个集合
├── std::vector<Student>      students
├── std::vector<Course>       courses
└── std::vector<GradeRecord>  records
```

先按层次回忆整个项目，再合上文档画出四个类与两个命名空间，再尝试回答以下问题。

1. 哪个对象持有全部成绩？一条记录如何关联学生和课程？
2. 为什么 `GradeRecord.h` 可以前置声明 `Course`，而计算总评的函数体需要看到 `Course.h`？
3. 给定一条记录和一门课，怎样计算单条总评？改为课程平均分时，谁负责汇总？
4. 保存与加载的管理器参数为什么相差一个 `const`？
5. C 手里只有 B 的头文件时，能检查哪些代码？缺少函数定义会在哪一步暴露？

**集成后复核**　制作正式类图或引用到报告前，对照真实源文件核对直接包含关系、辅助函数、调用方向和完整构建结果。公共接口和行为以冻结头文件及团队确认的规范为准。
