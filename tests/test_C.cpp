#include "GradeManager.h"
#ifdef NDEBUG
#error GradeManager tests require assertions. Remove NDEBUG.
#endif

#include <cassert>
#include <cmath>
#include <iostream>
using namespace std;

//学生和课程能否正常添加、修改以及非法修改是否被拒绝
void testTC01()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    assert(manager.findStudent("S001") != nullptr);
    assert(manager.getStudents().size() == 1);
    assert(manager.findStudent("S001")->getName() == "Alice");
    success = manager.updateStudentName("S001", "Amy");
    assert(success);
    assert(manager.findStudent("S001")->getName() == "Amy");
    success = manager.updateStudentName("S001","");
    assert(!success);
    assert(manager.findStudent("S001")->getName() == "Amy");
    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    assert(manager.findCourse("CS101") != nullptr);
    assert(manager.getCourses().size() == 1);
    success = manager.updateCourseName("CS101", "CPP");
    assert(success);
    assert(manager.findCourse("CS101")->getName() == "CPP");
    success = manager.updateCourseCredits("CS101", -1);
    assert(!success);
    assert(manager.findCourse("CS101")->getCredits() == 3);

    cout << "TC01 PASS" << endl;
}

//重复添加会被拒绝，不会覆盖原有数据
void testTC02()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addStudent("S001", "Bob");
    assert(!success);
    assert(manager.getStudents().size() == 1);
    assert(manager.findStudent("S001")->getName() == "Alice");
    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addCourse("CS101", "Python", 4, 0.3, 0.3, 0.4);
    assert(!success);
    assert(manager.getCourses().size() == 1);
    assert(manager.findCourse("CS101")->getName() == "C++ Programming");
    assert(manager.findCourse("CS101")->getCredits() == 3);

    cout << "TC02 PASS" << endl;
}

//查询不存在对象返回空结果
void testTC03()
{
    GradeManager manager;

    assert(manager.findStudent("S999") == nullptr);
    assert(manager.findCourse("C999") == nullptr);
    assert(manager.findGradeRecord("S999", "C999") == nullptr);

    assert(manager.countStudentRecords("S999") == 0);
    assert(manager.countCourseRecords("C999") == 0);

    assert(manager.getRecordsByStudent("S999").empty());
    assert(manager.getRecordsByCourse("C999").empty());

    cout << "TC03 PASS" << endl;

}

//不存在的学生拒绝录入成绩
void testTC04()
{
    GradeManager manager;

    bool success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addGradeRecord("S999", "CS101", 90, 80, 95);
    assert(!success);
    assert(manager.getGradeRecords().empty());

    cout << "TC04 PASS" << endl;
}

//不存在的课程拒绝录入成绩
void testTC05()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addGradeRecord("S001", "CS999", 90, 80, 95);
    assert(!success);
    assert(manager.getGradeRecords().empty());

    cout << "TC05 PASS" << endl;
}

//不能重复录入成绩，也不能覆盖原成绩
void testTC06()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);
    success = manager.addGradeRecord("S001", "CS101", 60, 70, 80);
    assert(!success);
    assert(manager.getGradeRecords().size() == 1);
    assert(manager.findGradeRecord("S001", "CS101")->getHomeworkScore() == 90 );
    assert(manager.findGradeRecord("S001", "CS101")->getMidtermScore() == 80 );
    assert(manager.findGradeRecord("S001", "CS101")->getFinalScore() == 95 );

    cout << "TC06 PASS" << endl;

}

//修改已有成绩，合法修改成功，非法修改失败不改变原成绩
void testTC07()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);

    success = manager.updateGradeRecord("S001", "CS101", 85, 90, 100);
    assert(success);
    assert(manager.findGradeRecord("S001", "CS101")->getHomeworkScore() == 85 );
    assert(manager.findGradeRecord("S001", "CS101")->getMidtermScore() == 90 );
    assert(manager.findGradeRecord("S001", "CS101")->getFinalScore() == 100 );

    success = manager.updateGradeRecord("S001", "CS101", 60, 70, 101);
    assert(!success);
    assert(manager.findGradeRecord("S001", "CS101")->getHomeworkScore() == 85 );
    assert(manager.findGradeRecord("S001", "CS101")->getMidtermScore() == 90 );
    assert(manager.findGradeRecord("S001", "CS101")->getFinalScore() == 100 );

    cout << "TC07 PASS" << endl;

}

