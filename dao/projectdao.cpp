#include "projectdao.h"
#include "db/database.h"
#include <QSqlQuery>
#include <QVariant>

std::vector<Project> ProjectDAO::findByCourseId(int courseId) {
    std::vector<Project> result;
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT id, course_id, name, description, created_at FROM projects WHERE course_id = ? ORDER BY id");
    q.addBindValue(courseId);
    q.exec();
    while (q.next()) {
        Project p;
        p.id = q.value(0).toInt();
        p.courseId = q.value(1).toInt();
        p.name = q.value(2).toString();
        p.description = q.value(3).toString();
        p.createdAt = q.value(4).toDateTime();
        result.push_back(p);
    }
    return result;
}

Project* ProjectDAO::findById(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT id, course_id, name, description, created_at FROM projects WHERE id = ?");
    q.addBindValue(id);
    if (q.exec() && q.next()) {
        auto *p = new Project;
        p->id = q.value(0).toInt();
        p->courseId = q.value(1).toInt();
        p->name = q.value(2).toString();
        p->description = q.value(3).toString();
        p->createdAt = q.value(4).toDateTime();
        return p;
    }
    return nullptr;
}

bool ProjectDAO::insert(const Project &p) {
    QSqlQuery q(Database::instance().db());
    q.prepare("INSERT INTO projects (course_id, name, description) VALUES (?, ?, ?)");
    q.addBindValue(p.courseId);
    q.addBindValue(p.name);
    q.addBindValue(p.description);
    return q.exec();
}

bool ProjectDAO::update(const Project &p) {
    QSqlQuery q(Database::instance().db());
    q.prepare("UPDATE projects SET name = ?, description = ? WHERE id = ?");
    q.addBindValue(p.name);
    q.addBindValue(p.description);
    q.addBindValue(p.id);
    return q.exec();
}

bool ProjectDAO::remove(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("DELETE FROM projects WHERE id = ?");
    q.addBindValue(id);
    return q.exec();
}
