#include "Menu.h"
#include "GradeManager.h"
#include "Persistence.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using std::cin;
using std::cout;
using std::cerr;
using std::string;

bool readLine(const string& prompt, string& line) {
    cout << prompt;
    return static_cast<bool>(std::getline(cin, line));
}

// Invalid input retries locally. A failed stream ends the whole session.
int readChoice(int minimum, int maximum) {
    string line;
    while (readLine("Enter your choice: ", line)) {
        std::istringstream input(line);
        int choice;
        char extra;
        if (input >> choice && !(input >> extra)
                && choice >= minimum && choice <= maximum) {
            return choice;
        }
        cerr << "[ERROR] Invalid menu option.\n";
    }
    return -1;
}

bool confirm(const string& question) {
    string line;
    while (readLine(question + " (Y/N): ", line)) {
        if (line == "Y" || line == "y") {
            return true;
        }
        if (line == "N" || line == "n") {
            cout << "[INFO] Operation cancelled.\n";
            return false;
        }
        cerr << "[ERROR] Enter Y or N.\n";
    }
    return false;
}

bool readId(bool student, string& id) {
    while (readLine(student ? "Student ID: " : "Course ID: ", id)) {
        if (student ? Student::isValidId(id) : Course::isValidId(id)) {
            return true;
        }
        cerr << "[ERROR] Use letters, numbers, underscores or hyphens for the ID.\n";
    }
    return false;
}

bool readName(bool student, string& name) {
    while (readLine(student ? "Student name: " : "Course name: ", name)) {
        if (student ? Student::isValidName(name) : Course::isValidName(name)) {
            const string::size_type first = name.find_first_not_of(' ');
            if (first != string::npos) {
                name = name.substr(first, name.find_last_not_of(' ') - first + 1);
                return true;
            }
        }
        cerr << "[ERROR] Enter a non-empty name without '|' or control characters.\n";
    }
    return false;
}

bool readNumber(const string& prompt, double& value) {
    string line;
    while (readLine(prompt, line)) {
        std::istringstream input(line);
        char extra;
        if (input >> value && !(input >> extra) && std::isfinite(value)) {
            return true;
        }
        cerr << "[ERROR] Enter a finite number.\n";
    }
    return false;
}

bool readCredits(double& credits) {
    while (readNumber("Credits: ", credits)) {
        if (Course::isValidCredits(credits)) {
            return true;
        }
        cerr << "[ERROR] Credits must be positive.\n";
    }
    return false;
}

bool readScore(const string& prompt, double& score) {
    while (readNumber(prompt, score)) {
        if (GradeRecord::isValidScore(score)) {
            return true;
        }
        cerr << "[ERROR] Score must be between 0 and 100.\n";
    }
    return false;
}

bool readPercentage(const string& prompt, double& weight) {
    double percent;
    while (readNumber(prompt, percent)) {
        if (percent >= 0 && percent <= 100) {
            weight = percent / 100.0;
            return true;
        }
        cerr << "[ERROR] Percentage must be between 0 and 100.\n";
    }
    return false;
}

bool readWeights(double& homework, double& midterm, double& finalExam) {
    while (readPercentage("Homework weight (%): ", homework)
            && readPercentage("Midterm weight (%): ", midterm)
            && readPercentage("Final exam weight (%): ", finalExam)) {
        if (Course::areValidWeights(homework, midterm, finalExam)) {
            return true;
        }
        cerr << "[ERROR] Grading weights must total 100%. Enter all three again.\n";
    }
    return false;
}

void showWeights(double homework, double midterm, double finalExam) {
    cout << "Homework " << homework * 100 << "% | Midterm " << midterm * 100
         << "% | Final " << finalExam * 100 << "%\n";
}

void showCourse(const Course& course) {
    cout << course.getId() << " - " << course.getName()
         << " | Credits: " << course.getCredits() << " | ";
    showWeights(course.getHomeworkWeight(), course.getMidtermWeight(),
                course.getFinalWeight());
}

void showScores(const GradeRecord& record) {
    cout << "Homework " << record.getHomeworkScore()
         << " | Midterm " << record.getMidtermScore()
         << " | Final " << record.getFinalScore();
}

