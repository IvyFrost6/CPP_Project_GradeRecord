#include "Student.h"
#include "Course.h"
#ifndef A_ENTITIES_ONLY
#include "GradeManager.h"
#include "Persistence.h"
#include <cerrno>
#include <cstdio>
#include <direct.h>
#include <fstream>
#include <iterator>
#include <share.h>
#include <sys/stat.h>
#include <io.h>
#endif

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

#ifdef NDEBUG
#error "Member A tests require assertions"
#endif

namespace {
const double nanValue = std::numeric_limits<double>::quiet_NaN();
const double infinity = std::numeric_limits<double>::infinity();
const std::string badIds[] = {"", "A B", " A", "X@", "A|B", "\xC3\xA9"};
const std::string badNames[] = {"", "   ", "A|B", "A\nB", "\rAlice", "Bob\t",
                                "\x7f", std::string("A\0B", 3)};

void expectBadStudent(const std::string& id, const std::string& name) {
    try {
        Student student(id, name);
        assert(false && "Invalid student accepted");
    } catch (const std::invalid_argument&) {}
}

void expectBadCourse(const std::string& id, const std::string& name, double credits,
                     double h, double m, double f) {
    try {
        Course course(id, name, credits, h, m, f);
        assert(false && "Invalid course accepted");
    } catch (const std::invalid_argument&) {}
}

void checkCourse(const Course& c, const std::string& name, double credits,
                 double h, double m, double f) {
    assert(c.getId() == "01_C-x" && c.getName() == name);
    assert(c.getCredits() == credits);
    assert(std::abs(c.getHomeworkWeight() - h) < 1e-12);
    assert(std::abs(c.getMidtermWeight() - m) < 1e-12);
    assert(std::abs(c.getFinalWeight() - f) < 1e-12);
}

const double badWeights[][3] = {
    {0.4, 0.4, 0.5}, {0, 0, 0}, {0.2, 0.3, 0.500002}, {0.2, 0.3, 0.499998},
    {-0.1, 0.6, 0.5}, {0.6, -0.1, 0.5}, {0.5, 0.6, -0.1},
    {1.0000005, 0, 0}, {0, 1.0000005, 0}, {0, 0, 1.0000005},
    {nanValue, 0.3, 0.7}, {0.3, nanValue, 0.7}, {0.3, 0.7, nanValue},
    {infinity, 0, 0}, {0, infinity, 0}, {0, 0, infinity}
};

void TA01() {
    const Student s("001", "  Alice Smith  ");
    assert(s.getId() == "001" && s.getName() == "Alice Smith");
    const Student other("A_b-9", "Bob");
    assert(other.getId() == "A_b-9");
}

void TA02() {
    for (const auto& id : badIds) {
        assert(!Student::isValidId(id));
        expectBadStudent(id, "Alice");
    }
    for (const auto& name : badNames) {
        assert(!Student::isValidName(name));
        expectBadStudent("001", name);
    }
}

void TA03() {
    Student s("001", "Alice");
    bool ok = s.updateName("  Alice Brown ");
    assert(ok && s.getId() == "001" && s.getName() == "Alice Brown");
}

void TA04() {
    Student s("001", "Alice");
    for (const auto& name : badNames) {
        bool ok = s.updateName(name);
        assert(!ok && s.getId() == "001" && s.getName() == "Alice");
    }
}

void TA05() {
    Course c("01_C-x", "  C++ Programming ", 3, 0.2, 0.3, 0.5);
    checkCourse(c, "C++ Programming", 3, 0.2, 0.3, 0.5);
    bool ok = c.updateName(" Modern C++ ");
    assert(ok);
    checkCourse(c, "Modern C++", 3, 0.2, 0.3, 0.5);
}

void TA06() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    for (const auto& id : badIds) {
        assert(!Course::isValidId(id));
        expectBadCourse(id, "Math", 3, 0.2, 0.3, 0.5);
    }
    for (const auto& name : badNames) {
        assert(!Course::isValidName(name));
        expectBadCourse("01_C-x", name, 3, 0.2, 0.3, 0.5);
        bool ok = c.updateName(name);
        assert(!ok);
        checkCourse(c, "Math", 3, 0.2, 0.3, 0.5);
    }
    const double badCredits[] = {0, -1, nanValue, infinity, -infinity};
    for (double value : badCredits) {
        assert(!Course::isValidCredits(value));
        expectBadCourse("01_C-x", "Math", value, 0.2, 0.3, 0.5);
        bool ok = c.updateCredits(value);
        assert(!ok);
        checkCourse(c, "Math", 3, 0.2, 0.3, 0.5);
    }
    for (const auto& w : badWeights) {
        expectBadCourse("01_C-x", "Math", 3, w[0], w[1], w[2]);
    }
}

