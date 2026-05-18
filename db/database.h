#ifndef DB_DATABASE_H
#define DB_DATABASE_H

#include <QSqlDatabase>
#include <QString>

class Database {
public:
    static Database& instance();

    bool connect(const QString &host, int port,
                 const QString &dbName,
                 const QString &user, const QString &password);
    void close();
    QSqlDatabase& db();
    bool isOpen() const;

    bool initTables();

private:
    Database() = default;
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    QSqlDatabase m_db;
};

#endif
