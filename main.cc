#include "analyzer.h"
#include <iostream>

using namespace std;

int main() {
    cout << "=== GRAPH ANALYZER ===\n";
    cout << "Enter number of vertices: ";
    int V;
    cin >> V;
    
    if (V <= 0) {
        cout << "Invalid number of vertices\n";
        return 1;
    }
    
    Graph graph(V);
    
    cout << "Enter edges (u v), one per line. Enter -1 -1 to finish:\n";
    int u, v;
    while (true) {
        cin >> u >> v;
        if (u == -1 && v == -1) break;
        
        if (u >= 0 && u < V && v >= 0 && v < V) {
            graph.addEdge(u, v);
        } else {
            cout << "Invalid edge, vertices must be 0-" << V-1 << "\n";
        }
    }
    
    GraphAnalyzer analyzer(graph);
    analyzer.analyze();
    
    return 0;
}
