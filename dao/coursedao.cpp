#include "coursedao.h"
#include "db/database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

std::vector<Course> CourseDAO::findAll() {
    std::vector<Course> result;
    QSqlQuery q(Database::instance().db());
    q.exec("SELECT id, name, semester, created_at FROM courses ORDER BY id DESC");
    while (q.next()) {
        Course c;
        c.id = q.value(0).toInt();
        c.name = q.value(1).toString();
        c.semester = q.value(2).toString();
        c.createdAt = q.value(3).toDateTime();
        result.push_back(c);
    }
    return result;
}

Course* CourseDAO::findById(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT id, name, semester, created_at FROM courses WHERE id = ?");
    q.addBindValue(id);
    if (q.exec() && q.next()) {
        auto *c = new Course;
        c->id = q.value(0).toInt();
        c->name = q.value(1).toString();
        c->semester = q.value(2).toString();
        c->createdAt = q.value(3).toDateTime();
        return c;
    }
    return nullptr;
}

bool CourseDAO::insert(const Course &c) {
    QSqlQuery q(Database::instance().db());
    q.prepare("INSERT INTO courses (name, semester) VALUES (?, ?)");
    q.addBindValue(c.name);
    q.addBindValue(c.semester);
    return q.exec();
}

bool CourseDAO::update(const Course &c) {
    QSqlQuery q(Database::instance().db());
    q.prepare("UPDATE courses SET name = ?, semester = ? WHERE id = ?");
    q.addBindValue(c.name);
    q.addBindValue(c.semester);
    q.addBindValue(c.id);
    return q.exec();
}

bool CourseDAO::remove(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("DELETE FROM courses WHERE id = ?");
    q.addBindValue(id);
    return q.exec();
}
