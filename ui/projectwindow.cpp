#include "projectwindow.h"
#include "ui/aichatwidget.h"
#include "ui/studentdialog.h"
#include "ui/groupdialog.h"
#include "dao/projectdao.h"
#include "dao/groupdao.h"
#include "dao/studentdao.h"
#include "dao/coursestudentdao.h"
#include "algo/queries.h"
#include "algo/graphtraversal.h"
#include "algo/coursetree.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QFormLayout>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include "db/database.h"

ProjectWindow::ProjectWindow(const Course &course, QWidget *parent)
    : QDialog(parent), m_course(course)
{
    setWindowTitle(course.name + " - 项目管理");
    resize(750, 580);

    auto *mainLayout = new QVBoxLayout(this);

    m_tabs = new QTabWidget;

    // === Tab1: 项目与小组 ===
    auto *tab1 = new QWidget;
    auto *tab1Layout = new QVBoxLayout(tab1);

    auto *projectBtnLayout = new QHBoxLayout;
    m_addProjectBtn = new QPushButton("添加项目");
    m_editProjectBtn = new QPushButton("编辑项目");
    m_deleteProjectBtn = new QPushButton("删除项目");
    m_editProjectBtn->setEnabled(false);
    m_deleteProjectBtn->setEnabled(false);
    projectBtnLayout->addWidget(m_addProjectBtn);
    projectBtnLayout->addWidget(m_editProjectBtn);
    projectBtnLayout->addWidget(m_deleteProjectBtn);
    projectBtnLayout->addStretch();
    tab1Layout->addLayout(projectBtnLayout);

    m_projectTree = new QTreeWidget;
    m_projectTree->setHeaderLabels({"名称", "选题/成员"});
    m_projectTree->setColumnWidth(0, 200);
    m_projectTree->setMinimumHeight(250);
    tab1Layout->addWidget(m_projectTree);

    auto *groupBtnLayout = new QHBoxLayout;
    m_addGroupBtn = new QPushButton("添加小组");
    m_editGroupBtn = new QPushButton("编辑小组");
    m_deleteGroupBtn = new QPushButton("删除小组");
    m_addGroupBtn->setEnabled(false);
    m_editGroupBtn->setEnabled(false);
    m_deleteGroupBtn->setEnabled(false);
    groupBtnLayout->addWidget(m_addGroupBtn);
    groupBtnLayout->addWidget(m_editGroupBtn);
    groupBtnLayout->addWidget(m_deleteGroupBtn);
    groupBtnLayout->addStretch();
    tab1Layout->addLayout(groupBtnLayout);

    m_tabs->addTab(tab1, "项目与小组");

    // === Tab2: 学生名单 ===
    auto *tab2 = new QWidget;
    auto *tab2Layout = new QVBoxLayout(tab2);

    auto *searchLayout = new QHBoxLayout;
    m_searchEdit = new QLineEdit;
    m_searchEdit->setPlaceholderText("按学号搜索...");
    m_searchBtn = new QPushButton("搜索");
    m_manageStudentsBtn = new QPushButton("管理名单");
    m_showUngroupedBtn = new QPushButton("显示未分组学生");
    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(m_searchBtn);
    searchLayout->addWidget(m_manageStudentsBtn);
    searchLayout->addWidget(m_showUngroupedBtn);
    searchLayout->addStretch();
    tab2Layout->addLayout(searchLayout);

    m_studentTable = new QTableWidget;
    m_studentTable->setColumnCount(4);
    m_studentTable->setHorizontalHeaderLabels({"学号", "姓名", "班级", "所属小组/选题"});
    m_studentTable->horizontalHeader()->setStretchLastSection(true);
    m_studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    tab2Layout->addWidget(m_studentTable);

    m_studentInfoLabel = new QLabel;
    m_studentInfoLabel->setWordWrap(true);
    tab2Layout->addWidget(m_studentInfoLabel);

    m_tabs->addTab(tab2, "学生名单");

    // === Tab3: AI 问答 ===
    auto *tab3 = new QWidget;
    auto *tab3Layout = new QVBoxLayout(tab3);

    m_courseAI = new AIChatWidget;
    QString schema =
        "courses(id, name, semester)\n"
        "students(id PK, student_id=学号, name, class_name)\n"
        "course_students(course_id FK->courses.id, student_id FK->students.id) -- 课程-学生关联表\n"
        "projects(id, course_id FK->courses.id, name, description)\n"
        "`groups`(id, project_id FK->projects.id, name, topic)\n"
        "group_members(id, group_id FK->groups.id, student_id FK->students.id)\n"
        "\n"
        "注意: students 表存储所有学生, 查某课程的学生必须 JOIN course_students\n"
        "当前课程: " + m_course.name;
    m_courseAI->setDbSchema(schema);
    m_courseAI->setSqlExecutor([this](const QString &sql) -> QString {
        QSqlQuery q(Database::instance().db());
        if (!q.exec(sql)) return "SQL错误: " + q.lastError().text();
        QString result;
        result += "字段: ";
        auto rec = q.record();
        for (int i = 0; i < rec.count(); i++)
            result += rec.fieldName(i) + (i < rec.count()-1 ? " | " : "");
        result += "\n";
        while (q.next()) {
            for (int i = 0; i < rec.count(); i++)
                result += q.value(i).toString() + (i < rec.count()-1 ? " | " : "");
            result += "\n";
        }
        return result.isEmpty() ? "(无结果)" : result;
    });

    tab3Layout->addWidget(m_courseAI);
    m_tabs->addTab(tab3, "AI 问答");

    mainLayout->addWidget(m_tabs);

    // Connections
    connect(m_addProjectBtn, &QPushButton::clicked, this, &ProjectWindow::onAddProject);
    connect(m_editProjectBtn, &QPushButton::clicked, this, &ProjectWindow::onEditProject);
    connect(m_deleteProjectBtn, &QPushButton::clicked, this, &ProjectWindow::onDeleteProject);
    connect(m_addGroupBtn, &QPushButton::clicked, this, &ProjectWindow::onAddGroup);
    connect(m_editGroupBtn, &QPushButton::clicked, this, &ProjectWindow::onEditGroup);
    connect(m_deleteGroupBtn, &QPushButton::clicked, this, &ProjectWindow::onDeleteGroup);
    connect(m_manageStudentsBtn, &QPushButton::clicked, this, &ProjectWindow::onManageStudents);
    connect(m_searchBtn, &QPushButton::clicked, this, &ProjectWindow::onSearchStudent);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &ProjectWindow::onSearchStudent);
    connect(m_showUngroupedBtn, &QPushButton::clicked, this, &ProjectWindow::onShowUngrouped);
    connect(m_projectTree, &QTreeWidget::itemClicked, this, &ProjectWindow::onProjectSelected);

    refreshProjectTree();
    refreshStudentTable();
}