void TA07() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    const double validCredits[] = {4, 0.5};
    for (double value : validCredits) {
        bool ok = c.updateCredits(value);
        assert(ok);
        checkCourse(c, "Math", value, 0.2, 0.3, 0.5);
    }
}

void TA08() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    const double weights[][3] = {{0.3, 0.3, 0.4}, {0, 0, 1}, {1, 0, 0}, {0, 1, 0},
                                 {0.2, 0.3, 0.5000005}, {0.2, 0.3, 0.4999995}};
    for (const auto& w : weights) {
        bool ok = c.updateWeights(w[0], w[1], w[2]);
        assert(ok);
        checkCourse(c, "Math", 3, w[0], w[1], w[2]);
    }
}

void TA09() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    for (const auto& w : badWeights) {
        assert(!Course::areValidWeights(w[0], w[1], w[2]));
        bool ok = c.updateWeights(w[0], w[1], w[2]);
        assert(!ok);
        checkCourse(c, "Math", 3, 0.2, 0.3, 0.5);
    }
}

#ifndef A_ENTITIES_ONLY
using std::string;

// A new directory per run prevents stale data from affecting the tests.
string testDirectory() {
    if (_mkdir("tests/output") != 0) assert(errno == EEXIST);
    for (int i = 0; ; ++i) {
        string dir = "tests/output/A_" + std::to_string(i);
        if (_mkdir(dir.c_str()) == 0) return dir;
        assert(errno == EEXIST);
    }
}

void writeText(const string& path, const string& text) {
    std::ofstream file(path, std::ios::binary);
    file << text;
    file.close();
    assert(file.good());
}

