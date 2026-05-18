#ifndef MODEL_GROUPMEMBER_H
#define MODEL_GROUPMEMBER_H

struct GroupMember {
    int id = 0;
    int groupId = 0;
    int studentId = 0;
    QString studentName;
    QString studentSid;
};

#endif
