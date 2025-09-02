#include "analyzer.h"
#include <iostream>

using namespace std;

GraphAnalyzer::GraphAnalyzer(const Graph& g) : graph(g) {}

void GraphAnalyzer::analyze() {
    cout << "\n=== GRAPH ANALYSIS ===\n";
    graph.printGraph();
    
    // 1. Bipartite check
    cout << "\n1. BIPARTITE CHECK:\n";
    auto bipartiteResult = graph.isBipartite();
    if (bipartiteResult.first) {
        cout << "✓ Graph is BIPARTITE\n";
        cout << "2-coloring: ";
        for (int i = 0; i < graph.getVertices(); i++) {
            cout << "(" << i << ":" << bipartiteResult.second[i] << ") ";
        }
        cout << "\n";
    } else {
        cout << "✗ Graph is NOT BIPARTITE\n";
        cout << "Odd cycle found: ";
        for (int v : bipartiteResult.second) {
            cout << v << " ";
        }
        cout << "\n";
    }
    
    // 2. Maximum matching (only for bipartite graphs)
    cout << "\n2. MAXIMUM MATCHING:\n";
    auto matchingResult = graph.maximumMatching();
    if (matchingResult.first > 0) {
        cout << "Maximum matching size: " << matchingResult.first << "\n";
        cout << "Matched pairs: ";
        for (const auto& pair : matchingResult.second) {
            cout << "(" << pair.first << "," << pair.second << ") ";
        }
        cout << "\n";
    }
    
    // 3. Connectivity analysis
    cout << "\n3. CONNECTIVITY ANALYSIS:\n";
    auto components = graph.getConnectedComponents();
    cout << "Number of connected components: " << components.first << "\n";
    for (int i = 0; i < components.first; i++) {
        cout << "Component " << i << ": ";
        for (int v : components.second[i]) {
            cout << v << " ";
        }
        cout << "\n";
    }
    
    // 4. Cycle detection
    cout << "\n4. CYCLE DETECTION:\n";
    auto cycleResult = graph.hasCycle();
    if (cycleResult.first) {
        cout << "✓ Graph HAS CYCLE\n";
        cout << "Simple cycle: ";
        for (int v : cycleResult.second) {
            cout << v << " ";
        }
        cout << "\n";
    } else {
        cout << "✗ Graph has NO CYCLE\n";
    }
    
    // 5. Tree check
    cout << "\n5. TREE CHECK:\n";
    if (graph.isTree()) {
        cout << "✓ Graph IS A TREE\n";
    } else {
        cout << "✗ Graph is NOT A TREE\n";
    }
    
    // 6. Shortest path
    cout << "\n6. SHORTEST PATH:\n";
    cout << "Enter start and end vertices for shortest path (0-" << graph.getVertices()-1 << "): ";
    int start, end;
    cin >> start >> end;
    
    if (start >= 0 && start < graph.getVertices() && end >= 0 && end < graph.getVertices()) {
        vector<int> path = graph.shortestPath(start, end);
        if (!path.empty()) {
            cout << "Shortest path from " << start << " to " << end << ": ";
            for (size_t i = 0; i < path.size(); i++) {
                cout << path[i];
                if (i < path.size() - 1) cout << " -> ";
            }
            cout << " (length: " << path.size() - 1 << ")\n";
        } else {
            cout << "No path exists from " << start << " to " << end << "\n";
        }
    } else {
        cout << "Invalid vertices\n";
    }
}
