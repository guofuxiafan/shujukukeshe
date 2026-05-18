#ifndef UI_STUDENTDIALOG_H
#define UI_STUDENTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <vector>
#include "model/student.h"

class StudentDialog : public QDialog {
    Q_OBJECT
public:
    explicit StudentDialog(int courseId, QWidget *parent = nullptr);

    // for adding/editing a single student
    explicit StudentDialog(const Student &s, QWidget *parent = nullptr);

    Student getStudent() const;

private slots:
    void onAddStudent();
    void onRemoveStudent();
    void onImportByText();
    void onSort();
    void onSearch();
    void onClearAll();

private:
    void setupStudentManagement(int courseId);
    void refreshStudentList();
    int  m_courseId;
    int  m_editId = 0;
    bool m_managementMode = false;

    QListWidget   *m_studentList;
    QPushButton   *m_addBtn;
    QPushButton   *m_removeBtn;
    QPushButton   *m_importBtn;
    QPushButton   *m_sortBtn;
    QPushButton   *m_clearAllBtn;
    QLineEdit     *m_searchBox;

    // single student mode fields
    QLineEdit     *m_sidEdit;
    QLineEdit     *m_nameEdit;
    QLineEdit     *m_classEdit;
};

#endif
