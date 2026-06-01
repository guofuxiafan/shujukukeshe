#include "studentdialog.h"
#include "dao/studentdao.h"
#include "dao/coursestudentdao.h"
#include "algo/queries.h"
#include "db/database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QLabel>
#include <QSqlQuery>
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
    m_sortBtn = new QPushButton("排序");
    m_clearAllBtn = new QPushButton("一键清空");
    toolbar->addWidget(m_addBtn);
    toolbar->addWidget(m_removeBtn);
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
    QSqlQuery q(Database::instance().db());
    q.prepare(
        "SELECT id, student_id, name, class_name FROM students "
        "WHERE id NOT IN (SELECT student_id FROM course_students WHERE course_id = ?) "
        "ORDER BY student_id");
    q.addBindValue(m_courseId);
    q.exec();

    std::vector<Student> available;
    while (q.next()) {
        Student s;
        s.id = q.value(0).toInt();
        s.studentId = q.value(1).toString();
        s.name = q.value(2).toString();
        s.className = q.value(3).toString();
        available.push_back(s);
    }

    if (available.empty()) {
        QMessageBox::information(this, "提示", "所有学生已加入该课程。");
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle("添加学生到课程");
    dlg.setMinimumSize(450, 420);
    auto *layout = new QVBoxLayout(&dlg);

    auto *searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("搜索学号或姓名...");
    layout->addWidget(searchEdit);

    auto *list = new QListWidget;
    std::vector<QListWidgetItem*> allItems;
    for (const auto &s : available) {
        auto *item = new QListWidgetItem(
            QString("%1 %2 (%3)").arg(s.studentId, s.name, s.className));
        item->setData(Qt::UserRole, s.id);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
        list->addItem(item);
        allItems.push_back(item);
    }
    layout->addWidget(list);

    auto *bottomLayout = new QHBoxLayout;
    auto *selectAllBtn = new QPushButton("全选");
    auto *deselectAllBtn = new QPushButton("取消全选");
    auto *okBtn = new QPushButton("确定");
    auto *cancelBtn = new QPushButton("取消");
    okBtn->setDefault(true);
    bottomLayout->addWidget(selectAllBtn);
    bottomLayout->addWidget(deselectAllBtn);
    bottomLayout->addStretch();
    bottomLayout->addWidget(okBtn);
    bottomLayout->addWidget(cancelBtn);
    layout->addLayout(bottomLayout);

    connect(searchEdit, &QLineEdit::textChanged, [list, &allItems](const QString &kw) {
        for (auto *item : allItems) {
            item->setHidden(!kw.isEmpty() && !item->text().contains(kw, Qt::CaseInsensitive));
        }
    });

    connect(selectAllBtn, &QPushButton::clicked, [list, &allItems]() {
        for (int i = 0; i < list->count(); ++i) {
            auto *item = list->item(i);
            if (!item->isHidden())
                item->setCheckState(Qt::Checked);
        }
    });

    connect(deselectAllBtn, &QPushButton::clicked, [list]() {
        for (int i = 0; i < list->count(); ++i)
            list->item(i)->setCheckState(Qt::Unchecked);
    });

    connect(okBtn, &QPushButton::clicked, [&dlg, list, this]() {
        int count = 0;
        for (int i = 0; i < list->count(); ++i) {
            auto *item = list->item(i);
            if (item->checkState() == Qt::Checked) {
                CourseStudentDAO::addStudentToCourse(m_courseId,
                    item->data(Qt::UserRole).toInt());
                count++;
            }
        }
        if (count > 0)
            refreshStudentList();
        dlg.accept();
    });

    connect(cancelBtn, &QPushButton::clicked, &dlg, &QDialog::reject);

    dlg.exec();
}

void StudentDialog::onRemoveStudent() {
    auto *item = m_studentList->currentItem();
    if (!item) return;
    int studentId = item->data(Qt::UserRole).toInt();
    CourseStudentDAO::removeStudentFromCourse(m_courseId, studentId);
    refreshStudentList();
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