// Only successful mutations set the flag. A failed operation must not clear it.
void reportChange(bool success, const string& message, bool& dirty) {
    if (success) {
        dirty = true;
        cout << "[OK] " << message << '\n';
    } else {
        cerr << "[ERROR] Could not apply the change.\n";
    }
}

void manageStudents(GradeManager& manager, int choice, bool& dirty) {
    if (choice == 4) {
        if (manager.getStudents().empty()) {
            cout << "[INFO] No students.\n";
        }
        for (const Student& student : manager.getStudents()) {
            cout << student.getId() << " - " << student.getName() << '\n';
        }
        return;
    }

    string id, name;
    if (!readId(true, id)) {
        return;
    }
    const Student* student = manager.findStudent(id);
    if (choice == 1) {
        if (student) {
            cerr << "[ERROR] Student ID already exists.\n";
        } else if (readName(true, name)) {
            reportChange(manager.addStudent(id, name), "Student added.", dirty);
        }
        return;
    }
    if (!student) {
        cerr << "[ERROR] Student not found.\n";
        return;
    }
    cout << id << " - " << student->getName() << '\n';
    if (choice == 2) {
        if (readName(true, name)) {
            reportChange(manager.updateStudentName(id, name),
                         "Student name updated to " + name + ".", dirty);
        }
    } else {
        cerr << "[WARNING] This will also delete " << manager.countStudentRecords(id)
             << " grade record(s).\n";
        if (confirm("Delete student " + id + "?")) {
            reportChange(manager.deleteStudent(id), "Student deleted.", dirty);
        }
    }
}

void manageCourses(GradeManager& manager, int choice, bool& dirty) {
    if (choice == 6) {
        if (manager.getCourses().empty()) {
            cout << "[INFO] No courses.\n";
        }
        for (const Course& course : manager.getCourses()) {
            showCourse(course);
        }
        return;
    }

    string id, name;
    double credits, homework, midterm, finalExam;
    if (!readId(false, id)) {
        return;
    }
    const Course* course = manager.findCourse(id);
    if (choice == 1) {
        if (course) {
            cerr << "[ERROR] Course ID already exists.\n";
        } else if (readName(false, name) && readCredits(credits)
                   && readWeights(homework, midterm, finalExam)) {
            reportChange(manager.addCourse(id, name, credits, homework, midterm, finalExam),
                         "Course added.", dirty);
        }
        return;
    }
    if (!course) {
        cerr << "[ERROR] Course not found.\n";
        return;
    }
    showCourse(*course);
    switch (choice) {
    case 2:
        if (readName(false, name)) {
            reportChange(manager.updateCourseName(id, name),
                         "Course name updated to " + name + ".", dirty);
        }
        break;
    case 3:
        if (readCredits(credits)) {
            const bool updated = manager.updateCourseCredits(id, credits);
            reportChange(updated, "Credits updated.", dirty);
            if (updated) {
                cout << "New credits: " << credits << '\n';
            }
        }
        break;
    case 4:
        if (readWeights(homework, midterm, finalExam)) {
            cout << "New weights: ";
            showWeights(homework, midterm, finalExam);
            cerr << "[WARNING] Affected grade records: " << manager.countCourseRecords(id) << '\n';
            if (confirm("Apply new weights?")) {
                reportChange(manager.updateCourseWeights(id, homework, midterm, finalExam),
                             "Grading weights updated.", dirty);
            }
        }
        break;
    case 5:
        cerr << "[WARNING] This will also delete " << manager.countCourseRecords(id)
             << " grade record(s).\n";
        if (confirm("Delete course " + id + "?")) {
            reportChange(manager.deleteCourse(id), "Course deleted.", dirty);
        }
        break;
    }
}

