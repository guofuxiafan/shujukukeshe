#ifndef UI_GROUPDIALOG_H
#define UI_GROUPDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QListWidget>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QVector>
#include "model/group.h"

class GroupDialog : public QDialog {
    Q_OBJECT
public:
    explicit GroupDialog(int projectId, QWidget *parent = nullptr);
    explicit GroupDialog(const Group &g, QWidget *parent = nullptr);

    Group getGroup() const;
    QVector<int> pendingStudentIds() const { return m_pendingStudentIds; }

private slots:
    void onAddMember();
    void onRemoveMember();
    void onAddNewStudent();

private:
    void refreshMembers();

    int m_projectId;
    int m_editId = 0;

    QLineEdit   *m_nameEdit;
    QLineEdit   *m_topicEdit;
    QListWidget *m_memberList;
    QComboBox   *m_studentCombo;
    QPushButton *m_addMemberBtn;
    QPushButton *m_removeMemberBtn;
    QPushButton *m_addStudentBtn;
    QVector<int> m_pendingStudentIds;
};

#endif
