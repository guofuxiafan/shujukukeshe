#ifndef MODEL_GROUP_H
#define MODEL_GROUP_H

#include <QString>

struct Group {
    int id = 0;
    int projectId = 0;
    QString name;
    QString topic;
};

#endif
