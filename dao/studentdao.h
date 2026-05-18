#ifndef DAO_STUDENTDAO_H
#define DAO_STUDENTDAO_H

#include <QString>
#include <vector>
#include "model/student.h"

class StudentDAO {
public:
    static std::vector<Student> findAll();
    static Student* findById(int id);
    static Student* findByStudentId(const QString &sid);
    static std::vector<Student> findByCourseId(int courseId);
    static bool insert(const Student &s);
    static bool update(const Student &s);
    static bool remove(int id);
};

#endif