void ProjectWindow::refreshProjectTree() {
    m_projectTree->clear();
    auto projects = ProjectDAO::findByCourseId(m_course.id);

    // Use CourseTree for hierarchical representation
    CourseTree::Node *root = new CourseTree::Node;
    root->id = m_course.id;
    root->name = m_course.name;
    root->type = 0;

    std::map<int, CourseTree::Node*> projectNodes;
    for (const auto &p : projects) {
        auto *pNode = new CourseTree::Node;
        pNode->id = p.id;
        pNode->name = p.name;
        pNode->type = 1;
        root->children.push_back(pNode);
        projectNodes[p.id] = pNode;

        auto groups = GroupDAO::findByProjectId(p.id);
        for (const auto &g : groups) {
            auto *gNode = new CourseTree::Node;
            gNode->id = g.id;
            gNode->name = g.name;
            gNode->extra = g.topic;
            gNode->type = 2;
            pNode->children.push_back(gNode);

            auto members = GroupDAO::findMembers(g.id);
            for (const auto &m : members) {
                auto *mNode = new CourseTree::Node;
                mNode->id = m.studentId;
                mNode->name = m.studentSid + " " + m.studentName;
                mNode->type = 3;
                gNode->children.push_back(mNode);
            }
        }
    }

    // Level-order traversal to build QTreeWidget
    CourseTree::levelOrder(root, [this](CourseTree::Node *node) {
        Q_UNUSED(node);
    });

    // Build tree widget from root
    std::function<void(CourseTree::Node*, QTreeWidgetItem*)> buildQtTree =
        [&](CourseTree::Node *node, QTreeWidgetItem *parent) {
            if (node == root) {
                for (auto *child : node->children)
                    buildQtTree(child, nullptr);
                return;
            }
            auto *item = new QTreeWidgetItem;
            if (node->type == 1) {
                item->setText(0, "项目: " + node->name);
                item->setData(0, Qt::UserRole, node->id);
                item->setData(0, Qt::UserRole + 1, "project");
            } else if (node->type == 2) {
                item->setText(0, "小组: " + node->name);
                item->setText(1, node->extra.isEmpty() ? "(未选题)" : node->extra);
                item->setData(0, Qt::UserRole, node->id);
                item->setData(0, Qt::UserRole + 1, "group");
            } else {
                item->setText(0, node->name);
                item->setData(0, Qt::UserRole + 1, "member");
            }

            if (parent)
                parent->addChild(item);
            else
                m_projectTree->addTopLevelItem(item);

            for (auto *child : node->children)
                buildQtTree(child, item);
        };

    buildQtTree(root, nullptr);
    CourseTree::deleteTree(root);
}

