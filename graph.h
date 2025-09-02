#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <iostream>
#include <algorithm>

using namespace std;

class Graph {
private:
    int V; // number of vertices
    vector<vector<int>> adj; // adjacency list
    
public:
    Graph(int vertices);
    void addEdge(int u, int v);
    int getVertices() const;
    const vector<vector<int>>& getAdjacencyList() const;
    
    // Bipartite check using BFS 2-coloring
    pair<bool, vector<int>> isBipartite();
    
    // Find odd cycle when bipartite check fails
    vector<int> findOddCycle(int u, int v, const vector<int>& color);
    
    // Maximum matching using Hopcroft-Karp algorithm
    pair<int, vector<pair<int, int>>> maximumMatching();
    
    // Helper function for Hopcroft-Karp
    bool dfs(int u, const vector<vector<int>>& adj, 
             vector<int>& matchLeft, vector<int>& matchRight, 
             vector<bool>& visited, const vector<int>& dist);
    
    // Count connected components and list them
    pair<int, vector<vector<int>>> getConnectedComponents();
    
    // Helper function for connected components
    void dfsComponent(int u, vector<bool>& visited, vector<int>& component);
    
    // Check if graph has a cycle (undirected)
    pair<bool, vector<int>> hasCycle();
    
    // Helper for undirected cycle detection
    bool dfsCycleUndirected(int u, int parent, vector<int>& parentVec, vector<bool>& visited, int& foundU, int& foundV);
    
    // Check if graph is a tree
    bool isTree();
    
    // Shortest path using BFS
    vector<int> shortestPath(int start, int end);
    
    // Print graph
    void printGraph() const;
};

#endif // GRAPH_H
