#include "groupdialog.h"
#include "studentdialog.h"
#include "dao/groupdao.h"
#include "dao/studentdao.h"
#include "dao/coursestudentdao.h"
#include "dao/projectdao.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>

GroupDialog::GroupDialog(int projectId, QWidget *parent)
    : QDialog(parent), m_projectId(projectId)
{
    setWindowTitle("添加小组");
    setMinimumSize(450, 400);

    auto *mainLayout = new QVBoxLayout(this);

    auto *form = new QFormLayout;
    m_nameEdit = new QLineEdit;
    m_nameEdit->setPlaceholderText("如：第一组");
    form->addRow("小组名:", m_nameEdit);
    m_topicEdit = new QLineEdit;
    m_topicEdit->setPlaceholderText("如：学生管理系统");
    form->addRow("选题:", m_topicEdit);
    mainLayout->addLayout(form);

    auto *memberGroup = new QGroupBox("成员管理");
    auto *memberLayout = new QVBoxLayout(memberGroup);

    m_memberList = new QListWidget;
    memberLayout->addWidget(m_memberList);

    auto *addLayout = new QHBoxLayout;
    m_studentCombo = new QComboBox;
    m_studentCombo->setMinimumWidth(150);
    m_addMemberBtn = new QPushButton("加入小组");
    m_removeMemberBtn = new QPushButton("移出小组");
    m_addStudentBtn = new QPushButton("新建学生");
    addLayout->addWidget(m_studentCombo, 1);
    addLayout->addWidget(m_addMemberBtn);
    addLayout->addWidget(m_removeMemberBtn);
    addLayout->addWidget(m_addStudentBtn);
    memberLayout->addLayout(addLayout);

    mainLayout->addWidget(memberGroup);

    auto *btnLayout = new QHBoxLayout;
    auto *okBtn = new QPushButton("确定");
    auto *cancelBtn = new QPushButton("取消");
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);
    mainLayout->addLayout(btnLayout);

    connect(m_addMemberBtn, &QPushButton::clicked, this, &GroupDialog::onAddMember);
    connect(m_removeMemberBtn, &QPushButton::clicked, this, &GroupDialog::onRemoveMember);
    connect(m_addStudentBtn, &QPushButton::clicked, this, &GroupDialog::onAddNewStudent);
    connect(okBtn, &QPushButton::clicked, this, [this]() {
        if (m_nameEdit->text().trimmed().isEmpty()) return;
        accept();
    });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    auto *proj = ProjectDAO::findById(projectId);
    if (proj) {
        auto students = StudentDAO::findByCourseId(proj->courseId);
        for (const auto &s : students)
            m_studentCombo->addItem(s.studentId + " " + s.name, s.id);
        delete proj;
    }
}

GroupDialog::GroupDialog(const Group &g, QWidget *parent)
    : QDialog(parent), m_projectId(g.projectId), m_editId(g.id)
{
    setWindowTitle("编辑小组");
    setMinimumSize(450, 400);

    auto *mainLayout = new QVBoxLayout(this);

    auto *form = new QFormLayout;
    m_nameEdit = new QLineEdit;
    m_nameEdit->setText(g.name);
    form->addRow("小组名:", m_nameEdit);
    m_topicEdit = new QLineEdit;
    m_topicEdit->setText(g.topic);
    form->addRow("选题:", m_topicEdit);
    mainLayout->addLayout(form);

    auto *memberGroup = new QGroupBox("成员管理");
    auto *memberLayout = new QVBoxLayout(memberGroup);

    m_memberList = new QListWidget;
    memberLayout->addWidget(m_memberList);

    auto *addLayout = new QHBoxLayout;
    m_studentCombo = new QComboBox;
    m_studentCombo->setMinimumWidth(150);
    m_addMemberBtn = new QPushButton("加入小组");
    m_removeMemberBtn = new QPushButton("移出小组");
    m_addStudentBtn = new QPushButton("新建学生");
    addLayout->addWidget(m_studentCombo, 1);
    addLayout->addWidget(m_addMemberBtn);
    addLayout->addWidget(m_removeMemberBtn);
    addLayout->addWidget(m_addStudentBtn);
    memberLayout->addLayout(addLayout);

    mainLayout->addWidget(memberGroup);

    auto *btnLayout = new QHBoxLayout;
    auto *okBtn = new QPushButton("确定");
    auto *cancelBtn = new QPushButton("取消");
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);
    mainLayout->addLayout(btnLayout);

    connect(m_addMemberBtn, &QPushButton::clicked, this, &GroupDialog::onAddMember);
    connect(m_removeMemberBtn, &QPushButton::clicked, this, &GroupDialog::onRemoveMember);
    connect(m_addStudentBtn, &QPushButton::clicked, this, &GroupDialog::onAddNewStudent);
    connect(okBtn, &QPushButton::clicked, this, [this]() { accept(); });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    auto *proj = ProjectDAO::findById(g.projectId);
    if (proj) {
        auto students = StudentDAO::findByCourseId(proj->courseId);
        for (const auto &s : students)
            m_studentCombo->addItem(s.studentId + " " + s.name, s.id);
        delete proj;
    }

    refreshMembers();
}

Group GroupDialog::getGroup() const {
    Group g;
    g.id = m_editId;
    g.projectId = m_projectId;
    g.name = m_nameEdit->text().trimmed();
    g.topic = m_topicEdit->text().trimmed();
    return g;
}

void GroupDialog::refreshMembers() {
    m_memberList->clear();
    auto members = GroupDAO::findMembers(m_editId);
    for (const auto &m : members) {
        auto *item = new QListWidgetItem(
            m.studentSid + " " + m.studentName);
        item->setData(Qt::UserRole, m.id);
        m_memberList->addItem(item);
    }
}

void GroupDialog::onAddMember() {
    int studentId = m_studentCombo->currentData().toInt();
    if (!studentId) return;

    if (m_editId) {
        GroupDAO::addMember(m_editId, studentId);
        refreshMembers();
    } else {
        if (m_pendingStudentIds.contains(studentId)) return;
        m_pendingStudentIds.append(studentId);
        auto *item = new QListWidgetItem(m_studentCombo->currentText());
        item->setData(Qt::UserRole, studentId);
        m_memberList->addItem(item);
    }
}

void GroupDialog::onRemoveMember() {
    auto *item = m_memberList->currentItem();
    if (!item) return;

    if (m_editId) {
        GroupDAO::removeMember(item->data(Qt::UserRole).toInt());
        refreshMembers();
    } else {
        int studentId = item->data(Qt::UserRole).toInt();
        m_pendingStudentIds.removeOne(studentId);
        delete m_memberList->takeItem(m_memberList->row(item));
    }
}

void GroupDialog::onAddNewStudent() {
    StudentDialog dlg(Student(), this);
    if (dlg.exec() == QDialog::Accepted) {
        Student s = dlg.getStudent();
        StudentDAO::insert(s);
        auto *proj = ProjectDAO::findById(m_projectId);
        if (proj) {
            auto *found = StudentDAO::findByStudentId(s.studentId);
            if (found) {
                CourseStudentDAO::addStudentToCourse(proj->courseId, found->id);
                m_studentCombo->addItem(found->studentId + " " + found->name, found->id);
                delete found;
            }
            delete proj;
        }
    }
}