//修改或删除不存在的数据
void testTC08()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);

    success = manager.updateStudentName("S999", "Bob");
    assert(!success);
    success = manager.updateCourseName("CS999", "Python");
    assert(!success);
    success = manager.updateGradeRecord("S001", "CS101", 90, 80, 95);
    assert(!success);

    success = manager.deleteStudent("S999");
    assert(!success);
    success = manager.deleteCourse("CS999");
    assert(!success);
    success = manager.deleteGradeRecord("S001", "CS101");
    assert(!success);

    assert(manager.getStudents().size() == 1);
    assert(manager.getCourses().size() == 1);
    assert(manager.getGradeRecords().empty());

    assert(manager.findStudent("S001")->getName() == "Alice");
    assert(manager.findCourse("CS101")->getName() == "C++ Programming");

    cout << "TC08 PASS" << endl;
}

//按学生查询成绩，修改返回的成绩副本不影响原始数据
void testTC09()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addStudent("S002", "Bob");
    assert(success);

    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addCourse("MA101", "Mathematics", 4, 0.1, 0.4, 0.5);
    assert(success);

    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);
    success = manager.addGradeRecord("S001", "MA101", 85, 90, 92);
    assert(success);
    success = manager.addGradeRecord("S002", "CS101", 75, 82, 88);
    assert(success);

    vector<GradeRecord> result = manager.getRecordsByStudent("S001");

    assert(result.size() == 2);

    for (GradeRecord& record: result)
    {
        assert(record.getStudentId() == "S001");
        success = record.updateScores(0, 0, 0);
        assert(success);
        assert(record.getHomeworkScore() == 0);
    }

    assert(manager.findGradeRecord("S001", "CS101")->getHomeworkScore() == 90);
    assert(manager.findGradeRecord("S001", "MA101")->getHomeworkScore() == 85);


    cout << "TC09 PASS" << endl;
}

//按课程查询成绩
void testTC10()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addStudent("S002", "Bob");
    assert(success);

    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addCourse("MA101", "Mathematics", 4, 0.1, 0.4, 0.5);
    assert(success);

    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);
    success = manager.addGradeRecord("S001", "MA101", 85, 90, 92);
    assert(success);
    success = manager.addGradeRecord("S002", "CS101", 75, 82, 88);
    assert(success);

    vector<GradeRecord> result = manager.getRecordsByCourse("CS101");

    assert(result.size() == 2);

    for (const GradeRecord& record: result)
    {
        assert(record.getCourseId() == "CS101");
    }

    cout << "TC10 PASS" << endl;
}

//学生学分加权平均分
void testTC11()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addStudent("S002", "Bob");
    assert(success);

    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addCourse("MA101", "Mathematics", 4, 0.1, 0.4, 0.5);
    assert(success);

    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);
    success = manager.addGradeRecord("S001", "MA101", 85, 90, 92);
    assert(success);
    success = manager.addGradeRecord("S002", "CS101", 75, 82, 88);
    assert(success);

    double result = 0.0;

    success = manager.calculateStudentAverage("S001", result);
    assert(success);
    assert(abs(result - 630.5 / 7.0) < 1e-6);

    success = manager.updateCourseCredits("CS101", 5);
    assert(success);
    success = manager.calculateStudentAverage("S001", result);
    assert(success);
    assert(abs(result - 809.5 / 9.0) < 1e-6);

    cout << "TC11 PASS" << endl;
}

//课程平均分及权重修改
void testTC12()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addStudent("S002", "Bob");
    assert(success);

    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addCourse("MA101", "Mathematics", 4, 0.1, 0.4, 0.5);
    assert(success);

    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);
    success = manager.addGradeRecord("S001", "MA101", 85, 90, 92);
    assert(success);
    success = manager.addGradeRecord("S002", "CS101", 75, 82, 88);
    assert(success);

    double result = 0.0;

    success = manager.calculateCourseAverage("CS101", result);
    assert(success);
    assert(abs(result - 86.55) < 1e-6);

    success = manager.updateCourseWeights("CS101", 0.3, 0.3, 0.4);
    assert(success);
    success = manager.calculateCourseAverage("CS101", result);
    assert(success);
    assert(abs(result - 85.65) < 1e-6);

    cout << "TC12 PASS" << endl;
}

//区分无成绩与真实零分
void testTC13()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);

    double result = -1.0;

    success = manager.calculateStudentAverage("S999", result);
    assert(!success);
    assert(result == -1.0);

    success = manager.calculateCourseAverage("CS999", result);
    assert(!success);
    assert(result == -1.0);

    success = manager.calculateStudentAverage("S001", result);
    assert(!success);
    assert(result == -1.0);

    success = manager.calculateCourseAverage("CS101", result);
    assert(!success);
    assert(result == -1.0);

    success = manager.addGradeRecord("S001", "CS101", 0, 0, 0);
    assert(success);

    success = manager.calculateStudentAverage("S001", result);
    assert(success);
    assert(result == 0.0);

    result = -1.0;

    success = manager.calculateCourseAverage("CS101", result);
    assert(success);
    assert(result == 0.0);

    cout << "TC13 PASS" << endl;
}