void ProjectWindow::addProjectNode(int projectId, const QString &name) {
    Q_UNUSED(projectId); Q_UNUSED(name);
}

void ProjectWindow::addGroupNode(QTreeWidgetItem *parent, int groupId,
                                  const QString &name, const QString &topic) {
    Q_UNUSED(parent); Q_UNUSED(groupId); Q_UNUSED(name); Q_UNUSED(topic);
}

void ProjectWindow::onProjectSelected() {
    auto *item = m_projectTree->currentItem();
    if (!item) {
        m_addGroupBtn->setEnabled(false);
        m_editGroupBtn->setEnabled(false);
        m_deleteGroupBtn->setEnabled(false);
        m_editProjectBtn->setEnabled(false);
        m_deleteProjectBtn->setEnabled(false);
        m_selectedProjectId = -1;
        m_selectedGroupId = -1;
        return;
    }

    QString type = item->data(0, Qt::UserRole + 1).toString();
    int id = item->data(0, Qt::UserRole).toInt();

    if (type == "project") {
        m_selectedProjectId = id;
        m_selectedGroupId = -1;
        m_editProjectBtn->setEnabled(true);
        m_deleteProjectBtn->setEnabled(true);
        m_addGroupBtn->setEnabled(true);
        m_editGroupBtn->setEnabled(false);
        m_deleteGroupBtn->setEnabled(false);
    } else if (type == "group") {
        auto *parent = item->parent();
        if (parent) {
            QString pType = parent->data(0, Qt::UserRole + 1).toString();
            if (pType == "project") {
                m_selectedProjectId = parent->data(0, Qt::UserRole).toInt();
                m_selectedGroupId = id;
            }
        }
        m_editProjectBtn->setEnabled(false);
        m_deleteProjectBtn->setEnabled(false);
        m_addGroupBtn->setEnabled(true);
        m_editGroupBtn->setEnabled(true);
        m_deleteGroupBtn->setEnabled(true);
    } else {
        m_selectedProjectId = -1;
        m_selectedGroupId = -1;
        m_addGroupBtn->setEnabled(false);
        m_editGroupBtn->setEnabled(false);
        m_deleteGroupBtn->setEnabled(false);
        m_editProjectBtn->setEnabled(false);
        m_deleteProjectBtn->setEnabled(false);
    }
}