void manageGrades(GradeManager& manager, int choice, bool& dirty) {
    string studentId, courseId;
    if (!readId(true, studentId)) {
        return;
    }
    if (!manager.findStudent(studentId)) {
        cerr << "[ERROR] Student not found.\n";
        return;
    }
    if (!readId(false, courseId)) {
        return;
    }
    if (!manager.findCourse(courseId)) {
        cerr << "[ERROR] Course not found.\n";
        return;
    }
    const GradeRecord* record = manager.findGradeRecord(studentId, courseId);
    if (record) {
        cout << studentId << " / " << courseId << " | ";
        showScores(*record);
        cout << '\n';
    }
    if (choice == 2) {
        if (!record) {
            cerr << "[ERROR] Grade record not found.\n";
        } else {
            cerr << "[WARNING] This will delete the selected grade record.\n";
            if (confirm("Delete this grade record?")) {
                reportChange(manager.deleteGradeRecord(studentId, courseId),
                             "Grade record deleted.", dirty);
            }
        }
        return;
    }
    if (record && !confirm("Update this grade record?")) {
        return;
    }
    double homework, midterm, finalExam;
    if (readScore("Homework score: ", homework)
            && readScore("Midterm score: ", midterm)
            && readScore("Final exam score: ", finalExam)) {
        if (record) {
            reportChange(manager.updateGradeRecord(studentId, courseId, homework, midterm, finalExam),
                         "Grade record updated.", dirty);
        } else {
            reportChange(manager.addGradeRecord(studentId, courseId, homework, midterm, finalExam),
                         "Grade record added.", dirty);
        }
    }
}

void showAverage(const GradeManager& manager, const string& id,
                 bool byStudent, double totalCredits) {
    double average;
    const bool ok = byStudent ? manager.calculateStudentAverage(id, average)
                              : manager.calculateCourseAverage(id, average);
    if (!ok || !std::isfinite(average) || !std::isfinite(totalCredits)) {
        cerr << "[ERROR] Could not calculate the average.\n";
        return;
    }
    if (byStudent) {
        cout << "Total credits: " << totalCredits << "\nStudent weighted average: ";
    } else {
        cout << "Course average: ";
    }
    cout << average << '\n';
}

void searchOrAverage(const GradeManager& manager, bool byStudent, bool statistics) {
    string id;
    if (!readId(byStudent, id)) {
        return;
    }
    // The selected object stays the same throughout this read-only query.
    const Student* student = nullptr;
    const Course* course = nullptr;
    if (byStudent) {
        student = manager.findStudent(id);
        if (!student) {
            cerr << "[ERROR] Student not found.\n";
            return;
        }
        cout << "Student: " << id << " - " << student->getName() << '\n';
    } else {
        course = manager.findCourse(id);
        if (!course) {
            cerr << "[ERROR] Course not found.\n";
            return;
        }
        cout << "Course: " << id << " - " << course->getName() << '\n';
    }

    const std::vector<GradeRecord> records = byStudent
        ? manager.getRecordsByStudent(id) : manager.getRecordsByCourse(id);
    cout << "Records: " << records.size() << '\n';
    if (records.empty()) {
        cout << "[INFO] No grade records.\n";
        return;
    }

    double totalCredits = 0;
    for (const GradeRecord& record : records) {
        if (byStudent) {
            course = manager.findCourse(record.getCourseId());
        } else {
            student = manager.findStudent(record.getStudentId());
        }
        if (!course || !student) {
            cerr << "[ERROR] Grade record references a missing student or course.\n";
            return;
        }
        if (statistics) {
            if (byStudent) {
                totalCredits += course->getCredits();
            }
            continue;
        }
        const double overall = record.calculateGrade(*course);
        if (byStudent) {
            cout << course->getId() << " - " << course->getName();
        } else {
            cout << student->getId() << " - " << student->getName();
        }
        cout << " | ";
        showScores(record);
        cout << " | Overall " << overall << '\n';
    }

    if (statistics) {
        showAverage(manager, id, byStudent, totalCredits);
    }
}

void showCounts(const GradeManager& manager) {
    cout << "[OK] Loaded " << manager.getStudents().size() << " student(s), "
         << manager.getCourses().size() << " course(s), "
         << manager.getGradeRecords().size() << " grade record(s).\n";
}

// Both save commands must protect a file that could not be loaded at startup.
bool save(const GradeManager& manager, const string& directory,
          bool& dirty, bool& initialLoadFailed) {
    if (initialLoadFailed) {
        cerr << "[WARNING] Saving may overwrite data that could not be loaded at startup.\n";
        if (!confirm("Save anyway?")) {
            return false;
        }
    }
    if (!Persistence::saveData(manager, directory)) {
        cerr << "[ERROR] Save failed. Check the directory, permissions and leftover backups.\n";
        return false;
    }
    dirty = false;
    initialLoadFailed = false;
    cout << "[OK] Data saved.\n";
    return true;
}

