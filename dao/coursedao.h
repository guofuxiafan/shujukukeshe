#ifndef DAO_COURSEDAO_H
#define DAO_COURSEDAO_H

#include <QString>
#include <vector>
#include "model/course.h"

class CourseDAO {
public:
    static std::vector<Course> findAll();
    static Course* findById(int id);
    static bool insert(const Course &c);
    static bool update(const Course &c);
    static bool remove(int id);
};

#endif