void ProjectWindow::onAddProject() {
    QDialog dlg(this);
    dlg.setWindowTitle("添加项目");
    dlg.setMinimumWidth(350);
    auto *layout = new QFormLayout(&dlg);
    auto *nameEdit = new QLineEdit;
    auto *descEdit = new QLineEdit;
    layout->addRow("项目名:", nameEdit);
    layout->addRow("描述:", descEdit);
    auto *btn = new QPushButton("确定");
    layout->addRow(btn);

    connect(btn, &QPushButton::clicked, [&]() {
        if (nameEdit->text().trimmed().isEmpty()) return;
        Project p;
        p.courseId = m_course.id;
        p.name = nameEdit->text().trimmed();
        p.description = descEdit->text().trimmed();
        ProjectDAO::insert(p);
        dlg.accept();
    });
    if (dlg.exec() == QDialog::Accepted) refreshProjectTree();
}

void ProjectWindow::onEditProject() {
    if (m_selectedProjectId < 0) return;
    auto *p = ProjectDAO::findById(m_selectedProjectId);
    if (!p) return;

    QDialog dlg(this);
    dlg.setWindowTitle("编辑项目");
    dlg.setMinimumWidth(350);
    auto *layout = new QFormLayout(&dlg);
    auto *nameEdit = new QLineEdit(p->name);
    auto *descEdit = new QLineEdit(p->description);
    layout->addRow("项目名:", nameEdit);
    layout->addRow("描述:", descEdit);
    auto *btn = new QPushButton("确定");
    layout->addRow(btn);

    connect(btn, &QPushButton::clicked, [&]() {
        p->name = nameEdit->text().trimmed();
        p->description = descEdit->text().trimmed();
        ProjectDAO::update(*p);
        dlg.accept();
    });
    delete p;
    if (dlg.exec() == QDialog::Accepted) refreshProjectTree();
}

void ProjectWindow::onDeleteProject() {
    if (m_selectedProjectId < 0) return;
    auto ret = QMessageBox::question(this, "确认删除",
        "确定删除此项目及其下所有小组和成员？",
        QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        ProjectDAO::remove(m_selectedProjectId);
        refreshProjectTree();
    }
}

void ProjectWindow::onAddGroup() {
    if (m_selectedProjectId < 0) return;
    GroupDialog dlg(m_selectedProjectId, this);
    if (dlg.exec() == QDialog::Accepted) {
        Group g = dlg.getGroup();
        int groupId = GroupDAO::insert(g);
        if (groupId) {
            for (int sid : dlg.pendingStudentIds())
                GroupDAO::addMember(groupId, sid);
        }
        refreshProjectTree();
        refreshStudentTable();
    }
}

void ProjectWindow::onEditGroup() {
    if (m_selectedGroupId < 0) return;
    auto *g = GroupDAO::findById(m_selectedGroupId);
    if (!g) return;

    GroupDialog dlg(*g, this);
    if (dlg.exec() == QDialog::Accepted) {
        Group ng = dlg.getGroup();
        g->name = ng.name;
        g->topic = ng.topic;
        GroupDAO::update(*g);
        refreshProjectTree();
        refreshStudentTable();
    }
    delete g;
}

void ProjectWindow::onDeleteGroup() {
    if (m_selectedGroupId < 0) return;
    auto ret = QMessageBox::question(this, "确认删除",
        "确定删除此小组及其成员关系？",
        QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        GroupDAO::remove(m_selectedGroupId);
        refreshProjectTree();
        refreshStudentTable();
    }
}

