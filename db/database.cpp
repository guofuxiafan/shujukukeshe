#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

static const QString CONNECTION_NAME = "groupwork_conn";

Database& Database::instance() {
    static Database inst;
    return inst;
}

Database::~Database() {
    close();
}

bool Database::connect(const QString &host, int port,
                       const QString &dbName,
                       const QString &user, const QString &password) {
    if (m_db.isOpen()) return true;

    m_db = QSqlDatabase::addDatabase("QMYSQL", CONNECTION_NAME);
    m_db.setHostName(host);
    m_db.setPort(port);
    m_db.setDatabaseName(dbName);
    m_db.setUserName(user);
    m_db.setPassword(password);

    if (!m_db.open()) {
        qWarning() << "Database connection failed:" << m_db.lastError().text();
        return false;
    }
    qDebug() << "Database connected:" << host << dbName;
    return true;
}

void Database::close() {
    if (m_db.isOpen()) {
        m_db.close();
    }
    QSqlDatabase::removeDatabase(CONNECTION_NAME);
}

QSqlDatabase& Database::db() {
    return m_db;
}

bool Database::isOpen() const {
    return m_db.isOpen();
}

bool Database::initTables() {
    if (!m_db.isOpen()) return false;

    QSqlQuery q(m_db);

    const QStringList stmts = {
        R"(
            CREATE TABLE IF NOT EXISTS courses (
                id INT AUTO_INCREMENT PRIMARY KEY,
                name VARCHAR(100) NOT NULL,
                semester VARCHAR(20),
                created_at DATETIME DEFAULT NOW()
            )
        )",
        R"(
            CREATE TABLE IF NOT EXISTS students (
                id INT AUTO_INCREMENT PRIMARY KEY,
                student_id VARCHAR(20) NOT NULL UNIQUE,
                name VARCHAR(50) NOT NULL,
                class_name VARCHAR(50)
            )
        )",
        R"(
            CREATE TABLE IF NOT EXISTS course_students (
                id INT AUTO_INCREMENT PRIMARY KEY,
                course_id INT NOT NULL,
                student_id INT NOT NULL,
                UNIQUE (course_id, student_id),
                FOREIGN KEY (course_id) REFERENCES courses(id) ON DELETE CASCADE,
                FOREIGN KEY (student_id) REFERENCES students(id) ON DELETE CASCADE
            )
        )",
        R"(
            CREATE TABLE IF NOT EXISTS projects (
                id INT AUTO_INCREMENT PRIMARY KEY,
                course_id INT NOT NULL,
                name VARCHAR(200) NOT NULL,
                description TEXT,
                created_at DATETIME DEFAULT NOW(),
                FOREIGN KEY (course_id) REFERENCES courses(id) ON DELETE CASCADE
            )
        )",
        R"(
            CREATE TABLE IF NOT EXISTS `groups` (
                id INT AUTO_INCREMENT PRIMARY KEY,
                project_id INT NOT NULL,
                name VARCHAR(100) NOT NULL,
                topic VARCHAR(500),
                FOREIGN KEY (project_id) REFERENCES projects(id) ON DELETE CASCADE
            )
        )",
        R"(
            CREATE TABLE IF NOT EXISTS group_members (
                id INT AUTO_INCREMENT PRIMARY KEY,
                group_id INT NOT NULL,
                student_id INT NOT NULL,
                UNIQUE (group_id, student_id),
                FOREIGN KEY (group_id) REFERENCES `groups`(id) ON DELETE CASCADE,
                FOREIGN KEY (student_id) REFERENCES students(id) ON DELETE CASCADE
            )
        )"
    };

    for (const auto &sql : stmts) {
        if (!q.exec(sql)) {
            qWarning() << "Table init failed:" << q.lastError().text();
            return false;
        }
    }
    qDebug() << "Tables initialized.";
    return true;
}
