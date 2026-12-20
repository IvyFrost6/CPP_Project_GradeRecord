#include "Persistence.h"
#include "GradeManager.h"

#include <cerrno>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <sys/stat.h>
#include <utility>
#include <vector>

namespace {
using std::string;

string fileBase(const string& directory) {
    const char last = directory.back();
    return directory + ((last == '/' || last == '\\') ? "" : "/") + "gradesystem";
}

enum FileState { Missing, Regular, Unsafe };

FileState inspect(const string& path) {
    struct stat info;
    if (stat(path.c_str(), &info) != 0)
        return errno == ENOENT ? Missing : Unsafe;
    return S_ISREG(info.st_mode) ? Regular : Unsafe;
}

bool writeFile(const GradeManager& manager, const string& path) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out.imbue(std::locale::classic());
    out << std::setprecision(std::numeric_limits<double>::max_digits10);
    out << "GRADE_RECORDS_V1\n\n[STUDENTS]\n";
    for (const Student& s : manager.getStudents())
        out << s.getId() << '|' << s.getName() << '\n';

    out << "\n[COURSES]\n";
    for (const Course& c : manager.getCourses()) {
        out << c.getId() << '|' << c.getName() << '|' << c.getCredits() << '|'
            << c.getHomeworkWeight() << '|' << c.getMidtermWeight() << '|'
            << c.getFinalWeight() << '\n';
    }
    out << "\n[GRADE_RECORDS]\n";
    for (const GradeRecord& r : manager.getGradeRecords()) {
        out << r.getStudentId() << '|' << r.getCourseId() << '|'
            << r.getHomeworkScore() << '|' << r.getMidtermScore() << '|'
            << r.getFinalScore() << '\n';
    }
    out << "\n[END]\n";
    out.flush();
    out.close();
    return out.good();
}

bool number(const string& field, double& value) {
    std::istringstream input(field);
    input.imbue(std::locale::classic());
    input >> std::noskipws >> value;
    return !input.fail() && input.eof() && std::isfinite(value);
}

enum Section { Version, StudentHeader, Students, Courses, Records, End };

bool addRow(GradeManager& temp, Section section, const string& line) {
    if (line.back() == '|') return false;
    std::istringstream row(line);
    std::vector<string> fields;
    string field;
    while (std::getline(row, field, '|')) {
        if (field.empty() || fields.size() == 6) return false;
        fields.push_back(field);
    }
    if (section == Students)
        return fields.size() == 2 && temp.addStudent(fields[0], fields[1]);

    double h, m, f, credits;
    if (section == Courses) {
        return fields.size() == 6 && number(fields[2], credits) &&
               number(fields[3], h) && number(fields[4], m) && number(fields[5], f) &&
               temp.addCourse(fields[0], fields[1], credits, h, m, f);
    }
    return fields.size() == 5 && number(fields[2], h) &&
           number(fields[3], m) && number(fields[4], f) &&
           temp.addGradeRecord(fields[0], fields[1], h, m, f);
}

bool readFile(std::istream& input, GradeManager& temp) {
    Section section = Version;
    string line;
    while (std::getline(input, line)) {
        // Only remove the CR in a CRLF pair.
        if (!input.eof() && !line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        if (section == Version && line == "GRADE_RECORDS_V1") section = StudentHeader;
        else if (section == StudentHeader && line == "[STUDENTS]") section = Students;
        else if (section == Students && line == "[COURSES]") section = Courses;
        else if (section == Courses && line == "[GRADE_RECORDS]") section = Records;
        else if (section == Records && line == "[END]") section = End;
        else if (section == Version || section == StudentHeader || section == End ||
                 !addRow(temp, section, line)) return false;
    }
    return section == End && input.eof() && !input.bad();
}
}

bool Persistence::saveData(const GradeManager& manager, const std::string& directory) {
    if (directory.empty() || directory.find('\0') != string::npos) return false;
    const string base = fileBase(directory);
    const string target = base + ".txt", backup = base + ".bak", tmp = base + ".tmp";
    if (inspect(backup) != Missing) return false;
    const FileState original = inspect(target);
    if (original == Unsafe || inspect(tmp) == Unsafe || !writeFile(manager, tmp))
        return false;

    if (original == Regular && std::rename(target.c_str(), backup.c_str()) != 0)
        return false;
    if (std::rename(tmp.c_str(), target.c_str()) != 0) {
        // If restoration also fails, leave the backup for manual recovery.
        if (original == Regular) std::rename(backup.c_str(), target.c_str());
        return false;
    }
    // The new file is committed even if backup cleanup fails.
    if (original == Regular) std::remove(backup.c_str());
    return true;
}

bool Persistence::loadData(GradeManager& manager, const std::string& directory) {
    if (directory.empty() || directory.find('\0') != string::npos) return false;
    const string target = fileBase(directory) + ".txt";
    if (inspect(target) != Regular) return false;
    std::ifstream input(target, std::ios::binary);
    if (!input) return false;
    GradeManager temp;
    try {
        if (!readFile(input, temp)) return false;
    } catch (const std::invalid_argument&) {
        return false;
    } catch (const std::ios_base::failure&) {
        return false;
    }
    manager = std::move(temp);
    return true;
}
