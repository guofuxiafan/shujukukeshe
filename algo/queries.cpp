#include "queries.h"
#include <algorithm>
#include <set>

void Queries::sortByStudentId(std::vector<Student> &students) {
    std::sort(students.begin(), students.end(),
              [](const Student &a, const Student &b) {
                  return a.studentId < b.studentId;
              });
}

Student* Queries::binarySearchById(const std::vector<Student> &students,
                                    const QString &studentId) {
    auto it = std::lower_bound(students.begin(), students.end(), studentId,
        [](const Student &s, const QString &id) {
            return s.studentId < id;
        });
    if (it != students.end() && it->studentId == studentId) {
        return const_cast<Student*>(&(*it));
    }
    return nullptr;
}

void Queries::sortByName(std::vector<Student> &students) {
    std::sort(students.begin(), students.end(),
              [](const Student &a, const Student &b) {
                  return a.name < b.name;
              });
}

std::vector<Student> Queries::findUngroupedStudents(
    const std::vector<Student> &courseStudents,
    const std::vector<int> &groupedIds) {

    std::set<int> groupedSet(groupedIds.begin(), groupedIds.end());
    std::vector<Student> ungrouped;
    for (const auto &s : courseStudents) {
        if (groupedSet.find(s.id) == groupedSet.end())
            ungrouped.push_back(s);
    }
    return ungrouped;
}