//删除学生和课程
void testTC14()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addStudent("S002", "Bob");
    assert(success);

    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addCourse("MA101", "Mathematics", 4, 0.1, 0.4, 0.5);
    assert(success);

    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);
    success = manager.addGradeRecord("S001", "MA101", 85, 90, 92);
    assert(success);
    success = manager.addGradeRecord("S002", "CS101", 75, 82, 88);
    assert(success);

    GradeManager original = manager;

    success = manager.deleteStudent("S001");
    assert(success);
    assert(manager.findStudent("S001") == nullptr);
    assert(manager.findStudent("S002") != nullptr);
    assert(manager.getStudents().size() == 1);
    assert(manager.getCourses().size() == 2);
    assert(manager.getGradeRecords().size() == 1);
    assert(manager.countStudentRecords("S001") == 0);

    assert(manager.findGradeRecord("S001", "CS101") == nullptr);
    assert(manager.findGradeRecord("S001", "MA101") == nullptr);
    assert(manager.findGradeRecord("S002", "CS101") != nullptr);
    assert(manager.findGradeRecord("S002", "CS101")->getHomeworkScore() == 75);

    manager = original;

    success = manager.deleteCourse("CS101");
    assert(success);
    assert(manager.findCourse("CS101") == nullptr);
    assert(manager.findCourse("MA101") != nullptr);
    assert(manager.getStudents().size() == 2);
    assert(manager.getCourses().size() == 1);
    assert(manager.getGradeRecords().size() == 1);
    assert(manager.countCourseRecords("CS101") == 0);

    assert(manager.findGradeRecord("S001", "CS101") == nullptr);
    assert(manager.findGradeRecord("S002", "CS101") == nullptr);
    assert(manager.findGradeRecord("S001", "MA101") != nullptr);
    assert(manager.findGradeRecord("S001", "MA101")->getHomeworkScore() == 85);

    cout << "TC14 PASS" << endl;
}

//删除后的统计测试
void testTC15()
{
    GradeManager manager;

    bool success = manager.addStudent("S001", "Alice");
    assert(success);
    success = manager.addStudent("S002", "Bob");
    assert(success);

    success = manager.addCourse("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    assert(success);
    success = manager.addCourse("MA101", "Mathematics", 4, 0.1, 0.4, 0.5);
    assert(success);

    success = manager.addGradeRecord("S001", "CS101", 90, 80, 95);
    assert(success);
    success = manager.addGradeRecord("S001", "MA101", 85, 90, 92);
    assert(success);
    success = manager.addGradeRecord("S002", "CS101", 75, 82, 88);
    assert(success);

    double result = 0.0;

    success = manager.calculateStudentAverage("S001", result);
    assert(success);
    assert(abs(result - 630.5 / 7.0) < 1e-6);

    success = manager.calculateCourseAverage("CS101", result);
    assert(success);
    assert(abs(result - 86.55) < 1e-6);

    success = manager.deleteGradeRecord("S001", "CS101");
    assert(success);
    assert(manager.findGradeRecord("S001", "CS101") == nullptr);
    assert(manager.getGradeRecords().size() == 2);
    assert(manager.getStudents().size() == 2);
    assert(manager.getCourses().size() == 2);

    success = manager.calculateStudentAverage("S001", result);
    assert(success);
    assert(abs(result - 90.5) < 1e-6);

    success = manager.calculateCourseAverage("CS101", result);
    assert(success);
    assert(abs(result - 83.6) < 1e-6);

    success = manager.deleteStudent("S002");
    assert(success);
    assert(manager.getGradeRecords().size() == 1);
    assert(manager.countStudentRecords("S002") == 0);

    result = -1.0;

    success = manager.calculateCourseAverage("CS101", result);
    assert(!success);
    assert(result == -1.0);

    success = manager.deleteCourse("MA101");
    assert(success);
    assert(manager.getGradeRecords().empty());
    assert(manager.findStudent("S001") != nullptr);

    result = -1.0;

    success = manager.calculateStudentAverage("S001", result);
    assert(!success);
    assert(result == -1.0);

    cout << "TC15 PASS" << endl;
}

int main()
{
    testTC01();
    testTC02();
    testTC03();
    testTC04();
    testTC05();
    testTC06();
    testTC07();
    testTC08();
    testTC09();
    testTC10();
    testTC11();
    testTC12();
    testTC13();
    testTC14();
    testTC15();

    cout << "All GradeManager tests passed!" << endl;

    return 0;
}