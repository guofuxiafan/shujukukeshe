#ifndef DAO_GROUPDAO_H
#define DAO_GROUPDAO_H

#include <QString>
#include <vector>
#include "model/group.h"
#include "model/groupmember.h"

class GroupDAO {
public:
    static std::vector<Group> findByProjectId(int projectId);
    static Group* findById(int id);
    static int insert(const Group &g);
    static bool update(const Group &g);
    static bool remove(int id);

    static std::vector<GroupMember> findMembers(int groupId);
    static bool addMember(int groupId, int studentId);
    static bool removeMember(int groupMemberId);
};

#endif
