#ifndef MODEL_COURSE_H
#define MODEL_COURSE_H

#include <QString>
#include <QDateTime>

struct Course {
    int id = 0;
    QString name;
    QString semester;
    QDateTime createdAt;
};

#endif
