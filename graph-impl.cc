#include "graph.h"
#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

Graph::Graph(int vertices) : V(vertices) {
    adj.resize(V);
}

void Graph::addEdge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

int Graph::getVertices() const {
    return V;
}

const vector<vector<int>>& Graph::getAdjacencyList() const {
    return adj;
}

// Bipartite check using BFS 2-coloring
pair<bool, vector<int>> Graph::isBipartite() {
    vector<int> color(V, -1);
    queue<int> q;
    
    for (int start = 0; start < V; start++) {
        if (color[start] == -1) {
            color[start] = 0;
            q.push(start);
            
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                
                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        // Found odd cycle
                        vector<int> cycle = findOddCycle(u, v, color);
                        return {false, cycle};
                    }
                }
            }
        }
    }
    return {true, color};
}

// Find odd cycle when bipartite check fails
vector<int> Graph::findOddCycle(int u, int v, const vector<int>& /* color */) {
    vector<int> parent(V, -1);
    queue<int> q;
    q.push(u);
    parent[u] = u;
    
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        
        for (int next : adj[curr]) {
            if (parent[next] == -1) {
                parent[next] = curr;
                q.push(next);
            }
        }
    }
    
    // Reconstruct cycle (best-effort; not guaranteed shortest odd cycle)
    vector<int> cycle;
    int curr = v;
    while (curr != u && curr != -1) {
        cycle.push_back(curr);
        curr = parent[curr];
    }
    if (curr == u) cycle.push_back(u);
    reverse(cycle.begin(), cycle.end());
    return cycle;
}

// Maximum matching using Hopcroft-Karp algorithm
pair<int, vector<pair<int, int>>> Graph::maximumMatching() {
    auto bipartiteResult = isBipartite();
    if (!bipartiteResult.first) {
        cout << "Graph is not bipartite. Maximum matching algorithm requires bipartite graph.\n";
        return {0, {}};
    }
    
    vector<int> color = bipartiteResult.second;
    vector<int> left, right;
    
    for (int i = 0; i < V; i++) {
        if (color[i] == 0) left.push_back(i);
        else right.push_back(i);
    }
    
    vector<vector<int>> bipartiteAdj(left.size());
    for (size_t i = 0; i < left.size(); i++) {
        for (int v : adj[left[i]]) {
            auto it = find(right.begin(), right.end(), v);
            if (it != right.end()) {
                int j = it - right.begin();
                bipartiteAdj[i].push_back(j);
            }
        }
    }
    
    vector<int> matchLeft(left.size(), -1);
    vector<int> matchRight(right.size(), -1);
    int matchingSize = 0;
    
    while (true) {
        vector<int> dist(left.size(), -1);
        queue<int> q;
        
        for (size_t i = 0; i < left.size(); i++) {
            if (matchLeft[i] == -1) {
                dist[i] = 0;
                q.push(i);
            }
        }
        
        bool found = false;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            
            for (int v : bipartiteAdj[u]) {
                if (matchRight[v] == -1) {
                    found = true;
                    break;
                } else if (dist[matchRight[v]] == -1) {
                    dist[matchRight[v]] = dist[u] + 1;
                    q.push(matchRight[v]);
                }
            }
            if (found) break;
        }
        
        if (!found) break;
        
        vector<bool> visited(left.size(), false);
        for (size_t i = 0; i < left.size(); i++) {
            if (matchLeft[i] == -1 && dfs(i, bipartiteAdj, matchLeft, matchRight, visited, dist)) {
                matchingSize++;
            }
        }
    }
    
    vector<pair<int, int>> matches;
    for (size_t i = 0; i < left.size(); i++) {
        if (matchLeft[i] != -1) {
            matches.push_back({left[i], right[matchLeft[i]]});
        }
    }
    
    return {matchingSize, matches};
}

