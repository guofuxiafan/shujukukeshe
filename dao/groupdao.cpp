#include "groupdao.h"
#include "db/database.h"
#include <QSqlQuery>
#include <QVariant>

std::vector<Group> GroupDAO::findByProjectId(int projectId) {
    std::vector<Group> result;
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT id, project_id, name, topic FROM `groups` WHERE project_id = ? ORDER BY id");
    q.addBindValue(projectId);
    q.exec();
    while (q.next()) {
        Group g;
        g.id = q.value(0).toInt();
        g.projectId = q.value(1).toInt();
        g.name = q.value(2).toString();
        g.topic = q.value(3).toString();
        result.push_back(g);
    }
    return result;
}

Group* GroupDAO::findById(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("SELECT id, project_id, name, topic FROM `groups` WHERE id = ?");
    q.addBindValue(id);
    if (q.exec() && q.next()) {
        auto *g = new Group;
        g->id = q.value(0).toInt();
        g->projectId = q.value(1).toInt();
        g->name = q.value(2).toString();
        g->topic = q.value(3).toString();
        return g;
    }
    return nullptr;
}

int GroupDAO::insert(const Group &g) {
    QSqlQuery q(Database::instance().db());
    q.prepare("INSERT INTO `groups` (project_id, name, topic) VALUES (?, ?, ?)");
    q.addBindValue(g.projectId);
    q.addBindValue(g.name);
    q.addBindValue(g.topic);
    if (!q.exec()) return 0;
    return q.lastInsertId().toInt();
}

bool GroupDAO::update(const Group &g) {
    QSqlQuery q(Database::instance().db());
    q.prepare("UPDATE `groups` SET name = ?, topic = ? WHERE id = ?");
    q.addBindValue(g.name);
    q.addBindValue(g.topic);
    q.addBindValue(g.id);
    return q.exec();
}

bool GroupDAO::remove(int id) {
    QSqlQuery q(Database::instance().db());
    q.prepare("DELETE FROM `groups` WHERE id = ?");
    q.addBindValue(id);
    return q.exec();
}

std::vector<GroupMember> GroupDAO::findMembers(int groupId) {
    std::vector<GroupMember> result;
    QSqlQuery q(Database::instance().db());
    q.prepare(
        "SELECT gm.id, gm.group_id, gm.student_id, s.name, s.student_id "
        "FROM group_members gm "
        "JOIN students s ON s.id = gm.student_id "
        "WHERE gm.group_id = ?"
    );
    q.addBindValue(groupId);
    q.exec();
    while (q.next()) {
        GroupMember m;
        m.id = q.value(0).toInt();
        m.groupId = q.value(1).toInt();
        m.studentId = q.value(2).toInt();
        m.studentName = q.value(3).toString();
        m.studentSid = q.value(4).toString();
        result.push_back(m);
    }
    return result;
}

bool GroupDAO::addMember(int groupId, int studentId) {
    QSqlQuery q(Database::instance().db());
    q.prepare("INSERT IGNORE INTO group_members (group_id, student_id) VALUES (?, ?)");
    q.addBindValue(groupId);
    q.addBindValue(studentId);
    return q.exec();
}

bool GroupDAO::removeMember(int groupMemberId) {
    QSqlQuery q(Database::instance().db());
    q.prepare("DELETE FROM group_members WHERE id = ?");
    q.addBindValue(groupMemberId);
    return q.exec();
}