string readText(const string& path) {
    std::ifstream file(path, std::ios::binary);
    assert(file);
    return string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

GradeManager sample() {
    GradeManager m;
    bool ok = m.addStudent("001", "Alice Smith") && m.addStudent("002", "Bob") &&
              m.addCourse("C1", "Modern C++", 3.123456789012345, 0.2, 0.3, 0.5) &&
              m.addGradeRecord("001", "C1", 90.12345678901234, 82.5, 99);
    assert(ok);
    return m;
}

// Check every stored field, including exact round-trip values.
void checkSample(const GradeManager& m) {
    const auto& students = m.getStudents();
    assert(students.size() == 2 && students[0].getId() == "001" &&
           students[0].getName() == "Alice Smith" && students[1].getId() == "002" &&
           students[1].getName() == "Bob");
    assert(m.getCourses().size() == 1 && m.getGradeRecords().size() == 1);
    const Course& c = m.getCourses()[0];
    assert(c.getId() == "C1" && c.getName() == "Modern C++" &&
           c.getCredits() == 3.123456789012345 && c.getHomeworkWeight() == 0.2 &&
           c.getMidtermWeight() == 0.3 && c.getFinalWeight() == 0.5);
    const GradeRecord& r = m.getGradeRecords()[0];
    assert(r.getStudentId() == "001" && r.getCourseId() == "C1" &&
           r.getHomeworkScore() == 90.12345678901234 &&
           r.getMidtermScore() == 82.5 && r.getFinalScore() == 99);
}

const string header = "GRADE_RECORDS_V1\n[STUDENTS]\n";
const string student = "S001|Alice\n";
const string course = "CS|Programming|3|0.2|0.3|0.5\n";
const string record = "S001|CS|90|80|95\n";
const string courses = header + student + "[COURSES]\n";
const string records = courses + course + "[GRADE_RECORDS]\n";
const string valid = records + record + "[END]\n";

void TA10(const string& dir) {
    GradeManager m;
    bool ok = m.addStudent("old", "Old");
    assert(ok);
    ok = Persistence::saveData(sample(), dir);
    assert(ok);
    ok = Persistence::loadData(m, dir);
    assert(ok);
    checkSample(m);
    ok = Persistence::saveData(GradeManager(), dir);
    assert(ok);
    ok = Persistence::loadData(m, dir);
    assert(ok && m.getStudents().empty() && m.getCourses().empty() &&
           m.getGradeRecords().empty());

    string crlf;
    for (char ch : valid) {
        if (ch == '\n') crlf += '\r';
        crlf += ch;
    }
    const string formats[] = {valid, crlf, valid.substr(0, valid.size() - 1)};
    for (const string& text : formats) {
        writeText(dir + "/gradesystem.txt", text);
        ok = Persistence::loadData(m, dir);
        assert(ok && m.getGradeRecords().size() == 1 &&
               m.getGradeRecords()[0].getHomeworkScore() == 90);
    }
}

void rejectLoad(const string& dir) {
    GradeManager m = sample();
    bool ok = Persistence::loadData(m, dir);
    assert(!ok);
    checkSample(m);
}

void TA11(const string& dir) {
    rejectLoad(dir);
    const string suffix = "[COURSES]\n" + course + "[GRADE_RECORDS]\n" + record + "[END]\n";
    const string badFiles[] = {
        "", "\n\n", "GRADE_RECORDS_V2\n" + valid.substr(valid.find("[STUDENTS]")),
        header + "[END]", header + "[STUDENTS]\n" + student + suffix,
        header + "[GRADE_RECORDS]\n[COURSES]\n[END]",
        header + "S001|Alice|\n" + suffix, header + "S001||Alice\n" + suffix,
        header + "S001|\n" + suffix, header + student + student + suffix,
        header + "bad id|Alice\n[COURSES]\n[GRADE_RECORDS]\n[END]",
        courses + course + course + "[GRADE_RECORDS]\n[END]",
        courses + "CS|C|0|0.2|0.3|0.5\n[GRADE_RECORDS]\n[END]",
        courses + "CS|C|3|0.2|0.3|0.7\n[GRADE_RECORDS]\n[END]",
        courses + "CS|C|3|0.2|0.3|0.5|\n[GRADE_RECORDS]\n[END]",
        records + record + record + "[END]", records + record,
        records + "S002|CS|90|80|95\n[END]", records + "S001|XX|90|80|95\n[END]",
        records + "S001|CS|90|80\n[END]", valid + "junk", valid + "[END]"
    };
    const string path = dir + "/gradesystem.txt";
    for (const string& text : badFiles) {
        writeText(path, text);
        rejectLoad(dir);
    }
    const string badScores[] = {"90abc", "NaN", "Inf", "-1", "101", "", "90 "};
    for (const string& score : badScores) {
        writeText(path, records + "S001|CS|" + score + "|80|95\n[END]");
        rejectLoad(dir);
    }
    writeText(path, valid);
    std::FILE* lock = _fsopen(path.c_str(), "rb", _SH_DENYRW);
    assert(lock);
    rejectLoad(dir);
    std::fclose(lock);
}

void checkBackupCleanupFailure(const string& dir) {
    const string target = dir + "/gradesystem.txt";
    const string backup = dir + "/gradesystem.bak";
    writeText(target, valid);
    // Windows preserves the read-only attribute on rename, blocking deletion.
    int changed = _chmod(target.c_str(), _S_IREAD);
    assert(changed == 0);
    bool ok = Persistence::saveData(sample(), dir);
    assert(ok && readText(backup) == valid);
    GradeManager loaded;
    ok = Persistence::loadData(loaded, dir);
    assert(ok);
    checkSample(loaded);
    changed = _chmod(backup.c_str(), _S_IREAD | _S_IWRITE);
    assert(changed == 0);
}

void TA12(const string& dir) {
    const string target = dir + "/gradesystem.txt";
    const string tmp = dir + "/gradesystem.tmp";
    const string backup = dir + "/gradesystem.bak";
    GradeManager m = sample();
    bool ok = Persistence::saveData(m, dir + "/missing");
    assert(!ok);
    writeText(target, valid);
    std::FILE* lock = _fsopen(target.c_str(), "rb", _SH_DENYRW);
    assert(lock);
    ok = Persistence::saveData(m, dir);
    std::fclose(lock);
    assert(!ok && readText(target) == valid);

    writeText(tmp, "locked");
    lock = _fsopen(tmp.c_str(), "rb", _SH_DENYRW);
    assert(lock);
    ok = Persistence::saveData(m, dir);
    std::fclose(lock);
    assert(!ok && readText(target) == valid && readText(tmp) == "locked");
    writeText(backup, "keep");
    ok = Persistence::saveData(m, dir);
    assert(!ok && readText(target) == valid && readText(backup) == "keep" &&
           readText(tmp) == "locked");
    checkSample(m);
}
#endif
}

