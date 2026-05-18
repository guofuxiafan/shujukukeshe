#include "studentdao.h"
#include "db/database.h"
#include <QSqlQuery>
#include <QVariant>

std::vector<Student> StudentDAO::findAll() {
    std::vector<Student> result;
    QSqlQuery q(Database::instance().db());
    q.exec("SELECT id, student_id, name, class_name FROM students ORDER BY student_id");
    while (q.next()) {
        Student s;
        s.id = q.value(0).toInt();
        s.studentId = q.value(1).toString();
        s.name = q.value(2).toString();
        s.className = q.value(3).toString();
        result.push_back(s);
    }
    return result;
}

Student* StudentDAO::findById(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT id, student_id, name, class_name FROM students WHERE id = ?");
    q.addBindValue(id);
    if (q.exec() && q.next()) {
        auto *s = new Student;
        s->id = q.value(0).toInt();
        s->studentId = q.value(1).toString();
        s->name = q.value(2).toString();
        s->className = q.value(3).toString();
        return s;
    }
    return nullptr;
}

Student* StudentDAO::findByStudentId(const QString &sid) {
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT id, student_id, name, class_name FROM students WHERE student_id = ?");
    q.addBindValue(sid);
    if (q.exec() && q.next()) {
        auto *s = new Student;
        s->id = q.value(0).toInt();
        s->studentId = q.value(1).toString();
        s->name = q.value(2).toString();
        s->className = q.value(3).toString();
        return s;
    }
    return nullptr;
}

std::vector<Student> StudentDAO::findByCourseId(int courseId) {
    std::vector<Student> result;
    QSqlQuery q(Database::instance().db());
    q.prepare(
        "SELECT s.id, s.student_id, s.name, s.class_name "
        "FROM students s "
        "JOIN course_students cs ON cs.student_id = s.id "
        "WHERE cs.course_id = ? "
        "ORDER BY s.student_id"
    );
    q.addBindValue(courseId);
    q.exec();
    while (q.next()) {
        Student s;
        s.id = q.value(0).toInt();
        s.studentId = q.value(1).toString();
        s.name = q.value(2).toString();
        s.className = q.value(3).toString();
        result.push_back(s);
    }
    return result;
}

bool StudentDAO::insert(const Student &s) {
    QSqlQuery q(Database::instance().db());
    q.prepare("INSERT INTO students (student_id, name, class_name) VALUES (?, ?, ?)");
    q.addBindValue(s.studentId);
    q.addBindValue(s.name);
    q.addBindValue(s.className);
    return q.exec();
}

bool StudentDAO::update(const Student &s) {
    QSqlQuery q(Database::instance().db());
    q.prepare("UPDATE students SET student_id = ?, name = ?, class_name = ? WHERE id = ?");
    q.addBindValue(s.studentId);
    q.addBindValue(s.name);
    q.addBindValue(s.className);
    q.addBindValue(s.id);
    return q.exec();
}

bool StudentDAO::remove(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("DELETE FROM students WHERE id = ?");
    q.addBindValue(id);
    return q.exec();
}
