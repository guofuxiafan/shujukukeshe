#ifndef ALGO_COURSETREE_H
#define ALGO_COURSETREE_H

#include <QString>
#include <vector>
#include <map>
#include <queue>
#include <functional>

class CourseTree {
public:
    struct Node {
        int id;
        QString name;
        QString extra; // topic or description
        int type = 0;
        std::vector<Node*> children;
    };

    static void preOrder(Node *root, std::function<void(Node*)> visit);
    static void postOrder(Node *root, std::function<void(Node*)> visit);
    static void levelOrder(Node *root, std::function<void(Node*)> visit);
    static void deleteTree(Node *root);
};

#endif
