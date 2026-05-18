#ifndef UI_PROJECTWINDOW_H
#define UI_PROJECTWINDOW_H

#include <QDialog>
#include <QTabWidget>
#include <QTreeWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "model/course.h"

class AIChatWidget;

class ProjectWindow : public QDialog {
    Q_OBJECT
public:
    explicit ProjectWindow(const Course &course, QWidget *parent = nullptr);

private slots:
    void onAddProject();
    void onEditProject();
    void onDeleteProject();
    void onAddGroup();
    void onEditGroup();
    void onDeleteGroup();
    void onManageStudents();
    void onSearchStudent();
    void onShowUngrouped();
    void onProjectSelected();

private:
    void refreshProjectTree();
    void refreshStudentTable();
    void refreshStudentComboInfo();
    void addProjectNode(int projectId, const QString &name);
    void addGroupNode(QTreeWidgetItem *parent, int groupId,
                      const QString &name, const QString &topic);

    Course m_course;

    QTabWidget    *m_tabs;

    // Tab1: 项目与小组
    QTreeWidget   *m_projectTree;
    QPushButton   *m_addProjectBtn;
    QPushButton   *m_editProjectBtn;
    QPushButton   *m_deleteProjectBtn;
    QPushButton   *m_addGroupBtn;
    QPushButton   *m_editGroupBtn;
    QPushButton   *m_deleteGroupBtn;

    // Tab2: 学生名单
    QTableWidget  *m_studentTable;
    QLineEdit     *m_searchEdit;
    QPushButton   *m_searchBtn;
    QPushButton   *m_manageStudentsBtn;
    QPushButton   *m_showUngroupedBtn;
    QLabel        *m_studentInfoLabel;

    // Tab3: AI 问答
    AIChatWidget  *m_courseAI;

    int m_selectedProjectId = -1;
    int m_selectedGroupId = -1;
};

#endif
