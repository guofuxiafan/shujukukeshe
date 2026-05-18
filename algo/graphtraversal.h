#ifndef ALGO_GRAPHTRAVERSAL_H
#define ALGO_GRAPHTRAVERSAL_H

#include <vector>
#include <list>
#include <queue>
#include <set>
#include <QString>

class GraphTraversal {
public:
    using AdjList = std::vector<std::list<int>>;

    static std::vector<int> DFS(const AdjList &graph, int start);
    static std::vector<int> BFS(const AdjList &graph, int start);
    static std::vector<int> findIsolated(const AdjList &graph);
    static std::vector<std::vector<int>> connectedComponents(const AdjList &graph);
    static std::vector<int> shortestPath(const AdjList &graph, int start, int end);
};

#endif
