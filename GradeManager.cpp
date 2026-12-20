#include "GradeManager.h"
#include <cmath>
using namespace std;

const vector<Student>& GradeManager::getStudents() const
{
    return students;
}

const vector<Course>& GradeManager::getCourses() const
{
    return courses;
}

const vector<GradeRecord>& GradeManager::getGradeRecords() const
{
    return records;
}

const Student* GradeManager::findStudent(const string& id) const
{
    for (const Student& student : students)
    {
        if(student.getId() == id)
        {
            return &student;
        }
    }

    return nullptr;
}

const Course* GradeManager::findCourse(const string& id) const
{
    for (const Course& course : courses)
    {
        if(course.getId() == id)
        {
            return &course;
        }
    }

    return nullptr;
}

const GradeRecord* GradeManager::findGradeRecord(const string& studentId, const string& courseId) const
{
    for (const GradeRecord& record : records)
    {
        if (record.getStudentId() == studentId && record.getCourseId() == courseId)
        {
            return &record;
        }
    }

    return nullptr;
}

bool GradeManager::addStudent(const string& id, const string& name)
{
    if (!Student::isValidId(id))
    {
        return false;
    }

    if(!Student::isValidName(name))
    {
        return false;
    }

    if(findStudent(id) != nullptr)
    {
        return false;
    }

    Student student(id, name);
    students.push_back(student);
    
    return true;
}

bool GradeManager::addCourse(const string& id, const string& name,
    double credits, double homeworkWeight, double midterWeight,
    double finalWeight)
    {
        if (!Course::isValidId(id))
        {
            return false;
        }

        if (!Course::isValidName(name))
        {
            return false;
        }

        if (!Course::isValidCredits(credits))
        {
            return false;
        }

        if (!Course::areValidWeights(homeworkWeight, midterWeight, finalWeight))
        {
            return false;
        }

        if(findCourse(id) != nullptr)
        {
            return false;
        }

        Course course(id, name, credits, homeworkWeight, midterWeight, finalWeight);
        courses.push_back(course);

        return true;
    }

bool GradeManager::addGradeRecord(const string& studentId, 
    const string& courseId, double homework, double midterm, double finalExam)
    {
        if(!findStudent(studentId))
        {
            return false;
        }
        
        if (!findCourse(courseId))
        {
            return false;
        }

        if(findGradeRecord(studentId, courseId) != nullptr)
        {
            return false;
        }

        if(!GradeRecord::areValidScores(homework, midterm, finalExam))
        {
            return false;
        }

        GradeRecord record(studentId, courseId, homework, midterm, finalExam);
        records.push_back(record);

        return true;
    }

bool GradeManager::updateStudentName(const string& id, const string& newName)
{
    for (Student& student : students)
    {
        if (student.getId() == id)
        {
            return student.updateName(newName);
        }
    }

    return false;
}

bool GradeManager::updateCourseName(const string& id, const string& newName)
{
    for (Course& course : courses)
    {
        if (course.getId() == id)
        {
            return course.updateName(newName);
        }
    }

    return false;
}

bool GradeManager::updateCourseCredits(const string& id, double newCredit)
{
    for (Course& course : courses)
    {
        if (course.getId() == id)
        {
            return course.updateCredits(newCredit);
        }
    }

    return false;
}

bool GradeManager::updateCourseWeights(const string& id, double homework, double midterm, double finalExam)
{
    for (Course& course : courses)
    {
        if (course.getId() == id)
        {
            return course.updateWeights(homework, midterm, finalExam);
        }
    }

    return false;
}

bool GradeManager::updateGradeRecord(const string& studentId, const string& courseId,  double homework, double midterm, double finalExam)
{
    for (GradeRecord& record : records)
    {
        if (record.getStudentId() == studentId && record.getCourseId() == courseId)
        {
            return record.updateScores(homework, midterm, finalExam);
        }
    }

    return false;
}

size_t GradeManager::countStudentRecords(const string& id)const
{
    size_t count = 0;

    for (const GradeRecord& record : records)
    {
        if (record.getStudentId() == id)
        {
            count++;
        }
    }

    return count;
}

size_t GradeManager::countCourseRecords(const string& id)const
{
    size_t count = 0;

    for (const GradeRecord& record : records)
    {
        if (record.getCourseId() == id)
        {
            count++;
        }
    }

    return count;
}

vector<GradeRecord> GradeManager::getRecordsByStudent(const string& studentId) const
{
    vector<GradeRecord> result;

    for (const GradeRecord& record: records)
    {
        if (record.getStudentId() == studentId)
        {
            result.push_back(record);
        }
    }

    return result;
}

vector<GradeRecord> GradeManager::getRecordsByCourse(const string& courseId)const
{
    vector<GradeRecord> result;

    for (const GradeRecord& record: records)
    {
        if (record.getCourseId() == courseId)
        {
            result.push_back(record);
        }
    }

    return result;
}

bool GradeManager::deleteGradeRecord(const string& studentId, const string& courseId)
{
    for (auto it = records.begin(); it != records.end(); ++it)
    {
        if ((*it).getStudentId() == studentId && (*it).getCourseId() == courseId)
        {
            records.erase(it);
            return true;
        }
    }

    return false;
}

bool GradeManager::deleteStudent(const string& studentId)
{
    for (auto student = students.begin(); student != students.end(); ++student)
    {
        if((*student).getId() == studentId)
        {
            for (auto it = records.begin(); it != records.end(); )
            {
                if ((*it).getStudentId() == (*student).getId())
                {
                    it = records.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            students.erase(student);
            return true;
        }
    }

    return false;
}

bool GradeManager::deleteCourse(const string& courseId)
{
    for (auto course = courses.begin(); course != courses.end(); ++ course)
    {
        if((*course).getId() == courseId)
        {
            for(auto it = records.begin(); it != records.end(); )
            {
                if((*it).getCourseId() == (*course).getId())
                {
                    it = records.erase(it);
                }
                else{
                    ++it;
                }
            }

            courses.erase(course);
            return true;
        }
    }

    return false;
}

bool GradeManager::calculateStudentAverage(const string& studentId,
    double& result) const
{
    if(findStudent(studentId) == nullptr)
    {
        return false;
    }

    double weightedSum = 0.0;
    double totalCredits = 0.0;

    for(const GradeRecord& record : records)
    {
        if(record.getStudentId() == studentId)
        {
            const Course* course = findCourse(record.getCourseId());

            if(course == nullptr)
            {
                return false;
            }

            double grade = record.calculateGrade(*course);
            double credits = (*course).getCredits();

            weightedSum += grade * credits;
            totalCredits += credits;

            if (!isfinite(weightedSum) || !isfinite(totalCredits))
            {
                return false;
            }
        }
    }

    if (totalCredits == 0.0)
    {
        return false;
    }

    double average = weightedSum / totalCredits;

    if(!isfinite(average))
    {
        return false;
    }

    result = average;
    return true;
}

bool GradeManager::calculateCourseAverage(const string& courseId, double& result) const
{
    const Course* course = findCourse(courseId);

    if(course == nullptr)
    {
        return false;
    }

    double sum = 0.0;
    size_t count = 0;

    for(const GradeRecord& record: records)
    {
        if(record.getCourseId() == courseId)
        {
            double grade = record.calculateGrade(*course);
            sum += grade;
            count ++;

            if (!isfinite(sum))
            {
                return false;
            }

        }
    }

    if(count == 0)
    {
        return false;
    }

    double average = sum / count;

    if(!isfinite(average))
    {
        return false;
    }

    result = average;
    return true;
}