void load(GradeManager& manager, const string& directory,
          bool& dirty, bool& initialLoadFailed) {
    if (dirty) {
        cerr << "[WARNING] Loading will replace your unsaved changes.\n";
        if (!confirm("Load saved data?")) {
            return;
        }
    }
    if (!Persistence::loadData(manager, directory)) {
        cerr << "[ERROR] Failed to load data. Current data unchanged.\n";
        return;
    }
    dirty = false;
    initialLoadFailed = false;
    showCounts(manager);
}

bool requestExit(const GradeManager& manager, const string& directory,
                 bool& dirty, bool& initialLoadFailed) {
    if (!dirty) {
        return true;
    }
    cerr << "[WARNING] You have unsaved changes.\n";
    cout << "1. Save and Exit\n2. Exit Without Saving\n3. Cancel\n";
    switch (readChoice(1, 3)) {
    case 1:
        return save(manager, directory, dirty, initialLoadFailed);
    case 2:
        return true;
    default:
        return false;
    }
}

int mainChoice() {
    cout << "\n=== Grade Records Management System ===\n"
         << "1. Manage Students\n2. Manage Courses\n3. Manage Grade Records\n"
         << "4. Search Grades\n5. Calculate Statistics\n6. Save / Load Data\n"
         << "0. Exit\n";
    return readChoice(0, 6);
}

int subChoice(int section) {
    int last = 2;
    switch (section) {
    case 1:
        cout << "\n--- Manage Students ---\n"
             << "1. Add Student\n2. Edit Student Name\n3. Delete Student\n4. List All Students\n";
        last = 4;
        break;
    case 2:
        cout << "\n--- Manage Courses ---\n"
             << "1. Add Course\n2. Edit Course Name\n3. Edit Course Credits\n"
             << "4. Edit Grading Weights\n5. Delete Course\n6. List All Courses\n";
        last = 6;
        break;
    case 3:
        cout << "\n--- Manage Grade Records ---\n"
             << "1. Record / Update Grade\n2. Delete Grade Record\n";
        break;
    case 4:
        cout << "\n--- Search Grades ---\n1. Search by Student\n2. Search by Course\n";
        break;
    case 5:
        cout << "\n--- Calculate Statistics ---\n"
             << "1. Student Weighted Average\n2. Course Average\n";
        break;
    case 6:
        cout << "\n--- Save / Load Data ---\n1. Save Data\n2. Load Data\n";
        break;
    }
    cout << "0. Back\n";
    return readChoice(0, last);
}
} // namespace

void Menu::run(GradeManager& manager, const std::string& dataDirectory) {
    bool hasUnsavedChanges = false;
    bool initialLoadFailed = !Persistence::loadData(manager, dataDirectory);
    if (initialLoadFailed) {
        std::cerr << "[WARNING] No saved data was loaded. Starting with an empty system.\n"
                  << "[WARNING] Check for existing data files before saving.\n";
    } else {
        showCounts(manager);
    }

    std::cout << std::fixed << std::setprecision(2);
    while (std::cin) {
        const int section = mainChoice();
        if (section < 0) {
            break;
        }
        if (section == 0) {
            if (requestExit(manager, dataDirectory, hasUnsavedChanges, initialLoadFailed)) {
                return;
            }
            continue;
        }
        while (std::cin) {
            const int choice = subChoice(section);
            if (choice <= 0) {
                break;
            }
            try {
                switch (section) {
                case 1:
                    manageStudents(manager, choice, hasUnsavedChanges);
                    break;
                case 2:
                    manageCourses(manager, choice, hasUnsavedChanges);
                    break;
                case 3:
                    manageGrades(manager, choice, hasUnsavedChanges);
                    break;
                case 4:
                case 5:
                    searchOrAverage(manager, choice == 1, section == 5);
                    break;
                case 6:
                    if (choice == 1) {
                        save(manager, dataDirectory, hasUnsavedChanges, initialLoadFailed);
                    } else {
                        load(manager, dataDirectory, hasUnsavedChanges, initialLoadFailed);
                    }
                    break;
                }
            } catch (const std::invalid_argument& error) {
                std::cerr << "[ERROR] " << error.what() << '\n';
            }
        }
    }
    if (hasUnsavedChanges) {
        std::cerr << "[WARNING] Input ended. Unsaved changes will be lost.\n";
    }
}
