# COSC-2436 Final Project: Graphs

## Project Overview

This project implements an undirected, unweighted Graph Abstract Data Type (ADT) for the COSC-2436 Final Project. The graph is designed to demonstrate core data-structure concepts from the semester, including loose coupling, separation of interface from implementation, defensive programming, developer testing, commenting, and algorithmic understanding.

The graph can grow dynamically and supports vertices with both an integer ID and string data. Edges are undirected and unweighted, so an edge between two vertices represents a mutual connection with no associated cost or weight.

## Author

**Name:** Rayla Dwight
**Course:** COSC-2436
**Assignment:** Final Project - Graphs

## Project Files

The project is organized into the following major files:

```text
main.cpp        - Main driver that runs the full test suite
vertex.h        - Vertex and VertexNode struct definitions
graph.h         - Graph ADT class interface
graph.cpp       - Graph ADT class implementation
functions.h     - Testing function declarations
functions.cpp   - Full deterministic and randomized test suite
README.md       - Project documentation
report.pdf      - AI process report submitted with the project
```

## Graph Representation

The graph uses a vector-based adjacency-list design.

Each vertex is represented by a `Vertex` struct:

```cpp
struct Vertex {
    int id;
    string data;
};
```

Each graph node is represented by a `VertexNode` struct:

```cpp
struct VertexNode {
    Vertex vertex;
    vector<int> neighbors;
};
```

The `Graph` class stores a vector of `VertexNode` objects:

```cpp
vector<VertexNode> vertices;
```

Each `VertexNode` contains the vertex's ID and data, along with a vector of neighboring vertex IDs.

## Design Rules

This graph follows several intentional design rules:

1. Each vertex must have a unique integer ID.
2. Each vertex must have a non-empty string data value.
3. Duplicate vertices are rejected.
4. Empty vertex data is rejected.
5. Edges are undirected.
6. Edges are unweighted.
7. Duplicate edges are rejected.
8. Self-edges are rejected.
9. Edges can only be added between vertices that already exist.
10. Removing a vertex removes all incident edges.
11. The graph maintains an `edgeCount` attribute for efficient edge counting.
12. Invalid operations fail safely and do not corrupt graph state.

## Public Graph Methods

The `Graph` class provides the following public methods.

### Constructor and Destructor

```cpp
Graph();
~Graph();
```

### Getters and Accessors

```cpp
bool containsVertex(int) const;
bool hasEdge(int, int) const;
bool getVertexData(int, string&) const;
bool isEmpty() const;
int getVertexCount() const;
int getEdgeCount() const;
bool isConnected() const;
vector<int> breadthFirstTraversal(int) const;
vector<int> depthFirstTraversal(int) const;
```

### Setters and Mutators

```cpp
bool addVertex(int, const string&);
bool addEdge(int, int);
bool removeVertex(int);
bool removeEdge(int, int);
bool setVertexData(int, const string&);
void clear();
```

### Print Method

```cpp
void printGraph() const;
```

## Private Helper Methods

The `Graph` class also uses private helper methods to keep the implementation clean and avoid duplicated logic.

```cpp
int findVertex(int) const;
bool isNeighbor(int, int) const;
void depthFirstTraversalHelper(int, vector<int>&) const;
void removeNeighbor(int, int);
```

### Helper Method Purpose

- `findVertex()` locates the internal vector index for a vertex ID.
- `isNeighbor()` checks whether one vertex ID appears in another vertex's neighbor list.
- `depthFirstTraversalHelper()` supports recursive DFS traversal.
- `removeNeighbor()` removes one neighbor entry from one adjacency list.

These helpers are private because they expose implementation details that should not be part of the public ADT interface.

## Vertex IDs vs. Vector Indexes

A major design distinction in this project is that vertex IDs are not the same as vector indexes.

For example, vertex ID `42` may be stored at `vertices[0]`. Because of this, the graph uses `findVertex()` to convert a vertex ID into the corresponding internal vector index.

This prevents the code from incorrectly treating external IDs as storage positions.

## Edge Count Design

The graph maintains an `edgeCount` attribute instead of recalculating the number of edges each time `getEdgeCount()` is called.

This makes `getEdgeCount()` efficient because it can simply return the stored count.

The following methods are responsible for keeping `edgeCount` accurate:

```cpp
addEdge()
removeEdge()
removeVertex()
clear()
```

The private `removeNeighbor()` helper does not change `edgeCount` because it removes only one adjacency-list entry, not a full undirected edge.

## Traversal Algorithms

The graph implements both breadth-first traversal and depth-first traversal.

