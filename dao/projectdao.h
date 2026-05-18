#ifndef DAO_PROJECTDAO_H
#define DAO_PROJECTDAO_H

#include <QString>
#include <vector>
#include "model/project.h"

class ProjectDAO {
public:
    static std::vector<Project> findByCourseId(int courseId);
    static Project* findById(int id);
    static bool insert(const Project &p);
    static bool update(const Project &p);
    static bool remove(int id);
};

#endif