void ProjectWindow::refreshStudentTable() {
    auto students = StudentDAO::findByCourseId(m_course.id);
    Queries::sortByStudentId(students);

    m_studentTable->setRowCount((int)students.size());

    for (int i = 0; i < (int)students.size(); ++i) {
        m_studentTable->setItem(i, 0, new QTableWidgetItem(students[i].studentId));
        m_studentTable->setItem(i, 1, new QTableWidgetItem(students[i].name));
        m_studentTable->setItem(i, 2, new QTableWidgetItem(students[i].className));

        QSqlQuery q(Database::instance().db());
        q.prepare(
            "SELECT g.name, g.topic FROM group_members gm "
            "JOIN `groups` g ON g.id = gm.group_id "
            "JOIN projects p ON p.id = g.project_id "
            "WHERE gm.student_id = ? AND p.course_id = ?"
        );
        q.addBindValue(students[i].id);
        q.addBindValue(m_course.id);
        q.exec();
        QString groupInfo;
        while (q.next()) {
            if (!groupInfo.isEmpty()) groupInfo += "; ";
            groupInfo += q.value(0).toString() + "(" + q.value(1).toString() + ")";
        }
        if (groupInfo.isEmpty()) groupInfo = "未分组";
        m_studentTable->setItem(i, 3, new QTableWidgetItem(groupInfo));
    }
}

void ProjectWindow::onManageStudents() {
    StudentDialog dlg(m_course.id, this);
    dlg.exec();
    refreshStudentTable();
    refreshProjectTree();
}

void ProjectWindow::onSearchStudent() {
    QString kw = m_searchEdit->text().trimmed();
    if (kw.isEmpty()) {
        refreshStudentTable();
        return;
    }

    auto students = StudentDAO::findByCourseId(m_course.id);
    Queries::sortByStudentId(students);
    auto *found = Queries::binarySearchById(students, kw);

    if (found) {
        for (int row = 0; row < m_studentTable->rowCount(); ++row) {
            auto *item = m_studentTable->item(row, 0);
            if (item && item->text() == kw) {
                m_studentTable->selectRow(row);
                m_studentInfoLabel->setText(
                    QString("找到: %1 %2 (%3) - %4")
                        .arg(found->studentId, found->name, found->className,
                             m_studentTable->item(row, 3)->text()));
                return;
            }
        }
        m_studentInfoLabel->setText(
            QString("找到学生 %1 %2，但不在当前课程中")
                .arg(found->studentId, found->name));
    } else {
        m_studentInfoLabel->setText("未找到该学号的学生");
    }
}

void ProjectWindow::onShowUngrouped() {
    auto projects = ProjectDAO::findByCourseId(m_course.id);

    // Build student-group graph using adjacency list
    // Map student index to vertex
    auto students = StudentDAO::findByCourseId(m_course.id);
    int n = (int)students.size();
    std::map<int, int> studentIdToIdx;

    for (int i = 0; i < n; ++i)
        studentIdToIdx[students[i].id] = i;

    GraphTraversal::AdjList graph(n);

    for (const auto &proj : projects) {
        auto groups = GroupDAO::findByProjectId(proj.id);
        for (const auto &g : groups) {
            auto members = GroupDAO::findMembers(g.id);
            std::vector<int> memberIndices;
            for (const auto &m : members) {
                auto it = studentIdToIdx.find(m.studentId);
                if (it != studentIdToIdx.end())
                    memberIndices.push_back(it->second);
            }
            for (size_t a = 0; a < memberIndices.size(); ++a) {
                for (size_t b = a + 1; b < memberIndices.size(); ++b) {
                    graph[memberIndices[a]].push_back(memberIndices[b]);
                    graph[memberIndices[b]].push_back(memberIndices[a]);
                }
            }
        }
    }

    // Find isolated vertices = students not connected to any group
    auto isolated = GraphTraversal::findIsolated(graph);

    QStringList result;
    for (int idx : isolated)
        result.append(students[idx].studentId + " " + students[idx].name);

    if (result.isEmpty()) {
        m_studentInfoLabel->setText("所有学生都已加入小组。");
    } else {
        m_studentInfoLabel->setText(
            "未加入任何小组的学生 (" + QString::number(result.size()) + "人):\n"
            + result.join(", "));
    }
}