bool Graph::dfs(int u, const vector<vector<int>>& adj, 
                vector<int>& matchLeft, vector<int>& matchRight, 
                vector<bool>& visited, const vector<int>& dist) {
    visited[u] = true;
    
    for (int v : adj[u]) {
        if (matchRight[v] == -1 || 
            (!visited[matchRight[v]] && dist[matchRight[v]] == dist[u] + 1 && 
             dfs(matchRight[v], adj, matchLeft, matchRight, visited, dist))) {
            matchLeft[u] = v;
            matchRight[v] = u;
            return true;
        }
    }
    return false;
}

// Count connected components and list them
pair<int, vector<vector<int>>> Graph::getConnectedComponents() {
    vector<bool> visited(V, false);
    vector<vector<int>> components;
    
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            vector<int> component;
            dfsComponent(i, visited, component);
            components.push_back(component);
        }
    }
    
    return {components.size(), components};
}

void Graph::dfsComponent(int u, vector<bool>& visited, vector<int>& component) {
    visited[u] = true;
    component.push_back(u);
    
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfsComponent(v, visited, component);
        }
    }
}

// Check if graph has a cycle (undirected)
pair<bool, vector<int>> Graph::hasCycle() {
    vector<bool> visited(V, false);
    vector<int> parentVec(V, -1);
    int foundU = -1, foundV = -1;
    
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            if (dfsCycleUndirected(i, -1, parentVec, visited, foundU, foundV)) {
                // Reconstruct cycle path between foundU and foundV via parents
                vector<int> pathU, pathV;
                int a = foundU, b = foundV;
                vector<bool> seen(V, false);
                while (a != -1) { pathU.push_back(a); seen[a] = true; a = parentVec[a]; }
                while (b != -1 && !seen[b]) { pathV.push_back(b); b = parentVec[b]; }
                if (b != -1) pathV.push_back(b);
                // build cycle: pathU from start to LCA + reversed pathV to LCA
                vector<int> cycle;
                int lca = pathV.empty() ? -1 : pathV.back();
                // add from pathU up to LCA
                for (int x : pathU) { cycle.push_back(x); if (x == lca) break; }
                // add pathV except LCA in reverse
                for (int i2 = (int)pathV.size() - 2; i2 >= 0; --i2) cycle.push_back(pathV[i2]);
                return {true, cycle};
            }
        }
    }
    return {false, {}};
}

bool Graph::dfsCycleUndirected(int u, int parent, vector<int>& parentVec, vector<bool>& visited, int& foundU, int& foundV) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (v == parent) continue;
        if (!visited[v]) {
            parentVec[v] = u;
            if (dfsCycleUndirected(v, u, parentVec, visited, foundU, foundV)) return true;
        } else {
            // back edge in undirected graph => cycle
            foundU = u; foundV = v;
            return true;
        }
    }
    return false;
}

// Check if graph is a tree
bool Graph::isTree() {
    int edges = 0;
    for (const auto& neighbors : adj) {
        edges += neighbors.size();
    }
    if (edges != 2 * (V - 1)) return false;
    auto components = getConnectedComponents();
    return components.first == 1;
}

// Shortest path using BFS
vector<int> Graph::shortestPath(int start, int end) {
    vector<bool> visited(V, false);
    vector<int> parent(V, -1);
    queue<int> q;
    
    q.push(start);
    visited[start] = true;
    parent[start] = start;
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        if (u == end) {
            vector<int> path;
            int curr = end;
            while (curr != start) {
                path.push_back(curr);
                curr = parent[curr];
            }
            path.push_back(start);
            reverse(path.begin(), path.end());
            return path;
        }
        
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }
    
    return {};
}

// Print graph
void Graph::printGraph() const {
    cout << "Graph (V=" << V << "):\n";
    for (int i = 0; i < V; i++) {
        cout << i << ": ";
        for (int v : adj[i]) {
            cout << v << " ";
        }
        cout << "\n";
    }
}
