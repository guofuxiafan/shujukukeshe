#ifndef DAO_COURSESTUDENTDAO_H
#define DAO_COURSESTUDENTDAO_H

#include <QString>
#include <vector>

class CourseStudentDAO {
public:
    static bool addStudentToCourse(int courseId, int studentId);
    static bool removeStudentFromCourse(int courseId, int studentId);
    static std::vector<int> findStudentIdsInCourse(int courseId);
    static std::vector<int> findGroupedStudentIds(int projectId);
};

#endif