#ifdef A_RENAME_LOCK_TEST
// MinGW -Wl,--wrap=rename lets us lock the source just before the real rename.
// The operating system decides the outcome. No return code is simulated.
extern "C" int __real_rename(const char*, const char*);
static bool lockTemp = false;
static bool lockBackup = false;
static int failedRenames = 0;

extern "C" int __wrap_rename(const char* from, const char* to) {
    const string path(from);
    const string suffix = path.substr(path.size() - 4);
    if (!((lockTemp && suffix == ".tmp") || (lockBackup && suffix == ".bak")))
        return __real_rename(from, to);

    std::FILE* file = _fsopen(from, "rb", _SH_DENYRW);
    assert(file);
    int result = __real_rename(from, to);
    std::fclose(file);
    assert(result != 0);
    ++failedRenames;
    return result;
}

static void checkRollback(bool blockRestore) {
    const string dir = testDirectory();
    const string target = dir + "/gradesystem.txt";
    const string backup = dir + "/gradesystem.bak";
    writeText(target, valid);
    failedRenames = 0;
    lockTemp = true;
    lockBackup = blockRestore;
    bool saved = Persistence::saveData(sample(), dir);
    lockTemp = lockBackup = false;
    assert(!saved && failedRenames == (blockRestore ? 2 : 1));
    if (blockRestore) {
        assert(!std::ifstream(target) && readText(backup) == valid);
        saved = Persistence::saveData(sample(), dir);
        assert(!saved && readText(backup) == valid);
    } else {
        assert(readText(target) == valid && !std::ifstream(backup));
    }
}
#endif

int main() {
    TA01(); std::cout << "TA01 PASS" << std::endl;
    TA02(); std::cout << "TA02 PASS" << std::endl;
    TA03(); std::cout << "TA03 PASS" << std::endl;
    TA04(); std::cout << "TA04 PASS" << std::endl;
    TA05(); std::cout << "TA05 PASS" << std::endl;
    TA06(); std::cout << "TA06 PASS" << std::endl;
    TA07(); std::cout << "TA07 PASS" << std::endl;
    TA08(); std::cout << "TA08 PASS" << std::endl;
    TA09(); std::cout << "TA09 PASS" << std::endl;
#ifndef A_ENTITIES_ONLY
    TA10(testDirectory()); std::cout << "TA10 PASS" << std::endl;
    TA11(testDirectory()); std::cout << "TA11 PASS" << std::endl;
    TA12(testDirectory());
    checkBackupCleanupFailure(testDirectory());
    std::cout << "TA12 missing directory, locks, leftover backup, cleanup failure PASS\n";
#ifdef A_RENAME_LOCK_TEST
    checkRollback(false);
    checkRollback(true);
    std::cout << "TA12 failed temp rename and failed restore PASS\n";
#else
    std::cout << "TA12 failed temp rename and failed restore NOT RUN\n";
#endif
#endif
    return 0;
}
