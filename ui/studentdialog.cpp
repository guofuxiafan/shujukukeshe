#include "studentdialog.h"
#include "dao/studentdao.h"
#include "dao/coursestudentdao.h"
#include "algo/queries.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QTextEdit>
#include <QGroupBox>
#include <QLabel>
#include <algorithm>

StudentDialog::StudentDialog(int courseId, QWidget *parent)
    : QDialog(parent), m_courseId(courseId), m_managementMode(true)
{
    setWindowTitle("管理学生名单");
    setMinimumSize(500, 450);
    setupStudentManagement(courseId);
}

StudentDialog::StudentDialog(const Student &s, QWidget *parent)
    : QDialog(parent), m_editId(s.id)
{
    setWindowTitle(m_editId ? "编辑学生" : "添加学生");
    setMinimumWidth(350);

    auto *form = new QFormLayout;
    m_sidEdit = new QLineEdit;
    m_sidEdit->setPlaceholderText("如：2021001");
    m_sidEdit->setText(s.studentId);
    form->addRow("学号:", m_sidEdit);

    m_nameEdit = new QLineEdit;
    m_nameEdit->setPlaceholderText("如：张三");
    m_nameEdit->setText(s.name);
    form->addRow("姓名:", m_nameEdit);

    m_classEdit = new QLineEdit;
    m_classEdit->setPlaceholderText("如：计科2101");
    m_classEdit->setText(s.className);
    form->addRow("班级:", m_classEdit);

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
        if (m_sidEdit->text().trimmed().isEmpty() ||
            m_nameEdit->text().trimmed().isEmpty()) return;
        accept();
    });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

Student StudentDialog::getStudent() const {
    Student s;
    s.id = m_editId;
    s.studentId = m_sidEdit->text().trimmed();
    s.name = m_nameEdit->text().trimmed();
    s.className = m_classEdit->text().trimmed();
    return s;
}

void StudentDialog::setupStudentManagement(int courseId) {
    auto *mainLayout = new QVBoxLayout(this);

    auto *toolbar = new QHBoxLayout;
    m_addBtn = new QPushButton("添加学生");
    m_removeBtn = new QPushButton("移除所选");
    m_importBtn = new QPushButton("文本导入");
    m_sortBtn = new QPushButton("排序");
    m_clearAllBtn = new QPushButton("一键清空");
    toolbar->addWidget(m_addBtn);
    toolbar->addWidget(m_removeBtn);
    toolbar->addWidget(m_importBtn);
    toolbar->addWidget(m_sortBtn);
    toolbar->addWidget(m_clearAllBtn);
    toolbar->addStretch();

    m_searchBox = new QLineEdit;
    m_searchBox->setPlaceholderText("按学号搜索...");
    toolbar->addWidget(new QLabel("搜索:"));
    toolbar->addWidget(m_searchBox);
    mainLayout->addLayout(toolbar);

    m_studentList = new QListWidget;
    mainLayout->addWidget(m_studentList);

    auto *closeBtn = new QPushButton("关闭");
    mainLayout->addWidget(closeBtn);

    connect(m_addBtn, &QPushButton::clicked, this, &StudentDialog::onAddStudent);
    connect(m_removeBtn, &QPushButton::clicked, this, &StudentDialog::onRemoveStudent);
    connect(m_importBtn, &QPushButton::clicked, this, &StudentDialog::onImportByText);
    connect(m_sortBtn, &QPushButton::clicked, this, &StudentDialog::onSort);
    connect(m_searchBox, &QLineEdit::returnPressed, this, &StudentDialog::onSearch);
    connect(m_clearAllBtn, &QPushButton::clicked, this, &StudentDialog::onClearAll);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    refreshStudentList();
}

void StudentDialog::refreshStudentList() {
    m_studentList->clear();
    auto students = StudentDAO::findByCourseId(m_courseId);
    for (const auto &s : students) {
        auto *item = new QListWidgetItem(
            QString("%1 %2 (%3)").arg(s.studentId, s.name, s.className));
        item->setData(Qt::UserRole, s.id);
        m_studentList->addItem(item);
    }
}

