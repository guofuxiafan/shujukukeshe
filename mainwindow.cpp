#include "mainwindow.h"
#include "ui/aichatwidget.h"
#include "ui/coursedialog.h"
#include "ui/projectwindow.h"
#include "db/database.h"
#include "dao/coursedao.h"
#include "algo/queries.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QLabel>
#include <QMenuBar>
#include <QAction>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QFormLayout>
#include <QSettings>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("小组作业管理系统");
    resize(950, 600);

    auto *central = new QWidget;
    setCentralWidget(central);
    setupUI();

    auto *menuBar = this->menuBar();
    auto *dbMenu = menuBar->addMenu("数据库");
    auto *connectAction = dbMenu->addAction("连接设置...");
    connect(connectAction, &QAction::triggered, this, &MainWindow::onConnectDB);

    QSettings settings("GroupworkMgmt", "DBConfig");
    if (settings.contains("db/host")) {
        bool ok = Database::instance().connect(
            settings.value("db/host").toString(),
            settings.value("db/port").toInt(),
            settings.value("db/dbName").toString(),
            settings.value("db/user").toString(),
            settings.value("db/password").toString());
        if (ok) {
            Database::instance().initTables();
            loadCourseList();
        }
    }
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    m_splitter = new QSplitter(Qt::Horizontal, this);
    auto *centralLayout = new QVBoxLayout(centralWidget());
    centralLayout->setContentsMargins(4, 4, 4, 4);

    // Left panel: course list
    auto *leftPanel = new QWidget;
    auto *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    auto *courseLabel = new QLabel("<b>课程列表</b>");
    leftLayout->addWidget(courseLabel);

    m_courseList = new QListWidget;
    m_courseList->setMinimumWidth(220);
    leftLayout->addWidget(m_courseList);

    auto *btnLayout = new QHBoxLayout;
    m_addCourseBtn = new QPushButton("添加");
    m_deleteCourseBtn = new QPushButton("删除");
    btnLayout->addWidget(m_addCourseBtn);
    btnLayout->addWidget(m_deleteCourseBtn);
    leftLayout->addLayout(btnLayout);

    // Right panel: global AI
    auto *rightPanel = new QWidget;
    auto *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(0, 0, 0, 0);

    m_globalAI = new AIChatWidget;
    QString schema =
        "courses(id, name, semester)\n"
        "students(id PK, student_id=学号, name, class_name)\n"
        "course_students(course_id FK->courses.id, student_id FK->students.id) -- 课程-学生关联表\n"
        "projects(id, course_id FK->courses.id, name, description)\n"
        "`groups`(id, project_id FK->projects.id, name, topic)\n"
        "group_members(id, group_id FK->groups.id, student_id FK->students.id)\n"
        "\n"
        "注意: students 表存储所有学生, 查某课程的学生必须 JOIN course_students\n";
    m_globalAI->setDbSchema(schema);
    m_globalAI->setSqlExecutor([](const QString &sql) -> QString {
        QSqlQuery q(Database::instance().db());
        if (!q.exec(sql)) return "SQL错误: " + q.lastError().text();
        QString result;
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
    rightLayout->addWidget(m_globalAI);

    m_splitter->addWidget(leftPanel);
    m_splitter->addWidget(rightPanel);
    m_splitter->setStretchFactor(0, 1);
    m_splitter->setStretchFactor(1, 2);

    centralLayout->addWidget(m_splitter);

    connect(m_addCourseBtn, &QPushButton::clicked, this, &MainWindow::onAddCourse);
    connect(m_deleteCourseBtn, &QPushButton::clicked, this, &MainWindow::onDeleteCourse);
    connect(m_courseList, &QListWidget::itemDoubleClicked, this, &MainWindow::onOpenCourse);
}

void MainWindow::onConnectDB() {
    QSettings settings("GroupworkMgmt", "DBConfig");

    QDialog dlg(this);
    dlg.setWindowTitle("MySQL 连接设置");
    dlg.setMinimumWidth(320);

    auto *layout = new QFormLayout(&dlg);
    auto *hostEdit = new QLineEdit(
        settings.value("db/host", "localhost").toString());
    auto *portEdit = new QLineEdit(
        settings.value("db/port", "3306").toString());
    auto *dbNameEdit = new QLineEdit(
        settings.value("db/dbName", "groupwork_management").toString());
    auto *userEdit = new QLineEdit(
        settings.value("db/user", "root").toString());
    auto *passEdit = new QLineEdit(
        settings.value("db/password", "").toString());
    passEdit->setEchoMode(QLineEdit::Password);

    layout->addRow("主机:", hostEdit);
    layout->addRow("端口:", portEdit);
    layout->addRow("数据库:", dbNameEdit);
    layout->addRow("用户名:", userEdit);
    layout->addRow("密码:", passEdit);

    auto *btn = new QPushButton("连接");
    layout->addRow(btn);

    connect(btn, &QPushButton::clicked, [&]() {
        bool ok = Database::instance().connect(
            hostEdit->text(), portEdit->text().toInt(),
            dbNameEdit->text(), userEdit->text(), passEdit->text());
        if (ok) {
            Database::instance().initTables();
            settings.setValue("db/host", hostEdit->text());
            settings.setValue("db/port", portEdit->text());
            settings.setValue("db/dbName", dbNameEdit->text());
            settings.setValue("db/user", userEdit->text());
            settings.setValue("db/password", passEdit->text());
            settings.sync();
            QMessageBox::information(&dlg, "成功", "数据库连接成功！");
            dlg.accept();
        } else {
            QMessageBox::warning(&dlg, "失败", "数据库连接失败，请检查设置。");
        }
    });

    dlg.exec();
    loadCourseList();
}

void MainWindow::loadCourseList() {
    m_courseList->clear();
    if (!Database::instance().isOpen()) return;

    auto courses = CourseDAO::findAll();
    // Sort by semester then name using std::sort
    std::sort(courses.begin(), courses.end(),
              [](const Course &a, const Course &b) {
                  if (a.semester != b.semester)
                      return a.semester > b.semester;
                  return a.name < b.name;
              });

    for (const auto &c : courses) {
        auto *item = new QListWidgetItem(c.name + " (" + c.semester + ")");
        item->setData(Qt::UserRole, c.id);
        m_courseList->addItem(item);
    }
}

void MainWindow::onAddCourse() {
    CourseDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Course c = dlg.getCourse();
        CourseDAO::insert(c);
        loadCourseList();
    }
}

void MainWindow::onOpenCourse(QListWidgetItem *item) {
    int courseId = item->data(Qt::UserRole).toInt();
    auto *c = CourseDAO::findById(courseId);
    if (!c) return;

    ProjectWindow dlg(*c, this);
    dlg.exec();
    delete c;
}

void MainWindow::onDeleteCourse() {
    auto *item = m_courseList->currentItem();
    if (!item) return;
    int id = item->data(Qt::UserRole).toInt();

    auto ret = QMessageBox::question(this, "确认删除",
        "删除课程将同时删除其下所有项目、小组和成员关系。确定？",
        QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        CourseDAO::remove(id);
        loadCourseList();
    }
}
