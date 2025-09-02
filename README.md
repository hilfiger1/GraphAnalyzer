# Graph Analyzer

A comprehensive C++ program for analyzing undirected graphs with various algorithms and properties. All graphs are treated as undirected - edge (u,v) creates a bidirectional connection between vertices u and v.

## Features

1. **Bipartite Check (BFS 2-coloring)**
   - Determines if a graph is bipartite using BFS with 2-coloring
   - Reports odd cycles when the graph is not bipartite
   - Demonstrates the theorem: "no odd cycle ⇔ bipartite"

2. **Maximum Matching (Hopcroft-Karp)**
   - Finds maximum matching in bipartite graphs
   - Prints matching size and matched pairs
   - Only works on bipartite graphs

3. **Connectivity Analysis**
   - Counts connected components
   - Lists vertices in each component
   - Useful for "HAS SPANNING TREE" reasoning

4. **Cycle Detection**
   - Detects if graph has cycles
   - Returns a simple cycle when cycles exist
   - Uses DFS with parent pointers

5. **Tree Check**
   - Determines if graph is a tree
   - Checks |E| = |V| - 1 and connectivity

6. **Shortest Path (BFS)**
   - Finds shortest path between two vertices
   - Outputs actual vertex sequence
   - Works for unweighted graphs

## Compilation

```bash
make
```

Or manually:
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o graph_analyzer graph_analyzer.cpp
```

## Usage

```bash
./graph_analyzer
```

The program will prompt you for:
1. Number of vertices
2. Edges (u v) one per line, enter -1 -1 to finish

## Example Input/Output

### Example 1: Bipartite Graph (Cycle of length 4)

```
Enter number of vertices: 4
Enter edges (u v), one per line. Enter -1 -1 to finish:
0 1
1 2
2 3
3 0
-1 -1
```

**Expected Output:**
- ✓ Graph is BIPARTITE
- 2-coloring: (0:0) (1:1) (2:0) (3:1)
- Maximum matching size: 2
- Connected components: 1
- ✗ Graph has NO CYCLE (even cycle)
- ✗ Graph is NOT A TREE

### Example 2: Non-Bipartite Graph (Triangle)

```
Enter number of vertices: 3
Enter edges (u v), one per line. Enter -1 -1 to finish:
0 1
1 2
2 0
-1 -1
```

**Expected Output:**
- ✗ Graph is NOT BIPARTITE
- Odd cycle found: 0 1 2
- Maximum matching: Not applicable (not bipartite)
- Connected components: 1
- ✓ Graph HAS CYCLE
- ✗ Graph is NOT A TREE

### Example 3: Tree

```
Enter number of vertices: 4
Enter edges (u v), one per line. Enter -1 -1 to finish:
0 1
1 2
2 3
-1 -1
```

**Expected Output:**
- ✓ Graph is BIPARTITE
- Maximum matching size: 2
- Connected components: 1
- ✗ Graph has NO CYCLE
- ✓ Graph IS A TREE

## Algorithm Details

### Bipartite Check
- Uses BFS with 2-coloring (colors 0 and 1)
- If adjacent vertices have same color, graph is not bipartite
- When not bipartite, finds and reports an odd cycle

### Hopcroft-Karp Algorithm
- Finds maximum matching in bipartite graphs
- Extension from XY-Construction method in MATH 239
- Time complexity: O(E√V)
- Uses BFS to find augmenting paths, then DFS to find matches

### Connected Components
- Uses DFS to explore each component
- Counts and lists all connected components
- Useful for understanding graph structure

### Cycle Detection
- Uses DFS with recursion stack
- Detects back edges to find cycles
- Extracts simple cycle using parent pointers

### Tree Check
- Verifies |E| = |V| - 1 (for undirected graphs)
- Checks connectivity (single component)
- Both conditions must be true for a tree

### Shortest Path
- Uses BFS for unweighted graphs
- Guarantees shortest path (minimum number of edges)
- Reconstructs path using parent pointers

## MATH 239 Connections

- **Bipartite ↔ No Odd Cycles**: The program demonstrates this fundamental theorem
- **Tree Properties**: Shows that trees are connected acyclic graphs with |E| = |V| - 1
- **Matching in Bipartite Graphs**: Illustrates König's theorem and matching algorithms
- **Connectivity and Spanning Trees**: Connected components analysis helps understand spanning tree existence

