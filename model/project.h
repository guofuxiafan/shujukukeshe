#ifndef MODEL_PROJECT_H
#define MODEL_PROJECT_H

#include <QString>
#include <QDateTime>

struct Project {
    int id = 0;
    int courseId = 0;
    QString name;
    QString description;
    QDateTime createdAt;
};

#endif