void StudentDialog::onAddStudent() {
    StudentDialog dlg(Student(), this);
    if (dlg.exec() == QDialog::Accepted) {
        Student s = dlg.getStudent();
        StudentDAO::insert(s);
        auto *found = StudentDAO::findByStudentId(s.studentId);
        if (found) {
            CourseStudentDAO::addStudentToCourse(m_courseId, found->id);
            delete found;
        }
        refreshStudentList();
    }
}

void StudentDialog::onRemoveStudent() {
    auto *item = m_studentList->currentItem();
    if (!item) return;
    int studentId = item->data(Qt::UserRole).toInt();
    CourseStudentDAO::removeStudentFromCourse(m_courseId, studentId);
    refreshStudentList();
}

void StudentDialog::onImportByText() {
    QDialog dlg(this);
    dlg.setWindowTitle("文本导入学生");
    dlg.setMinimumSize(400, 300);
    auto *layout = new QVBoxLayout(&dlg);
    auto *label = new QLabel("每行一个学生，格式: 学号,姓名,班级");
    auto *edit = new QTextEdit;
    auto *btn = new QPushButton("导入");
    layout->addWidget(label);
    layout->addWidget(edit);
    layout->addWidget(btn);

    connect(btn, &QPushButton::clicked, [&]() {
        QString text = edit->toPlainText().trimmed();
        for (const QString &line : text.split('\n')) {
            QStringList parts = line.trimmed().split(',');
            if (parts.size() < 2) continue;
            Student s;
            s.studentId = parts[0].trimmed();
            s.name = parts[1].trimmed();
            s.className = parts.size() > 2 ? parts[2].trimmed() : "";
            StudentDAO::insert(s);
            auto *found = StudentDAO::findByStudentId(s.studentId);
            if (found) {
                CourseStudentDAO::addStudentToCourse(m_courseId, found->id);
                delete found;
            }
        }
        dlg.accept();
        refreshStudentList();
    });
    dlg.exec();
}

void StudentDialog::onSort() {
    auto students = StudentDAO::findByCourseId(m_courseId);
    Queries::sortByStudentId(students);

    m_studentList->clear();
    std::vector<QPair<int, QString>> items;
    for (const auto &s : students) {
        items.push_back({s.id, QString("%1 %2 (%3)").arg(s.studentId, s.name, s.className)});
    }
    std::sort(items.begin(), items.end(),
              [](const QPair<int,QString> &a, const QPair<int,QString> &b) {
                  return a.second < b.second;
              });
    for (const auto &p : items) {
        auto *item = new QListWidgetItem(p.second);
        item->setData(Qt::UserRole, p.first);
        m_studentList->addItem(item);
    }
}

void StudentDialog::onSearch() {
    QString kw = m_searchBox->text().trimmed();
    if (kw.isEmpty()) {
        refreshStudentList();
        return;
    }
    auto students = StudentDAO::findByCourseId(m_courseId);
    Queries::sortByStudentId(students);
    auto *found = Queries::binarySearchById(students, kw);

    m_studentList->clear();
    if (found) {
        auto *item = new QListWidgetItem(
            QString("%1 %2 (%3)").arg(found->studentId, found->name, found->className));
        item->setData(Qt::UserRole, found->id);
        m_studentList->addItem(item);
    } else {
        m_studentList->addItem("未找到该学号的学生");
    }
}

void StudentDialog::onClearAll() {
    auto students = StudentDAO::findByCourseId(m_courseId);
    if (students.empty()) return;

    auto ret = QMessageBox::warning(this, "确认清空",
        QString("确定要移除当前课程中全部 %1 名学生吗？\n此操作不可恢复。").arg(students.size()),
        QMessageBox::Yes | QMessageBox::No);
    if (ret != QMessageBox::Yes) return;

    for (const auto &s : students)
        CourseStudentDAO::removeStudentFromCourse(m_courseId, s.id);
    refreshStudentList();
}
