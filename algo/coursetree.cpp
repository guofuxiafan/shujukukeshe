#include "coursetree.h"

void CourseTree::preOrder(Node *root, std::function<void(Node*)> visit) {
    if (!root) return;
    visit(root);
    for (auto *child : root->children)
        preOrder(child, visit);
}

void CourseTree::postOrder(Node *root, std::function<void(Node*)> visit) {
    if (!root) return;
    for (auto *child : root->children)
        postOrder(child, visit);
    visit(root);
}

void CourseTree::levelOrder(Node *root, std::function<void(Node*)> visit) {
    if (!root) return;
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node *node = q.front();
        q.pop();
        visit(node);
        for (auto *child : node->children)
            q.push(child);
    }
}

void CourseTree::deleteTree(Node *root) {
    if (!root) return;
    for (auto *child : root->children)
        deleteTree(child);
    delete root;
}
