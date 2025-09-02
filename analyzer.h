#ifndef GRAPH_ANALYZER_H
#define GRAPH_ANALYZER_H

#include "graph.h"

class GraphAnalyzer {
private:
    Graph graph;
    
public:
    GraphAnalyzer(const Graph& g);
    void analyze();
};

#endif // GRAPH_ANALYZER_H
