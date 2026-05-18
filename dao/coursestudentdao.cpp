#include "coursestudentdao.h"
#include "db/database.h"
#include <QSqlQuery>
#include <QVariant>

bool CourseStudentDAO::addStudentToCourse(int courseId, int studentId) {
    QSqlQuery q(Database::instance().db());
    q.prepare("INSERT IGNORE INTO course_students (course_id, student_id) VALUES (?, ?)");
    q.addBindValue(courseId);
    q.addBindValue(studentId);
    return q.exec();
}

bool CourseStudentDAO::removeStudentFromCourse(int courseId, int studentId) {
    QSqlQuery q(Database::instance().db());
    q.prepare(
        "DELETE gm FROM group_members gm "
        "JOIN `groups` g ON g.id = gm.group_id "
        "JOIN projects p ON p.id = g.project_id "
        "WHERE p.course_id = ? AND gm.student_id = ?"
    );
    q.addBindValue(courseId);
    q.addBindValue(studentId);
    q.exec();

    q.prepare("DELETE FROM course_students WHERE course_id = ? AND student_id = ?");
    q.addBindValue(courseId);
    q.addBindValue(studentId);
    return q.exec();
}

std::vector<int> CourseStudentDAO::findStudentIdsInCourse(int courseId) {
    std::vector<int> result;
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT student_id FROM course_students WHERE course_id = ?");
    q.addBindValue(courseId);
    q.exec();
    while (q.next()) {
        result.push_back(q.value(0).toInt());
    }
    return result;
}

std::vector<int> CourseStudentDAO::findGroupedStudentIds(int projectId) {
    std::vector<int> result;
    QSqlQuery q(Database::instance().db());
    q.prepare(
        "SELECT gm.student_id FROM group_members gm "
        "JOIN `groups` g ON g.id = gm.group_id "
        "WHERE g.project_id = ?"
    );
    q.addBindValue(projectId);
    q.exec();
    while (q.next()) {
        result.push_back(q.value(0).toInt());
    }
    return result;
}