### Breadth-First Traversal

Breadth-first traversal uses a queue to visit vertices level by level.

```cpp
vector<int> breadthFirstTraversal(int startId) const;
```

If the starting vertex does not exist, the method returns an empty vector.

### Depth-First Traversal

Depth-first traversal uses recursion and a private helper method.

```cpp
vector<int> depthFirstTraversal(int startId) const;
```

The helper method shares the visited vector by reference across recursive calls.

```cpp
void depthFirstTraversalHelper(int startId, vector<int>& verticesVisited) const;
```

If the starting vertex does not exist, the method returns an empty vector.

## Connectedness

The `isConnected()` method determines whether every vertex in the graph can be reached from the starting vertex.

An empty graph is considered connected by project convention.

A graph with one vertex is connected.

A graph with multiple disconnected components or isolated vertices is not connected.

## Defensive Programming

The graph is designed to fail safely when invalid operations are attempted.

Examples of rejected operations include:

```cpp
addVertex(1, "");
addVertex(1, "duplicate");
addEdge(1, 1);
addEdge(1, 999);
removeVertex(999);
removeEdge(1, 999);
setVertexData(1, "");
setVertexData(999, "missing");
```

These operations return `false` where appropriate and leave the graph in a valid state.

## Testing Overview

The project includes a full developer test suite in `functions.cpp`.

The test suite is designed to verify every public Graph method using both deterministic tests and randomized stress tests.

The test output is formatted with section headers, individual test headers, pass/fail reporting, and detailed failure messages.

## Deterministic Test Categories

The deterministic test suite is grouped by behavior.

### Constructor and Empty Graph Tests

These tests verify that a new graph starts empty and that clearing an empty graph is safe.

Examples:

```text
testGraphStartsEmpty
testGraphClearOnEmptyGraph
```

### Vertex Operation Tests

These tests verify vertex insertion, removal, data retrieval, data modification, duplicate rejection, empty-data rejection, and vertex-count accuracy.

Examples:

```text
testGraphAddSingleVertex
testGraphAddMultipleVertices
testGraphRejectDuplicateVertex
testGraphRejectEmptyVertexData
testGraphGetExistingVertexData
testGraphGetMissingVertexData
testGraphSetExistingVertexData
testGraphSetMissingVertexData
testGraphRejectSetEmptyVertexData
testGraphRemoveExistingVertex
testGraphRemoveMissingVertex
testGraphRemoveIsolatedVertex
testGraphVertexCountAccuracy
```

### Edge Operation Tests

These tests verify edge insertion, edge removal, duplicate-edge rejection, self-edge rejection, missing-vertex edge rejection, edge symmetry, and edge-count accuracy.

Examples:

```text
testGraphAddSingleEdge
testGraphAddMultipleEdges
testGraphRejectDuplicateEdge
testGraphRejectSelfEdge
testGraphRejectEdgeWithMissingFirstVertex
testGraphRejectEdgeWithMissingSecondVertex
testGraphRejectEdgeWithBothVerticesMissing
testGraphRemoveExistingEdge
testGraphRemoveMissingEdge
testGraphRemoveSelfEdge
testGraphEdgeCountAccuracy
```

### Vertex Removal Integrity Tests

These tests specifically verify that removing a vertex removes all incident edges without damaging unrelated vertices or unrelated edges.

Examples:

```text
testGraphRemoveVertexRemovesIncidentEdges
testGraphRemoveCenterVertexFromStar
testGraphRemoveVertexFromChain
testGraphRemoveVertexFromCycle
testGraphRemoveVertexMaintainsOtherEdges
```

### Traversal Tests

These tests verify breadth-first traversal and depth-first traversal on empty graphs, missing start vertices, single-vertex graphs, connected graphs, and disconnected graphs.

Examples:

```text
testGraphBreadthFirstTraversalOnEmptyGraph
testGraphBreadthFirstTraversalMissingStart
testGraphBreadthFirstTraversalSingleVertex
testGraphBreadthFirstTraversalConnectedGraph
testGraphBreadthFirstTraversalDisconnectedGraph

testGraphDepthFirstTraversalOnEmptyGraph
testGraphDepthFirstTraversalMissingStart
testGraphDepthFirstTraversalSingleVertex
testGraphDepthFirstTraversalConnectedGraph
testGraphDepthFirstTraversalDisconnectedGraph
```

### Connectedness Tests

These tests verify that `isConnected()` works across empty graphs, single-vertex graphs, connected graphs, disconnected graphs, isolated vertices, and graphs that change connectedness after bridge edges are added or removed.

