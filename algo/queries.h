#ifndef ALGO_QUERIES_H
#define ALGO_QUERIES_H

#include <vector>
#include <QString>
#include "model/student.h"

class Queries {
public:
    static void sortByStudentId(std::vector<Student> &students);

    static Student* binarySearchById(const std::vector<Student> &students,
                                      const QString &studentId);

    static void sortByName(std::vector<Student> &students);

    static std::vector<Student> findUngroupedStudents(
        const std::vector<Student> &courseStudents,
        const std::vector<int> &groupedIds);
};

#endif
