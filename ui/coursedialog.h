#ifndef UI_COURSEDIALOG_H
#define UI_COURSEDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include "model/course.h"

class CourseDialog : public QDialog {
    Q_OBJECT
public:
    explicit CourseDialog(QWidget *parent = nullptr);
    explicit CourseDialog(const Course &course, QWidget *parent = nullptr);

    Course getCourse() const;

private:
    QLineEdit *m_nameEdit;
    QLineEdit *m_semesterEdit;
    int m_editId = 0;
};

#endif