Examples:

```text
testGraphIsConnectedEmptyGraph
testGraphIsConnectedSingleVertex
testGraphIsConnectedSimpleConnectedGraph
testGraphIsConnectedDisconnectedGraph
testGraphIsConnectedWithIsolatedVertex
testGraphIsConnectedAfterAddingBridge
testGraphIsConnectedAfterRemovingBridge
```

### Print Method Tests

These tests visually verify that `printGraph()` runs on empty and populated graphs without modifying graph state.

Examples:

```text
testGraphPrintEmpty
testGraphPrintPopulated
```

## Randomized Stress Testing

The randomized tests use an independent oracle representation to validate the graph after many randomized operations.

The oracle tracks:

```cpp
vector<int> oracleIds;
vector<string> oracleData;
vector<vector<int>> oracleNeighbors;
int oracleEdgeCount;
```

After each randomized operation, the graph is checked against the oracle to verify:

1. Vertex count matches.
2. Edge count matches.
3. Empty state matches.
4. All expected vertices exist.
5. All expected vertex data matches.
6. All expected edges exist.
7. Undirected edge symmetry is preserved.
8. No stale neighbor references remain after removals.
9. Clear resets the full graph state.

Randomized tests include:

```text
testGraphRandomizedSmallStress
testGraphRandomizedMediumStress
testGraphRandomizedLargeStress
testGraphRandomizedClearAndRebuildStress
```

These tests intentionally attempt invalid operations such as duplicates, missing vertices, missing edges, and repeated removals.

## Running the Program

The `main.cpp` file runs the full test suite:

```cpp
#include "functions.h"

int main() {
    runAllTests();

    return 0;
}
```

When the program runs, it executes:

```cpp
runGraphDeterministicTests();
runGraphRandomizedTests();
```

The console output shows each test section, each individual test, and whether it passed or failed.

## Expected Output Style

The output uses formatted section headers and test results.

Example:

```text
==================================================
GRAPH DETERMINISTIC TESTS
==================================================

--------------------------------------------------
testGraphAddSingleVertex
--------------------------------------------------
[PASS] testGraphAddSingleVertex
```

If a test fails, the output includes a detailed failure message.

Example:

```text
[FAIL] testGraphEdgeCountAccuracy
       Expected edge count to remain 3 after invalid edge attempts.
```

## Build Notes

This project was developed in CLion using CMake.

A typical build includes the following source files:

```text
main.cpp
graph.cpp
functions.cpp
```

The project headers include:

```text
vertex.h
graph.h
functions.h
```

## CMake Notes

If using CMake, make sure the executable target includes all required `.cpp` files.

Example:

```cmake
add_executable(COSC2436_FinalProject
    main.cpp
    graph.cpp
    functions.cpp
)
```

## Development Notes

Several implementation choices were made intentionally:

- A vector-based adjacency-list design was chosen to keep the graph inspectable and aligned with course data-structure expectations.
- `findVertex()` was kept private because it exposes internal vector indexes.
- `containsVertex()` was kept public because it provides a clean ADT-style yes/no existence check.
- `isNeighbor()` was kept private because it checks one adjacency-list direction.
- `hasEdge()` was kept public because it checks the full undirected edge relationship.
- `edgeCount` was maintained as an attribute so `getEdgeCount()` can be constant-time.
- `addVertex()` and `setVertexData()` use `const string&` parameters to avoid unnecessary string copies.
- DFS uses a recursive helper because recursion needs shared traversal state.
- BFS stays in one method because the queue manages traversal state directly.

## AI Usage

Generative AI was used throughout the coding and testing process as a planning, explanation, review, debugging, and iteration tool.

AI was used to help:

1. Discuss graph ADT design.
2. Compare possible internal representations.
3. Review method signatures.
4. Explain traversal logic.
5. Identify bugs such as confusing vertex IDs with vector indexes.
6. Plan deterministic test categories.
7. Plan randomized oracle-based stress testing.
8. Improve documentation and report notes.

The final design choices, corrections, and implementation decisions were reviewed and guided by the author throughout the process.

A separate `report.pdf` is included in the repository with a detailed explanation of the AI-assisted development process.

## Final Notes

This project is intended to demonstrate not only that the graph works, but also that the implementation was designed carefully and tested aggressively.

The test suite purposefully attempts to break the graph through invalid inputs, duplicate operations, missing vertices, missing edges, destructive removals, disconnected graphs, traversal edge cases, and randomized stress testing.

The result is a defensive Graph ADT implementation with a comprehensive developer test suite.
