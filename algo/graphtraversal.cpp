#include "graphtraversal.h"
#include <algorithm>

std::vector<int> GraphTraversal::DFS(const AdjList &graph, int start) {
    std::vector<int> order;
    std::vector<bool> visited(graph.size(), false);
    std::vector<int> stack;
    stack.push_back(start);

    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        if (!visited[v]) {
            visited[v] = true;
            order.push_back(v);
            for (auto it = graph[v].rbegin(); it != graph[v].rend(); ++it) {
                if (!visited[*it])
                    stack.push_back(*it);
            }
        }
    }
    return order;
}

std::vector<int> GraphTraversal::BFS(const AdjList &graph, int start) {
    std::vector<int> order;
    std::vector<bool> visited(graph.size(), false);
    std::queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        order.push_back(v);
        for (int neighbor : graph[v]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    return order;
}

std::vector<int> GraphTraversal::findIsolated(const AdjList &graph) {
    std::vector<int> isolated;
    for (int i = 0; i < (int)graph.size(); ++i) {
        bool hasEdge = !graph[i].empty();
        if (!hasEdge) {
            bool pointedTo = false;
            for (int j = 0; j < (int)graph.size() && !pointedTo; ++j) {
                for (int neigh : graph[j]) {
                    if (neigh == i) { pointedTo = true; break; }
                }
            }
            if (!pointedTo)
                isolated.push_back(i);
        }
    }
    return isolated;
}

std::vector<std::vector<int>> GraphTraversal::connectedComponents(const AdjList &graph) {
    std::vector<bool> visited(graph.size(), false);
    std::vector<std::vector<int>> components;

    for (int i = 0; i < (int)graph.size(); ++i) {
        if (!visited[i]) {
            auto order = BFS(graph, i);
            for (int v : order) visited[v] = true;
            components.push_back(order);
        }
    }
    return components;
}

std::vector<int> GraphTraversal::shortestPath(const AdjList &graph, int start, int end) {
    std::vector<int> parent(graph.size(), -1);
    std::vector<bool> visited(graph.size(), false);
    std::queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front(); q.pop();
        if (v == end) break;
        for (int neighbor : graph[v]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = v;
                q.push(neighbor);
            }
        }
    }

    std::vector<int> path;
    if (!visited[end]) return path;
    for (int v = end; v != -1; v = parent[v])
        path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}
