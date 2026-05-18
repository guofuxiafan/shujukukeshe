#include "coursedialog.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

CourseDialog::CourseDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("添加课程");
    setMinimumWidth(350);

    auto *form = new QFormLayout;
    m_nameEdit = new QLineEdit;
    m_nameEdit->setPlaceholderText("如：数据结构与算法");
    form->addRow("课程名称:", m_nameEdit);

    m_semesterEdit = new QLineEdit;
    m_semesterEdit->setPlaceholderText("如：2025春");
    form->addRow("学期:", m_semesterEdit);

    auto *btnLayout = new QHBoxLayout;
    auto *okBtn = new QPushButton("确定");
    auto *cancelBtn = new QPushButton("取消");
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(form);
    mainLayout->addSpacing(10);
    mainLayout->addLayout(btnLayout);

    connect(okBtn, &QPushButton::clicked, this, [this]() {
        if (m_nameEdit->text().trimmed().isEmpty()) return;
        accept();
    });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

CourseDialog::CourseDialog(const Course &course, QWidget *parent)
    : CourseDialog(parent)
{
    setWindowTitle("编辑课程");
    m_editId = course.id;
    m_nameEdit->setText(course.name);
    m_semesterEdit->setText(course.semester);
}

Course CourseDialog::getCourse() const {
    Course c;
    c.id = m_editId;
    c.name = m_nameEdit->text().trimmed();
    c.semester = m_semesterEdit->text().trimmed();
    return c;
}
