/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Final Project - Graphs
* Purpose: Source file for the functions module which hosts the
* functions used to test the Graph. All the testing functions
* are located here.
***********************************************************/

#include "functions.h"

/************************
Printing helper functions
************************/
void printTestHeader(const std::string& testName) {
    /*************************************************
    * Prints a formatted header for an individual test.
    *
    * @param testName : the name of the test being executed
    * @return na : na
    * @exception na : na
    * @note Provides clear visual separation between tests.
    *************************************************/
    std::cout << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << testName << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
}

void printSectionHeader(const std::string& sectionName) {
    /*************************************************
    * Prints a formatted header for a section of tests.
    *
    * @param sectionName : the name of the test section
    * @return na : na
    * @exception na : na
    * @note Used to group related tests together (e.g., LinkedList, HashTable).
    *************************************************/
    std::cout << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << sectionName << std::endl;
    std::cout << "==================================================" << std::endl;
}

void printTestResult(const std::string& testName, bool passed) {
    /*************************************************
    * Prints the result of a test as PASS or FAIL.
    *
    * @param testName : the name of the test being reported
    * @param passed : boolean indicating whether the test passed
    * @return na : na
    * @exception na : na
    * @note Keeps output concise and standardized for all tests.
    *************************************************/
    if (passed) {
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
    }
}

void printFailureDetail(const std::string& detail) {
    /*************************************************
    * Prints detailed information about a test failure.
    *
    * @param detail : a descriptive message explaining the failure
    * @return na : na
    * @exception na : na
    * @note Intended to be used immediately after a failed condition for clarity.
    *************************************************/
    std::cout << "       " << detail << std::endl;
}

void printVector(const std::vector<int>& values) {
    /*************************************************
    * Prints the contents of an integer vector.
    *
    * @param values : vector of integers to print
    * @return na : na
    * @exception na : na
    * @note Used for reporting traversal order during tests.
    *************************************************/
    std::cout << "{ ";

    for (int i = 0; i < static_cast<int>(values.size()); i++) {
        std::cout << values[i];

        if (i < static_cast<int>(values.size()) - 1) {
            std::cout << ", ";
        }
    }

    std::cout << " }";
}

/***********************
General helper functions
***********************/
bool vectorsMatch(const std::vector<int>& actual, const std::vector<int>& expected) {
    /*************************************************
    * Compares two integer vectors for exact equality.
    *
    * @param (vector<int> actual : vector produced by the Graph method
    * @param (vector<int>) expected : vector expected by the test
    * @return (bool) match : true if both vectors contain the same values in the same order
    * @exception na : na
    * @note Used primarily for BFS and DFS traversal validation.
    *************************************************/
    bool match = true;

    if (actual.size() != expected.size()) {
        match = false;
    } else {
        for (int i = 0; i < static_cast<int>(actual.size()) && match; i++) {
            if (actual[i] != expected[i]) {
                match = false;
            }
        }
    }

    return match;
}

bool vectorContains(const std::vector<int>& values, int target) {
    /*************************************************
    * Determines whether a vector contains a target integer.
    *
    * @param (vector<int> values : vector to search
    * @param (int) target : integer value to find
    * @return (bool) found : true if target exists in the vector
    * @exception na : na
    * @note Used by oracle helpers and randomized tests.
    *************************************************/
    bool found = false;

    for (int i = 0; i < static_cast<int>(values.size()) && !found; i++) {
        if (values[i] == target) {
            found = true;
        }
    }

    return found;
}

/**********************
Oracle helper functions
**********************/
int findOracleVertex(const std::vector<int>& oracleIds, int id) {
    /*************************************************
    * Finds the index of an id in the oracle id vector.
    *
    * @param (vector<int> oracleIds : vector of expected vertex ids
    * @param (int) id : id to locate
    * @return (int) index : index of id if found, -1 otherwise
    * @exception na : na
    * @note Mirrors Graph::findVertex for the independent oracle.
    *************************************************/
    int index = -1;

    for (int i = 0; i < static_cast<int>(oracleIds.size()) && index == -1; i++) {
        if (oracleIds[i] == id) {
            index = i;
        }
    }

    return index;
}

bool oracleHasEdge(const std::vector<int>& oracleIds,
                   const std::vector<std::vector<int>>& oracleNeighbors,
                   int id1,
                   int id2) {
    /*************************************************
    * Determines whether the oracle graph contains an edge.
    *
    * @param (vector<int>) oracleIds : vector of expected vertex ids
    * @param (vector<vector<int>>) oracleNeighbors : vector of expected neighbor lists
    * @param (int) id1 : id of the first vertex
    * @param (int) id2 : id of the second vertex
    * @return (bool) edgeExists : true if the oracle contains the edge
    * @exception na : na
    * @note Checks both directions because the graph is undirected.
    *************************************************/
    bool edgeExists = false;
    int index1 = findOracleVertex(oracleIds, id1);
    int index2 = findOracleVertex(oracleIds, id2);

    if (index1 >= 0 && index2 >= 0) {
        if (vectorContains(oracleNeighbors[index1], id2) &&
            vectorContains(oracleNeighbors[index2], id1)) {
            edgeExists = true;
            }
    }

    return edgeExists;
}

void oracleAddNeighbor(std::vector<int>& neighbors, int id) {
    /*************************************************
    * Adds an id to an oracle neighbor list if not already present.
    *
    * @param (vector<int>) neighbors : neighbor vector to modify
    * @param (int) id : id to add
    * @return na : na
    * @exception na : na
    * @note Prevents duplicate neighbor entries in the oracle.
    *************************************************/
    if (!vectorContains(neighbors, id)) {
        neighbors.push_back(id);
    }
}

void oracleRemoveNeighbor(std::vector<int>& neighbors, int id) {
    /*************************************************
    * Removes an id from an oracle neighbor list.
    *
    * @param (vector<int>) neighbors : neighbor vector to modify
    * @param (int) id : id to remove
    * @return na : na
    * @exception na : na
    * @note Stops after removing the first matching value.
    *************************************************/
    bool removed = false;

    for (int i = 0; i < static_cast<int>(neighbors.size()) && !removed; i++) {
        if (neighbors[i] == id) {
            neighbors.erase(neighbors.begin() + i);
            removed = true;
        }
    }
}

bool validateGraphAgainstOracle(const Graph& graph,
                                const std::vector<int>& oracleIds,
                                const std::vector<std::string>& oracleData,
                                const std::vector<std::vector<int>>& oracleNeighbors,
                                int oracleEdgeCount) {
    /*************************************************
    * Validates the Graph against an independent oracle representation.
    *
    * @param (Graph) graph : Graph object being tested
    * @param (vector<int>) oracleIds : vector of expected vertex ids
    * @param (vector<string>) oracleData : vector of expected vertex data
    * @param (vector<vector<int>>) oracleNeighbors : vector of expected neighbor lists
    * @param (int) oracleEdgeCount : expected number of undirected edges
    * @return (bool) valid : true if graph matches the oracle
    * @exception na : na
    * @note Used heavily by randomized stress tests.
    *************************************************/
    bool valid = true;
    std::string actualData;

    if (graph.getVertexCount() != static_cast<int>(oracleIds.size())) {
        valid = false;
        printFailureDetail("Graph vertex count does not match oracle vertex count.");
    }

    if (graph.getEdgeCount() != oracleEdgeCount) {
        valid = false;
        printFailureDetail("Graph edge count does not match oracle edge count.");
    }

    if (graph.isEmpty() != oracleIds.empty()) {
        valid = false;
        printFailureDetail("Graph empty state does not match oracle empty state.");
    }

    for (int i = 0; i < static_cast<int>(oracleIds.size()) && valid; i++) {
        if (!graph.containsVertex(oracleIds[i])) {
            valid = false;
            printFailureDetail("Graph is missing an oracle vertex.");
        }

        actualData = "";

        if (valid && !graph.getVertexData(oracleIds[i], actualData)) {
            valid = false;
            printFailureDetail("Graph failed to retrieve data for an oracle vertex.");
        }

        if (valid && actualData != oracleData[i]) {
            valid = false;
            printFailureDetail("Graph vertex data does not match oracle data.");
        }

        for (int j = 0; j < static_cast<int>(oracleNeighbors[i].size()) && valid; j++) {
            if (!graph.hasEdge(oracleIds[i], oracleNeighbors[i][j])) {
                valid = false;
                printFailureDetail("Graph is missing an oracle edge.");
            }

            if (valid && !graph.hasEdge(oracleNeighbors[i][j], oracleIds[i])) {
                valid = false;
                printFailureDetail("Graph edge is not symmetric.");
            }
        }
    }

    return valid;
}

/*********************************
Graph deterministic test functions
*********************************/
// Constructor and empty graph tests
void testGraphStartsEmpty() {
    /*************************************************
    * Tests that a newly constructed Graph is empty.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies empty state, vertex count, edge count,
    *       missing vertex handling, missing edge handling,
    *       traversal behavior, and connectedness convention.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data = "not cleared";
    std::vector<int> breadthOrder;
    std::vector<int> depthOrder;

    if (!graph.isEmpty()) {
        passed = false;
        printFailureDetail("Expected new graph to be empty.");
    }

    if (graph.getVertexCount() != 0) {
        passed = false;
        printFailureDetail("Expected new graph vertex count to be 0.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected new graph edge count to be 0.");
    }

    if (graph.containsVertex(1)) {
        passed = false;
        printFailureDetail("Expected containsVertex to fail on empty graph.");
    }

    if (graph.hasEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected hasEdge to fail on empty graph.");
    }

    if (graph.getVertexData(1, data)) {
        passed = false;
        printFailureDetail("Expected getVertexData to fail on empty graph.");
    }

    breadthOrder = graph.breadthFirstTraversal(1);

    if (!breadthOrder.empty()) {
        passed = false;
        printFailureDetail("Expected BFS from missing vertex to return empty vector.");
    }

    depthOrder = graph.depthFirstTraversal(1);

    if (!depthOrder.empty()) {
        passed = false;
        printFailureDetail("Expected DFS from missing vertex to return empty vector.");
    }

    if (!graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected empty graph to be considered connected by project convention.");
    }

    printTestResult("testGraphStartsEmpty", passed);
}

void testGraphClearOnEmptyGraph() {
    /*************************************************
    * Tests that clearing an already empty Graph is safe.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures clear does not damage the graph or create invalid state.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.clear();

    if (!graph.isEmpty()) {
        passed = false;
        printFailureDetail("Expected graph to remain empty after clear.");
    }

    if (graph.getVertexCount() != 0) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 0 after clear.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after clear.");
    }

    if (!graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected empty graph to remain connected after clear.");
    }

    printTestResult("testGraphClearOnEmptyGraph", passed);
}

// Vertex operation tests
void testGraphAddSingleVertex() {
    /*************************************************
    * Tests adding a single vertex to the Graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies addVertex, containsVertex, getVertexData,
    *       vertex count, edge count, and empty state.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    if (!graph.addVertex(1, "one")) {
        passed = false;
        printFailureDetail("Expected addVertex to succeed for unique id and non-empty data.");
    }

    if (!graph.containsVertex(1)) {
        passed = false;
        printFailureDetail("Expected graph to contain vertex 1 after addVertex.");
    }

    if (!graph.getVertexData(1, data) || data != "one") {
        passed = false;
        printFailureDetail("Expected getVertexData to retrieve data for vertex 1.");
    }

    if (graph.getVertexCount() != 1) {
        passed = false;
        printFailureDetail("Expected vertex count to be 1 after one addVertex.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after adding isolated vertex.");
    }

    if (graph.isEmpty()) {
        passed = false;
        printFailureDetail("Expected graph to not be empty after adding one vertex.");
    }

    printTestResult("testGraphAddSingleVertex", passed);
}

void testGraphAddMultipleVertices() {
    /*************************************************
    * Tests adding multiple vertices to the Graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies multiple unique vertices can be added and retrieved.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");

    if (graph.getVertexCount() != 3) {
        passed = false;
        printFailureDetail("Expected vertex count to be 3 after adding three vertices.");
    }

    if (!graph.containsVertex(1) || !graph.containsVertex(2) || !graph.containsVertex(3)) {
        passed = false;
        printFailureDetail("Expected graph to contain vertices 1, 2, and 3.");
    }

    if (!graph.getVertexData(1, data) || data != "one") {
        passed = false;
        printFailureDetail("Expected vertex 1 data to be \"one\".");
    }

    if (!graph.getVertexData(2, data) || data != "two") {
        passed = false;
        printFailureDetail("Expected vertex 2 data to be \"two\".");
    }

    if (!graph.getVertexData(3, data) || data != "three") {
        passed = false;
        printFailureDetail("Expected vertex 3 data to be \"three\".");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to be 0 after adding only vertices.");
    }

    printTestResult("testGraphAddMultipleVertices", passed);
}

void testGraphRejectDuplicateVertex() {
    /*************************************************
    * Tests that duplicate vertex ids are rejected.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures duplicate addVertex returns false and does not overwrite data.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    if (!graph.addVertex(1, "original")) {
        passed = false;
        printFailureDetail("Expected first addVertex to succeed.");
    }

    if (graph.addVertex(1, "duplicate")) {
        passed = false;
        printFailureDetail("Expected duplicate addVertex to fail.");
    }

    if (graph.getVertexCount() != 1) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 1 after duplicate add attempt.");
    }

    if (!graph.getVertexData(1, data) || data != "original") {
        passed = false;
        printFailureDetail("Expected original vertex data to remain unchanged after duplicate add attempt.");
    }

    printTestResult("testGraphRejectDuplicateVertex", passed);
}

void testGraphRejectEmptyVertexData() {
    /*************************************************
    * Tests that addVertex rejects empty string data.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Enforces the project invariant that vertex data must be non-empty.
    *************************************************/
    Graph graph;
    bool passed = true;

    if (graph.addVertex(1, "")) {
        passed = false;
        printFailureDetail("Expected addVertex to reject empty data string.");
    }

    if (graph.containsVertex(1)) {
        passed = false;
        printFailureDetail("Expected graph to not contain vertex with rejected empty data.");
    }

    if (graph.getVertexCount() != 0) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 0 after rejected empty data.");
    }

    printTestResult("testGraphRejectEmptyVertexData", passed);
}

void testGraphGetExistingVertexData() {
    /*************************************************
    * Tests retrieving data from an existing vertex.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures getVertexData returns true and correct data.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    graph.addVertex(42, "answer");

    if (!graph.getVertexData(42, data)) {
        passed = false;
        printFailureDetail("Expected getVertexData to succeed for existing vertex.");
    }

    if (data != "answer") {
        passed = false;
        printFailureDetail("Expected retrieved data to be \"answer\".");
    }

    printTestResult("testGraphGetExistingVertexData", passed);
}

void testGraphGetMissingVertexData() {
    /*************************************************
    * Tests retrieving data from a missing vertex.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures getVertexData returns false for missing ids.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data = "unchanged";

    graph.addVertex(1, "one");

    if (graph.getVertexData(999, data)) {
        passed = false;
        printFailureDetail("Expected getVertexData to fail for missing vertex.");
    }

    printTestResult("testGraphGetMissingVertexData", passed);
}

void testGraphSetExistingVertexData() {
    /*************************************************
    * Tests modifying data for an existing vertex.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures setVertexData updates only the requested vertex.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");

    if (!graph.setVertexData(1, "updated")) {
        passed = false;
        printFailureDetail("Expected setVertexData to succeed for existing vertex.");
    }

    if (!graph.getVertexData(1, data) || data != "updated") {
        passed = false;
        printFailureDetail("Expected vertex 1 data to be updated.");
    }

    if (!graph.getVertexData(2, data) || data != "two") {
        passed = false;
        printFailureDetail("Expected vertex 2 data to remain unchanged.");
    }

    printTestResult("testGraphSetExistingVertexData", passed);
}

void testGraphSetMissingVertexData() {
    /*************************************************
    * Tests modifying data for a missing vertex.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures setVertexData fails safely for missing ids.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");

    if (graph.setVertexData(999, "missing")) {
        passed = false;
        printFailureDetail("Expected setVertexData to fail for missing vertex.");
    }

    if (graph.getVertexCount() != 1) {
        passed = false;
        printFailureDetail("Expected vertex count to remain unchanged after failed set.");
    }

    if (graph.containsVertex(999)) {
        passed = false;
        printFailureDetail("Expected missing vertex to not be created by setVertexData.");
    }

    printTestResult("testGraphSetMissingVertexData", passed);
}

void testGraphRejectSetEmptyVertexData() {
    /*************************************************
    * Tests that setVertexData rejects empty string data.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures existing data remains unchanged after invalid update.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    graph.addVertex(1, "one");

    if (graph.setVertexData(1, "")) {
        passed = false;
        printFailureDetail("Expected setVertexData to reject empty data string.");
    }

    if (!graph.getVertexData(1, data) || data != "one") {
        passed = false;
        printFailureDetail("Expected original data to remain after rejected empty update.");
    }

    printTestResult("testGraphRejectSetEmptyVertexData", passed);
}

void testGraphRemoveExistingVertex() {
    /*************************************************
    * Tests removing an existing vertex from the Graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies removed vertex is absent and count decreases.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");

    if (!graph.removeVertex(1)) {
        passed = false;
        printFailureDetail("Expected removeVertex to succeed for existing vertex.");
    }

    if (graph.containsVertex(1)) {
        passed = false;
        printFailureDetail("Expected removed vertex 1 to be absent.");
    }

    if (graph.getVertexData(1, data)) {
        passed = false;
        printFailureDetail("Expected getVertexData to fail for removed vertex.");
    }

    if (!graph.containsVertex(2)) {
        passed = false;
        printFailureDetail("Expected vertex 2 to remain after removing vertex 1.");
    }

    if (graph.getVertexCount() != 1) {
        passed = false;
        printFailureDetail("Expected vertex count to be 1 after removing one of two vertices.");
    }

    printTestResult("testGraphRemoveExistingVertex", passed);
}

void testGraphRemoveMissingVertex() {
    /*************************************************
    * Tests removing a vertex that does not exist.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures failed removal does not change existing graph state.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::string data;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");

    if (graph.removeVertex(999)) {
        passed = false;
        printFailureDetail("Expected removeVertex to fail for missing vertex.");
    }

    if (graph.getVertexCount() != 2) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 2 after failed removal.");
    }

    if (!graph.getVertexData(1, data) || data != "one") {
        passed = false;
        printFailureDetail("Expected vertex 1 to remain unchanged after failed removal.");
    }

    if (!graph.getVertexData(2, data) || data != "two") {
        passed = false;
        printFailureDetail("Expected vertex 2 to remain unchanged after failed removal.");
    }

    printTestResult("testGraphRemoveMissingVertex", passed);
}

void testGraphRemoveIsolatedVertex() {
    /*************************************************
    * Tests removing a vertex with no edges.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures edge count remains unchanged when removing isolated vertex.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addEdge(1, 2);
    graph.addVertex(3, "three");

    if (!graph.removeVertex(3)) {
        passed = false;
        printFailureDetail("Expected removeVertex to succeed for isolated vertex.");
    }

    if (graph.containsVertex(3)) {
        passed = false;
        printFailureDetail("Expected isolated vertex 3 to be removed.");
    }

    if (graph.getVertexCount() != 2) {
        passed = false;
        printFailureDetail("Expected vertex count to be 2 after removing isolated vertex.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to remain 1 after removing isolated vertex.");
    }

    if (!graph.hasEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected existing edge 1-2 to remain after removing isolated vertex.");
    }

    printTestResult("testGraphRemoveIsolatedVertex", passed);
}

void testGraphVertexCountAccuracy() {
    /*************************************************
    * Tests that vertex count remains accurate across operations.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Covers successful adds, failed adds, removals, failed removals, and clear.
    *************************************************/
    Graph graph;
    bool passed = true;

    if (graph.getVertexCount() != 0) {
        passed = false;
        printFailureDetail("Expected initial vertex count to be 0.");
    }

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");

    if (graph.getVertexCount() != 3) {
        passed = false;
        printFailureDetail("Expected vertex count to be 3 after three valid adds.");
    }

    graph.addVertex(1, "duplicate");
    graph.addVertex(4, "");

    if (graph.getVertexCount() != 3) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 3 after invalid adds.");
    }

    graph.removeVertex(2);

    if (graph.getVertexCount() != 2) {
        passed = false;
        printFailureDetail("Expected vertex count to be 2 after removing one vertex.");
    }

    graph.removeVertex(999);

    if (graph.getVertexCount() != 2) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 2 after failed removal.");
    }

    graph.clear();

    if (graph.getVertexCount() != 0) {
        passed = false;
        printFailureDetail("Expected vertex count to be 0 after clear.");
    }

    printTestResult("testGraphVertexCountAccuracy", passed);
}

// Edge operation tests
void testGraphAddSingleEdge() {
    /*************************************************
    * Tests adding a single edge between two vertices.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies addEdge, hasEdge symmetry, vertex count,
    *       and edge count.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");

    if (!graph.addEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected addEdge to succeed between existing vertices.");
    }

    if (!graph.hasEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected hasEdge(1, 2) to return true after addEdge.");
    }

    if (!graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected hasEdge(2, 1) to return true for undirected edge.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to be 1 after adding one edge.");
    }

    if (graph.getVertexCount() != 2) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 2 after adding edge.");
    }

    printTestResult("testGraphAddSingleEdge", passed);
}

void testGraphAddMultipleEdges() {
    /*************************************************
    * Tests adding multiple valid edges.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies that several undirected edges can coexist.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 4);

    if (!graph.hasEdge(1, 2) || !graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-2 to exist symmetrically.");
    }

    if (!graph.hasEdge(1, 3) || !graph.hasEdge(3, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-3 to exist symmetrically.");
    }

    if (!graph.hasEdge(2, 4) || !graph.hasEdge(4, 2)) {
        passed = false;
        printFailureDetail("Expected edge 2-4 to exist symmetrically.");
    }

    if (graph.hasEdge(3, 4)) {
        passed = false;
        printFailureDetail("Expected edge 3-4 to not exist.");
    }

    if (graph.getEdgeCount() != 3) {
        passed = false;
        printFailureDetail("Expected edge count to be 3 after adding three edges.");
    }

    printTestResult("testGraphAddMultipleEdges", passed);
}

void testGraphRejectDuplicateEdge() {
    /*************************************************
    * Tests that duplicate edges are rejected.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures duplicate addEdge does not increase edge count.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");

    if (!graph.addEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected first addEdge to succeed.");
    }

    if (graph.addEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected duplicate addEdge(1, 2) to fail.");
    }

    if (graph.addEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected duplicate addEdge(2, 1) to fail for undirected graph.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to remain 1 after duplicate edge attempts.");
    }

    if (!graph.hasEdge(1, 2) || !graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected original edge to remain after duplicate attempts.");
    }

    printTestResult("testGraphRejectDuplicateEdge", passed);
}

void testGraphRejectSelfEdge() {
    /*************************************************
    * Tests that self-edges are rejected.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note The project design does not allow a vertex to edge itself.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");

    if (graph.addEdge(1, 1)) {
        passed = false;
        printFailureDetail("Expected addEdge to reject self-edge.");
    }

    if (graph.hasEdge(1, 1)) {
        passed = false;
        printFailureDetail("Expected hasEdge to return false for self-edge.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after rejected self-edge.");
    }

    printTestResult("testGraphRejectSelfEdge", passed);
}

void testGraphRejectEdgeWithMissingFirstVertex() {
    /*************************************************
    * Tests adding an edge when the first vertex is missing.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures addEdge fails safely when id1 does not exist.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(2, "two");

    if (graph.addEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected addEdge to fail when first vertex is missing.");
    }

    if (graph.hasEdge(1, 2) || graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected no edge to exist after failed addEdge.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after failed addEdge.");
    }

    if (graph.getVertexCount() != 1) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 1 after failed addEdge.");
    }

    printTestResult("testGraphRejectEdgeWithMissingFirstVertex", passed);
}

void testGraphRejectEdgeWithMissingSecondVertex() {
    /*************************************************
    * Tests adding an edge when the second vertex is missing.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures addEdge fails safely when id2 does not exist.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");

    if (graph.addEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected addEdge to fail when second vertex is missing.");
    }

    if (graph.hasEdge(1, 2) || graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected no edge to exist after failed addEdge.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after failed addEdge.");
    }

    if (graph.getVertexCount() != 1) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 1 after failed addEdge.");
    }

    printTestResult("testGraphRejectEdgeWithMissingSecondVertex", passed);
}

void testGraphRejectEdgeWithBothVerticesMissing() {
    /*************************************************
    * Tests adding an edge when both vertices are missing.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures addEdge does not create vertices implicitly.
    *************************************************/
    Graph graph;
    bool passed = true;

    if (graph.addEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected addEdge to fail when both vertices are missing.");
    }

    if (graph.containsVertex(1) || graph.containsVertex(2)) {
        passed = false;
        printFailureDetail("Expected addEdge to not create missing vertices.");
    }

    if (graph.hasEdge(1, 2) || graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected no edge to exist after failed addEdge.");
    }

    if (graph.getVertexCount() != 0) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 0 after failed addEdge.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after failed addEdge.");
    }

    printTestResult("testGraphRejectEdgeWithBothVerticesMissing", passed);
}

void testGraphRemoveExistingEdge() {
    /*************************************************
    * Tests removing an existing edge.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies both directions of the undirected edge are removed.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");

    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    if (!graph.removeEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected removeEdge to succeed for existing edge.");
    }

    if (graph.hasEdge(1, 2) || graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-2 to be removed in both directions.");
    }

    if (!graph.hasEdge(2, 3)) {
        passed = false;
        printFailureDetail("Expected unrelated edge 2-3 to remain.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to be 1 after removing one of two edges.");
    }

    if (graph.getVertexCount() != 3) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 3 after removing edge.");
    }

    printTestResult("testGraphRemoveExistingEdge", passed);
}

void testGraphRemoveMissingEdge() {
    /*************************************************
    * Tests removing an edge that does not exist.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures failed edge removal does not change graph state.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");

    graph.addEdge(1, 2);

    if (graph.removeEdge(2, 3)) {
        passed = false;
        printFailureDetail("Expected removeEdge to fail for missing edge.");
    }

    if (!graph.hasEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected existing edge 1-2 to remain after failed removal.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to remain 1 after failed removal.");
    }

    if (graph.getVertexCount() != 3) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 3 after failed edge removal.");
    }

    printTestResult("testGraphRemoveMissingEdge", passed);
}

void testGraphRemoveSelfEdge() {
    /*************************************************
    * Tests attempting to remove a self-edge.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures removeEdge rejects self-edge removal safely.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addEdge(1, 2);

    if (graph.removeEdge(1, 1)) {
        passed = false;
        printFailureDetail("Expected removeEdge to fail for self-edge.");
    }

    if (!graph.hasEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected existing edge 1-2 to remain after self-edge removal attempt.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to remain 1 after self-edge removal attempt.");
    }

    printTestResult("testGraphRemoveSelfEdge", passed);
}

void testGraphEdgeCountAccuracy() {
    /*************************************************
    * Tests that edge count remains accurate across operations.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Covers valid adds, invalid adds, removals, failed removals,
    *       vertex removal, and clear.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected initial edge count to be 0.");
    }

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(3, 4);

    if (graph.getEdgeCount() != 3) {
        passed = false;
        printFailureDetail("Expected edge count to be 3 after three valid edges.");
    }

    graph.addEdge(1, 2);
    graph.addEdge(2, 2);
    graph.addEdge(1, 999);

    if (graph.getEdgeCount() != 3) {
        passed = false;
        printFailureDetail("Expected edge count to remain 3 after invalid edge attempts.");
    }

    graph.removeEdge(1, 3);

    if (graph.getEdgeCount() != 2) {
        passed = false;
        printFailureDetail("Expected edge count to be 2 after removing one edge.");
    }

    graph.removeEdge(1, 3);
    graph.removeEdge(2, 4);

    if (graph.getEdgeCount() != 2) {
        passed = false;
        printFailureDetail("Expected edge count to remain 2 after failed removals.");
    }

    graph.removeVertex(3);

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to be 1 after removing vertex 3 and its incident edge.");
    }

    graph.clear();

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to be 0 after clear.");
    }

    printTestResult("testGraphEdgeCountAccuracy", passed);
}

// Vertex removal integrity tests
void testGraphRemoveVertexRemovesIncidentEdges() {
    /*************************************************
    * Tests that removing a vertex removes all incident edges.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures no stale edges remain after vertex removal.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);

    if (!graph.removeVertex(1)) {
        passed = false;
        printFailureDetail("Expected removeVertex to succeed for vertex 1.");
    }

    if (graph.containsVertex(1)) {
        passed = false;
        printFailureDetail("Expected vertex 1 to be removed.");
    }

    if (graph.hasEdge(1, 2) || graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-2 to be removed with vertex 1.");
    }

    if (graph.hasEdge(1, 3) || graph.hasEdge(3, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-3 to be removed with vertex 1.");
    }

    if (!graph.containsVertex(2) || !graph.containsVertex(3)) {
        passed = false;
        printFailureDetail("Expected vertices 2 and 3 to remain after removing vertex 1.");
    }

    if (graph.getVertexCount() != 2) {
        passed = false;
        printFailureDetail("Expected vertex count to be 2 after removing one of three vertices.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to be 0 after removing vertex with two incident edges.");
    }

    printTestResult("testGraphRemoveVertexRemovesIncidentEdges", passed);
}

void testGraphRemoveCenterVertexFromStar() {
    /*************************************************
    * Tests removing the center vertex from a star graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies all leaf vertices remain and all incident edges are removed.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "center");
    graph.addVertex(2, "leaf two");
    graph.addVertex(3, "leaf three");
    graph.addVertex(4, "leaf four");
    graph.addVertex(5, "leaf five");

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(1, 4);
    graph.addEdge(1, 5);

    if (!graph.removeVertex(1)) {
        passed = false;
        printFailureDetail("Expected removeVertex to succeed for star center.");
    }

    if (graph.containsVertex(1)) {
        passed = false;
        printFailureDetail("Expected center vertex to be removed.");
    }

    if (!graph.containsVertex(2) || !graph.containsVertex(3) ||
        !graph.containsVertex(4) || !graph.containsVertex(5)) {
        passed = false;
        printFailureDetail("Expected all leaf vertices to remain after center removal.");
        }

    if (graph.hasEdge(2, 1) || graph.hasEdge(3, 1) ||
        graph.hasEdge(4, 1) || graph.hasEdge(5, 1)) {
        passed = false;
        printFailureDetail("Expected no leaf to retain an edge to removed center.");
        }

    if (graph.getVertexCount() != 4) {
        passed = false;
        printFailureDetail("Expected vertex count to be 4 after removing center from five vertices.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to be 0 after removing star center.");
    }

    printTestResult("testGraphRemoveCenterVertexFromStar", passed);
}

void testGraphRemoveVertexFromChain() {
    /*************************************************
    * Tests removing a vertex from the middle of a chain.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures incident edges are removed while unrelated chain edges remain.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);

    if (!graph.removeVertex(2)) {
        passed = false;
        printFailureDetail("Expected removeVertex to succeed for middle chain vertex.");
    }

    if (graph.containsVertex(2)) {
        passed = false;
        printFailureDetail("Expected vertex 2 to be removed.");
    }

    if (graph.hasEdge(1, 2) || graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-2 to be removed.");
    }

    if (graph.hasEdge(2, 3) || graph.hasEdge(3, 2)) {
        passed = false;
        printFailureDetail("Expected edge 2-3 to be removed.");
    }

    if (!graph.hasEdge(3, 4) || !graph.hasEdge(4, 3)) {
        passed = false;
        printFailureDetail("Expected unrelated edge 3-4 to remain.");
    }

    if (!graph.containsVertex(1) || !graph.containsVertex(3) || !graph.containsVertex(4)) {
        passed = false;
        printFailureDetail("Expected vertices 1, 3, and 4 to remain.");
    }

    if (graph.getVertexCount() != 3) {
        passed = false;
        printFailureDetail("Expected vertex count to be 3 after removing one chain vertex.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to be 1 after removing vertex 2 from chain.");
    }

    printTestResult("testGraphRemoveVertexFromChain", passed);
}

void testGraphRemoveVertexFromCycle() {
    /*************************************************
    * Tests removing a vertex from a cycle.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures incident edges are removed and the remaining direct edge persists.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");

    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 1);

    if (!graph.removeVertex(2)) {
        passed = false;
        printFailureDetail("Expected removeVertex to succeed for cycle vertex.");
    }

    if (graph.containsVertex(2)) {
        passed = false;
        printFailureDetail("Expected vertex 2 to be removed.");
    }

    if (graph.hasEdge(1, 2) || graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-2 to be removed.");
    }

    if (graph.hasEdge(2, 3) || graph.hasEdge(3, 2)) {
        passed = false;
        printFailureDetail("Expected edge 2-3 to be removed.");
    }

    if (!graph.hasEdge(1, 3) || !graph.hasEdge(3, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-3 to remain after removing vertex 2.");
    }

    if (graph.getVertexCount() != 2) {
        passed = false;
        printFailureDetail("Expected vertex count to be 2 after removing one cycle vertex.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to be 1 after removing one vertex from triangle cycle.");
    }

    printTestResult("testGraphRemoveVertexFromCycle", passed);
}

void testGraphRemoveVertexMaintainsOtherEdges() {
    /*************************************************
    * Tests that removing a vertex preserves edges not incident to it.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Purposefully removes a connected vertex from a larger graph.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");
    graph.addVertex(5, "five");
    graph.addVertex(6, "six");

    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    graph.addEdge(4, 5);
    graph.addEdge(5, 6);
    graph.addEdge(1, 6);

    if (!graph.removeVertex(3)) {
        passed = false;
        printFailureDetail("Expected removeVertex to succeed for vertex 3.");
    }

    if (graph.containsVertex(3)) {
        passed = false;
        printFailureDetail("Expected vertex 3 to be removed.");
    }

    if (graph.hasEdge(2, 3) || graph.hasEdge(3, 2) ||
        graph.hasEdge(3, 4) || graph.hasEdge(4, 3)) {
        passed = false;
        printFailureDetail("Expected all incident edges for vertex 3 to be removed.");
    }

    if (!graph.hasEdge(1, 2) || !graph.hasEdge(2, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-2 to remain.");
    }

    if (!graph.hasEdge(4, 5) || !graph.hasEdge(5, 4)) {
        passed = false;
        printFailureDetail("Expected edge 4-5 to remain.");
    }

    if (!graph.hasEdge(5, 6) || !graph.hasEdge(6, 5)) {
        passed = false;
        printFailureDetail("Expected edge 5-6 to remain.");
    }

    if (!graph.hasEdge(1, 6) || !graph.hasEdge(6, 1)) {
        passed = false;
        printFailureDetail("Expected edge 1-6 to remain.");
    }

    if (graph.getVertexCount() != 5) {
        passed = false;
        printFailureDetail("Expected vertex count to be 5 after removing one of six vertices.");
    }

    if (graph.getEdgeCount() != 4) {
        passed = false;
        printFailureDetail("Expected edge count to be 4 after removing vertex 3 and two incident edges.");
    }

    printTestResult("testGraphRemoveVertexMaintainsOtherEdges", passed);
}

// Traversal tests
// Breadth First Traversal
void testGraphBreadthFirstTraversalOnEmptyGraph() {
    /*************************************************
    * Tests BFS traversal on an empty graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Expects an empty traversal result.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    actual = graph.breadthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected BFS on empty graph to return empty vector.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    printTestResult("testGraphBreadthFirstTraversalOnEmptyGraph", passed);
}

void testGraphBreadthFirstTraversalMissingStart() {
    /*************************************************
    * Tests BFS traversal when the start vertex is missing.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Expects an empty traversal result without modifying the graph.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addEdge(1, 2);

    actual = graph.breadthFirstTraversal(999);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected BFS from missing start vertex to return empty vector.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    if (graph.getVertexCount() != 2 || graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected missing-start BFS to leave graph unchanged.");
    }

    printTestResult("testGraphBreadthFirstTraversalMissingStart", passed);
}

void testGraphBreadthFirstTraversalSingleVertex() {
    /*************************************************
    * Tests BFS traversal on a graph with one vertex.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Expects traversal to contain only the start vertex.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");

    expected.push_back(1);
    actual = graph.breadthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected BFS on single vertex graph to visit only vertex 1.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    printTestResult("testGraphBreadthFirstTraversalSingleVertex", passed);
}

void testGraphBreadthFirstTraversalConnectedGraph() {
    /*************************************************
    * Tests BFS traversal on a connected graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses fixed insertion order so expected traversal order is predictable.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");
    graph.addVertex(5, "five");

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 4);
    graph.addEdge(2, 5);

    expected.push_back(1);
    expected.push_back(2);
    expected.push_back(3);
    expected.push_back(4);
    expected.push_back(5);

    actual = graph.breadthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected BFS traversal order did not match actual order.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    printTestResult("testGraphBreadthFirstTraversalConnectedGraph", passed);
}

void testGraphBreadthFirstTraversalDisconnectedGraph() {
    /*************************************************
    * Tests BFS traversal on a disconnected graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Traversal should only visit the connected component containing start.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(3, 4);

    expected.push_back(1);
    expected.push_back(2);

    actual = graph.breadthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected BFS to stay within the start vertex component.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    if (vectorContains(actual, 3) || vectorContains(actual, 4)) {
        passed = false;
        printFailureDetail("Expected BFS from vertex 1 to not visit disconnected vertices 3 or 4.");
    }

    printTestResult("testGraphBreadthFirstTraversalDisconnectedGraph", passed);
}

// Depth First Traversal
void testGraphDepthFirstTraversalOnEmptyGraph() {
    /*************************************************
    * Tests DFS traversal on an empty graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Expects an empty traversal result.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    actual = graph.depthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected DFS on empty graph to return empty vector.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    printTestResult("testGraphDepthFirstTraversalOnEmptyGraph", passed);
}

void testGraphDepthFirstTraversalMissingStart() {
    /*************************************************
    * Tests DFS traversal when the start vertex is missing.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Expects an empty traversal result without modifying the graph.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addEdge(1, 2);

    actual = graph.depthFirstTraversal(999);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected DFS from missing start vertex to return empty vector.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    if (graph.getVertexCount() != 2 || graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected missing-start DFS to leave graph unchanged.");
    }

    printTestResult("testGraphDepthFirstTraversalMissingStart", passed);
}

void testGraphDepthFirstTraversalSingleVertex() {
    /*************************************************
    * Tests DFS traversal on a graph with one vertex.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Expects traversal to contain only the start vertex.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");

    expected.push_back(1);
    actual = graph.depthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected DFS on single vertex graph to visit only vertex 1.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    printTestResult("testGraphDepthFirstTraversalSingleVertex", passed);
}

void testGraphDepthFirstTraversalConnectedGraph() {
    /*************************************************
    * Tests DFS traversal on a connected graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses fixed insertion order so expected recursive DFS order is predictable.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");
    graph.addVertex(5, "five");

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 4);
    graph.addEdge(2, 5);

    expected.push_back(1);
    expected.push_back(2);
    expected.push_back(4);
    expected.push_back(5);
    expected.push_back(3);

    actual = graph.depthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected DFS traversal order did not match actual order.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    printTestResult("testGraphDepthFirstTraversalConnectedGraph", passed);
}

void testGraphDepthFirstTraversalDisconnectedGraph() {
    /*************************************************
    * Tests DFS traversal on a disconnected graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Traversal should only visit the connected component containing start.
    *************************************************/
    Graph graph;
    bool passed = true;
    std::vector<int> actual;
    std::vector<int> expected;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(3, 4);

    expected.push_back(1);
    expected.push_back(2);

    actual = graph.depthFirstTraversal(1);

    if (!vectorsMatch(actual, expected)) {
        passed = false;
        printFailureDetail("Expected DFS to stay within the start vertex component.");
        std::cout << "Expected: ";
        printVector(expected);
        std::cout << std::endl;
        std::cout << "Actual:   ";
        printVector(actual);
        std::cout << std::endl;
    }

    if (vectorContains(actual, 3) || vectorContains(actual, 4)) {
        passed = false;
        printFailureDetail("Expected DFS from vertex 1 to not visit disconnected vertices 3 or 4.");
    }

    printTestResult("testGraphDepthFirstTraversalDisconnectedGraph", passed);
}

// Connectedness tests
void testGraphIsConnectedEmptyGraph() {
    /*************************************************
    * Tests isConnected on an empty graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Empty graph is considered connected by project convention.
    *************************************************/
    Graph graph;
    bool passed = true;

    if (!graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected empty graph to be considered connected.");
    }

    printTestResult("testGraphIsConnectedEmptyGraph", passed);
}

void testGraphIsConnectedSingleVertex() {
    /*************************************************
    * Tests isConnected on a graph with one vertex.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note A single vertex graph is connected.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");

    if (!graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected single vertex graph to be connected.");
    }

    if (graph.getVertexCount() != 1) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 1 after isConnected.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after isConnected.");
    }

    printTestResult("testGraphIsConnectedSingleVertex", passed);
}

void testGraphIsConnectedSimpleConnectedGraph() {
    /*************************************************
    * Tests isConnected on a simple connected graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses a chain where every vertex is reachable.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);

    if (!graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected chain graph 1-2-3-4 to be connected.");
    }

    if (graph.getVertexCount() != 4) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 4 after isConnected.");
    }

    if (graph.getEdgeCount() != 3) {
        passed = false;
        printFailureDetail("Expected edge count to remain 3 after isConnected.");
    }

    printTestResult("testGraphIsConnectedSimpleConnectedGraph", passed);
}

void testGraphIsConnectedDisconnectedGraph() {
    /*************************************************
    * Tests isConnected on a disconnected graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Graph has two separate components.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(3, 4);

    if (graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected graph with components 1-2 and 3-4 to be disconnected.");
    }

    if (graph.getVertexCount() != 4) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 4 after isConnected.");
    }

    if (graph.getEdgeCount() != 2) {
        passed = false;
        printFailureDetail("Expected edge count to remain 2 after isConnected.");
    }

    printTestResult("testGraphIsConnectedDisconnectedGraph", passed);
}

void testGraphIsConnectedWithIsolatedVertex() {
    /*************************************************
    * Tests isConnected when one vertex is isolated.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note A graph with multiple vertices and one isolated vertex is disconnected.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");

    graph.addEdge(1, 2);

    if (graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected graph with isolated vertex 3 to be disconnected.");
    }

    if (!graph.containsVertex(3)) {
        passed = false;
        printFailureDetail("Expected isolated vertex 3 to remain present.");
    }

    if (graph.getVertexCount() != 3) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 3 after isConnected.");
    }

    if (graph.getEdgeCount() != 1) {
        passed = false;
        printFailureDetail("Expected edge count to remain 1 after isConnected.");
    }

    printTestResult("testGraphIsConnectedWithIsolatedVertex", passed);
}

void testGraphIsConnectedAfterAddingBridge() {
    /*************************************************
    * Tests isConnected after adding a bridge between components.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Adding edge 2-3 connects two previously separate components.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(3, 4);

    if (graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected graph to be disconnected before bridge is added.");
    }

    if (!graph.addEdge(2, 3)) {
        passed = false;
        printFailureDetail("Expected bridge edge 2-3 to be added successfully.");
    }

    if (!graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected graph to become connected after adding bridge edge 2-3.");
    }

    if (graph.getEdgeCount() != 3) {
        passed = false;
        printFailureDetail("Expected edge count to be 3 after adding bridge.");
    }

    printTestResult("testGraphIsConnectedAfterAddingBridge", passed);
}

void testGraphIsConnectedAfterRemovingBridge() {
    /*************************************************
    * Tests isConnected after removing a bridge edge.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Removing bridge edge 2-3 disconnects the graph.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);

    if (!graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected graph to be connected before bridge removal.");
    }

    if (!graph.removeEdge(2, 3)) {
        passed = false;
        printFailureDetail("Expected bridge edge 2-3 to be removed successfully.");
    }

    if (graph.isConnected()) {
        passed = false;
        printFailureDetail("Expected graph to become disconnected after removing bridge edge 2-3.");
    }

    if (graph.hasEdge(2, 3) || graph.hasEdge(3, 2)) {
        passed = false;
        printFailureDetail("Expected bridge edge 2-3 to be absent after removal.");
    }

    if (!graph.hasEdge(1, 2)) {
        passed = false;
        printFailureDetail("Expected edge 1-2 to remain after bridge removal.");
    }

    if (!graph.hasEdge(3, 4)) {
        passed = false;
        printFailureDetail("Expected edge 3-4 to remain after bridge removal.");
    }

    if (graph.getEdgeCount() != 2) {
        passed = false;
        printFailureDetail("Expected edge count to be 2 after removing one bridge from three edges.");
    }

    printTestResult("testGraphIsConnectedAfterRemovingBridge", passed);
}

// Print method tests
void testGraphPrintEmpty() {
    /*************************************************
    * Tests printGraph on an empty graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note This is a visual verification test. PASS means printGraph ran.
    *************************************************/
    Graph graph;
    bool passed = true;

    std::cout << "Empty graph print output:" << std::endl;
    graph.printGraph();

    if (!graph.isEmpty()) {
        passed = false;
        printFailureDetail("Expected graph to remain empty after printGraph.");
    }

    if (graph.getVertexCount() != 0) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 0 after printGraph.");
    }

    if (graph.getEdgeCount() != 0) {
        passed = false;
        printFailureDetail("Expected edge count to remain 0 after printGraph.");
    }

    printTestResult("testGraphPrintEmpty", passed);
}

void testGraphPrintPopulated() {
    /*************************************************
    * Tests printGraph on a populated graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note This is a visual verification test. PASS means printGraph ran
    *       without modifying the graph.
    *************************************************/
    Graph graph;
    bool passed = true;

    graph.addVertex(1, "one");
    graph.addVertex(2, "two");
    graph.addVertex(3, "three");
    graph.addVertex(4, "four");

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 4);

    std::cout << "Populated graph print output:" << std::endl;
    graph.printGraph();

    if (graph.getVertexCount() != 4) {
        passed = false;
        printFailureDetail("Expected vertex count to remain 4 after printGraph.");
    }

    if (graph.getEdgeCount() != 3) {
        passed = false;
        printFailureDetail("Expected edge count to remain 3 after printGraph.");
    }

    if (!graph.hasEdge(1, 2) || !graph.hasEdge(1, 3) || !graph.hasEdge(2, 4)) {
        passed = false;
        printFailureDetail("Expected all edges to remain after printGraph.");
    }

    printTestResult("testGraphPrintPopulated", passed);
}

// Deterministic test runner
void runGraphDeterministicTests() {
    /*************************************************
    * Runs all deterministic Graph tests.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Executes all explicit Graph test cases in sequence.
    *************************************************/
    printSectionHeader("GRAPH DETERMINISTIC TESTS");

    printSectionHeader("CONSTRUCTOR AND EMPTY GRAPH TESTS");

    printTestHeader("testGraphStartsEmpty");
    testGraphStartsEmpty();

    printTestHeader("testGraphClearOnEmptyGraph");
    testGraphClearOnEmptyGraph();

    printSectionHeader("VERTEX OPERATION TESTS");

    printTestHeader("testGraphAddSingleVertex");
    testGraphAddSingleVertex();

    printTestHeader("testGraphAddMultipleVertices");
    testGraphAddMultipleVertices();

    printTestHeader("testGraphRejectDuplicateVertex");
    testGraphRejectDuplicateVertex();

    printTestHeader("testGraphRejectEmptyVertexData");
    testGraphRejectEmptyVertexData();

    printTestHeader("testGraphGetExistingVertexData");
    testGraphGetExistingVertexData();

    printTestHeader("testGraphGetMissingVertexData");
    testGraphGetMissingVertexData();

    printTestHeader("testGraphSetExistingVertexData");
    testGraphSetExistingVertexData();

    printTestHeader("testGraphSetMissingVertexData");
    testGraphSetMissingVertexData();

    printTestHeader("testGraphRejectSetEmptyVertexData");
    testGraphRejectSetEmptyVertexData();

    printTestHeader("testGraphRemoveExistingVertex");
    testGraphRemoveExistingVertex();

    printTestHeader("testGraphRemoveMissingVertex");
    testGraphRemoveMissingVertex();

    printTestHeader("testGraphRemoveIsolatedVertex");
    testGraphRemoveIsolatedVertex();

    printTestHeader("testGraphVertexCountAccuracy");
    testGraphVertexCountAccuracy();

    printSectionHeader("EDGE OPERATION TESTS");

    printTestHeader("testGraphAddSingleEdge");
    testGraphAddSingleEdge();

    printTestHeader("testGraphAddMultipleEdges");
    testGraphAddMultipleEdges();

    printTestHeader("testGraphRejectDuplicateEdge");
    testGraphRejectDuplicateEdge();

    printTestHeader("testGraphRejectSelfEdge");
    testGraphRejectSelfEdge();

    printTestHeader("testGraphRejectEdgeWithMissingFirstVertex");
    testGraphRejectEdgeWithMissingFirstVertex();

    printTestHeader("testGraphRejectEdgeWithMissingSecondVertex");
    testGraphRejectEdgeWithMissingSecondVertex();

    printTestHeader("testGraphRejectEdgeWithBothVerticesMissing");
    testGraphRejectEdgeWithBothVerticesMissing();

    printTestHeader("testGraphRemoveExistingEdge");
    testGraphRemoveExistingEdge();

    printTestHeader("testGraphRemoveMissingEdge");
    testGraphRemoveMissingEdge();

    printTestHeader("testGraphRemoveSelfEdge");
    testGraphRemoveSelfEdge();

    printTestHeader("testGraphEdgeCountAccuracy");
    testGraphEdgeCountAccuracy();

    printSectionHeader("VERTEX REMOVAL INTEGRITY TESTS");

    printTestHeader("testGraphRemoveVertexRemovesIncidentEdges");
    testGraphRemoveVertexRemovesIncidentEdges();

    printTestHeader("testGraphRemoveCenterVertexFromStar");
    testGraphRemoveCenterVertexFromStar();

    printTestHeader("testGraphRemoveVertexFromChain");
    testGraphRemoveVertexFromChain();

    printTestHeader("testGraphRemoveVertexFromCycle");
    testGraphRemoveVertexFromCycle();

    printTestHeader("testGraphRemoveVertexMaintainsOtherEdges");
    testGraphRemoveVertexMaintainsOtherEdges();

    printSectionHeader("TRAVERSAL TESTS");

    printTestHeader("testGraphBreadthFirstTraversalOnEmptyGraph");
    testGraphBreadthFirstTraversalOnEmptyGraph();

    printTestHeader("testGraphBreadthFirstTraversalMissingStart");
    testGraphBreadthFirstTraversalMissingStart();

    printTestHeader("testGraphBreadthFirstTraversalSingleVertex");
    testGraphBreadthFirstTraversalSingleVertex();

    printTestHeader("testGraphBreadthFirstTraversalConnectedGraph");
    testGraphBreadthFirstTraversalConnectedGraph();

    printTestHeader("testGraphBreadthFirstTraversalDisconnectedGraph");
    testGraphBreadthFirstTraversalDisconnectedGraph();

    printTestHeader("testGraphDepthFirstTraversalOnEmptyGraph");
    testGraphDepthFirstTraversalOnEmptyGraph();

    printTestHeader("testGraphDepthFirstTraversalMissingStart");
    testGraphDepthFirstTraversalMissingStart();

    printTestHeader("testGraphDepthFirstTraversalSingleVertex");
    testGraphDepthFirstTraversalSingleVertex();

    printTestHeader("testGraphDepthFirstTraversalConnectedGraph");
    testGraphDepthFirstTraversalConnectedGraph();

    printTestHeader("testGraphDepthFirstTraversalDisconnectedGraph");
    testGraphDepthFirstTraversalDisconnectedGraph();

    printSectionHeader("CONNECTEDNESS TESTS");

    printTestHeader("testGraphIsConnectedEmptyGraph");
    testGraphIsConnectedEmptyGraph();

    printTestHeader("testGraphIsConnectedSingleVertex");
    testGraphIsConnectedSingleVertex();

    printTestHeader("testGraphIsConnectedSimpleConnectedGraph");
    testGraphIsConnectedSimpleConnectedGraph();

    printTestHeader("testGraphIsConnectedDisconnectedGraph");
    testGraphIsConnectedDisconnectedGraph();

    printTestHeader("testGraphIsConnectedWithIsolatedVertex");
    testGraphIsConnectedWithIsolatedVertex();

    printTestHeader("testGraphIsConnectedAfterAddingBridge");
    testGraphIsConnectedAfterAddingBridge();

    printTestHeader("testGraphIsConnectedAfterRemovingBridge");
    testGraphIsConnectedAfterRemovingBridge();

    printSectionHeader("PRINT METHOD TESTS");

    printTestHeader("testGraphPrintEmpty");
    testGraphPrintEmpty();

    printTestHeader("testGraphPrintPopulated");
    testGraphPrintPopulated();
}

/******************************
Graph randomized test functions
******************************/
void testGraphRandomizedSmallStress() {
    /*************************************************
    * Performs small randomized stress testing on the Graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses a vector-based oracle to validate Graph behavior after
    *       many randomized operations with frequent invalid attempts.
    *************************************************/
    Graph graph;
    bool passed = true;

    std::vector<int> oracleIds;
    std::vector<std::string> oracleData;
    std::vector<std::vector<int>> oracleNeighbors;

    constexpr int OPERATIONS = 500;
    int oracleEdgeCount = 0;
    int operation = 0;
    int id1 = 0;
    int id2 = 0;
    int index1 = -1;
    int index2 = -1;
    bool expectedResult = false;
    bool actualResult = false;
    std::string value;
    std::string actualData;

    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    std::uniform_int_distribution<int> opDist(0, 6);
    std::uniform_int_distribution<int> idDist(1, 25);

    for (int i = 0; i < OPERATIONS && passed; i++) {
        operation = opDist(rng);
        id1 = idDist(rng);
        id2 = idDist(rng);
        value = "value_" + std::to_string(id1);

        index1 = findOracleVertex(oracleIds, id1);
        index2 = findOracleVertex(oracleIds, id2);

        if (operation == 0) {
            actualResult = graph.addVertex(id1, value);
            expectedResult = (index1 < 0 && !value.empty());

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addVertex result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleIds.push_back(id1);
                oracleData.push_back(value);
                oracleNeighbors.push_back(std::vector<int>());
            }
        }
        else if (operation == 1) {
            actualResult = graph.removeVertex(id1);
            expectedResult = (index1 >= 0);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeVertex result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleEdgeCount -= static_cast<int>(oracleNeighbors[index1].size());

                for (int j = 0; j < static_cast<int>(oracleNeighbors[index1].size()); j++) {
                    index2 = findOracleVertex(oracleIds, oracleNeighbors[index1][j]);

                    if (index2 >= 0) {
                        oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                    }
                }

                oracleIds.erase(oracleIds.begin() + index1);
                oracleData.erase(oracleData.begin() + index1);
                oracleNeighbors.erase(oracleNeighbors.begin() + index1);
            }
        }
        else if (operation == 2) {
            actualResult = graph.addEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              index1 >= 0 &&
                              index2 >= 0 &&
                              !oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addEdge result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleAddNeighbor(oracleNeighbors[index1], id2);
                oracleAddNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount++;
            }
        }
        else if (operation == 3) {
            actualResult = graph.removeEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeEdge result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleRemoveNeighbor(oracleNeighbors[index1], id2);
                oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount--;
            }
        }
        else if (operation == 4) {
            value = "updated_" + std::to_string(id1);
            actualResult = graph.setVertexData(id1, value);
            expectedResult = (index1 >= 0 && !value.empty());

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("setVertexData result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleData[index1] = value;
            }
        }
        else if (operation == 5) {
            actualResult = graph.containsVertex(id1);
            expectedResult = (index1 >= 0);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("containsVertex result did not match oracle expectation.");
            }

            actualData = "";
            actualResult = graph.getVertexData(id1, actualData);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("getVertexData result did not match oracle expectation.");
            }

            if (passed && expectedResult && actualData != oracleData[index1]) {
                passed = false;
                printFailureDetail("getVertexData returned data that did not match oracle.");
            }
        }
        else {
            actualResult = graph.hasEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("hasEdge result did not match oracle expectation.");
            }
        }

        if (passed) {
            passed = validateGraphAgainstOracle(graph,
                                                oracleIds,
                                                oracleData,
                                                oracleNeighbors,
                                                oracleEdgeCount);
        }
    }

    printTestResult("testGraphRandomizedSmallStress", passed);
}

void testGraphRandomizedMediumStress() {
    /*************************************************
    * Performs medium randomized stress testing on the Graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses more operations and a wider id range than the small stress test.
    *************************************************/
    Graph graph;
    bool passed = true;

    std::vector<int> oracleIds;
    std::vector<std::string> oracleData;
    std::vector<std::vector<int>> oracleNeighbors;

    constexpr int OPERATIONS = 1500;
    int oracleEdgeCount = 0;
    int operation = 0;
    int id1 = 0;
    int id2 = 0;
    int index1 = -1;
    int index2 = -1;
    bool expectedResult = false;
    bool actualResult = false;
    std::string value;
    std::string actualData;

    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)) + 1);
    std::uniform_int_distribution<int> opDist(0, 6);
    std::uniform_int_distribution<int> idDist(1, 100);

    for (int i = 0; i < OPERATIONS && passed; i++) {
        operation = opDist(rng);
        id1 = idDist(rng);
        id2 = idDist(rng);
        value = "value_" + std::to_string(id1);

        index1 = findOracleVertex(oracleIds, id1);
        index2 = findOracleVertex(oracleIds, id2);

        if (operation == 0) {
            actualResult = graph.addVertex(id1, value);
            expectedResult = (index1 < 0 && !value.empty());

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addVertex result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleIds.push_back(id1);
                oracleData.push_back(value);
                oracleNeighbors.push_back(std::vector<int>());
            }
        }
        else if (operation == 1) {
            actualResult = graph.removeVertex(id1);
            expectedResult = (index1 >= 0);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeVertex result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleEdgeCount -= static_cast<int>(oracleNeighbors[index1].size());

                for (int j = 0; j < static_cast<int>(oracleNeighbors[index1].size()); j++) {
                    index2 = findOracleVertex(oracleIds, oracleNeighbors[index1][j]);

                    if (index2 >= 0) {
                        oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                    }
                }

                oracleIds.erase(oracleIds.begin() + index1);
                oracleData.erase(oracleData.begin() + index1);
                oracleNeighbors.erase(oracleNeighbors.begin() + index1);
            }
        }
        else if (operation == 2) {
            actualResult = graph.addEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              index1 >= 0 &&
                              index2 >= 0 &&
                              !oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addEdge result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleAddNeighbor(oracleNeighbors[index1], id2);
                oracleAddNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount++;
            }
        }
        else if (operation == 3) {
            actualResult = graph.removeEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeEdge result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleRemoveNeighbor(oracleNeighbors[index1], id2);
                oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount--;
            }
        }
        else if (operation == 4) {
            value = "updated_" + std::to_string(id1);
            actualResult = graph.setVertexData(id1, value);
            expectedResult = (index1 >= 0 && !value.empty());

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("setVertexData result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleData[index1] = value;
            }
        }
        else if (operation == 5) {
            actualResult = graph.containsVertex(id1);
            expectedResult = (index1 >= 0);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("containsVertex result did not match oracle expectation.");
            }

            actualData = "";
            actualResult = graph.getVertexData(id1, actualData);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("getVertexData result did not match oracle expectation.");
            }

            if (passed && expectedResult && actualData != oracleData[index1]) {
                passed = false;
                printFailureDetail("getVertexData returned data that did not match oracle.");
            }
        }
        else {
            actualResult = graph.hasEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("hasEdge result did not match oracle expectation.");
            }
        }

        if (passed) {
            passed = validateGraphAgainstOracle(graph,
                                                oracleIds,
                                                oracleData,
                                                oracleNeighbors,
                                                oracleEdgeCount);
        }
    }

    printTestResult("testGraphRandomizedMediumStress", passed);
}

void testGraphRandomizedLargeStress() {
    /*************************************************
    * Performs large randomized stress testing on the Graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Stresses edge count, vertex removal cleanup, and defensive checks.
    *************************************************/
    Graph graph;
    bool passed = true;

    std::vector<int> oracleIds;
    std::vector<std::string> oracleData;
    std::vector<std::vector<int>> oracleNeighbors;

    constexpr int OPERATIONS = 3000;
    int oracleEdgeCount = 0;
    int operation = 0;
    int id1 = 0;
    int id2 = 0;
    int index1 = -1;
    int index2 = -1;
    bool expectedResult = false;
    bool actualResult = false;
    std::string value;
    std::string actualData;

    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)) + 2);
    std::uniform_int_distribution<int> opDist(0, 6);
    std::uniform_int_distribution<int> idDist(1, 250);

    for (int i = 0; i < OPERATIONS && passed; i++) {
        operation = opDist(rng);
        id1 = idDist(rng);
        id2 = idDist(rng);
        value = "value_" + std::to_string(id1);

        index1 = findOracleVertex(oracleIds, id1);
        index2 = findOracleVertex(oracleIds, id2);

        if (operation == 0) {
            actualResult = graph.addVertex(id1, value);
            expectedResult = (index1 < 0 && !value.empty());

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addVertex result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleIds.push_back(id1);
                oracleData.push_back(value);
                oracleNeighbors.push_back(std::vector<int>());
            }
        }
        else if (operation == 1) {
            actualResult = graph.removeVertex(id1);
            expectedResult = (index1 >= 0);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeVertex result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleEdgeCount -= static_cast<int>(oracleNeighbors[index1].size());

                for (int j = 0; j < static_cast<int>(oracleNeighbors[index1].size()); j++) {
                    index2 = findOracleVertex(oracleIds, oracleNeighbors[index1][j]);

                    if (index2 >= 0) {
                        oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                    }
                }

                oracleIds.erase(oracleIds.begin() + index1);
                oracleData.erase(oracleData.begin() + index1);
                oracleNeighbors.erase(oracleNeighbors.begin() + index1);
            }
        }
        else if (operation == 2) {
            actualResult = graph.addEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              index1 >= 0 &&
                              index2 >= 0 &&
                              !oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addEdge result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleAddNeighbor(oracleNeighbors[index1], id2);
                oracleAddNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount++;
            }
        }
        else if (operation == 3) {
            actualResult = graph.removeEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeEdge result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleRemoveNeighbor(oracleNeighbors[index1], id2);
                oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount--;
            }
        }
        else if (operation == 4) {
            value = "updated_" + std::to_string(id1);
            actualResult = graph.setVertexData(id1, value);
            expectedResult = (index1 >= 0 && !value.empty());

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("setVertexData result did not match oracle expectation.");
            }

            if (passed && expectedResult) {
                oracleData[index1] = value;
            }
        }
        else if (operation == 5) {
            actualResult = graph.containsVertex(id1);
            expectedResult = (index1 >= 0);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("containsVertex result did not match oracle expectation.");
            }

            actualData = "";
            actualResult = graph.getVertexData(id1, actualData);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("getVertexData result did not match oracle expectation.");
            }

            if (passed && expectedResult && actualData != oracleData[index1]) {
                passed = false;
                printFailureDetail("getVertexData returned data that did not match oracle.");
            }
        }
        else {
            actualResult = graph.hasEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("hasEdge result did not match oracle expectation.");
            }
        }

        if (passed) {
            passed = validateGraphAgainstOracle(graph,
                                                oracleIds,
                                                oracleData,
                                                oracleNeighbors,
                                                oracleEdgeCount);
        }
    }

    printTestResult("testGraphRandomizedLargeStress", passed);
}

void testGraphRandomizedClearAndRebuildStress() {
    /*************************************************
    * Performs randomized clear and rebuild stress testing on the Graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Repeatedly clears and rebuilds the graph to verify reset behavior.
    *************************************************/
    Graph graph;
    bool passed = true;

    std::vector<int> oracleIds;
    std::vector<std::string> oracleData;
    std::vector<std::vector<int>> oracleNeighbors;

    constexpr int OPERATIONS = 1000;
    int oracleEdgeCount = 0;
    int operation = 0;
    int id1 = 0;
    int id2 = 0;
    int index1 = -1;
    int index2 = -1;
    bool expectedResult = false;
    bool actualResult = false;
    std::string value;

    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)) + 3);
    std::uniform_int_distribution<int> opDist(0, 4);
    std::uniform_int_distribution<int> idDist(1, 75);

    for (int i = 0; i < OPERATIONS && passed; i++) {
        operation = opDist(rng);
        id1 = idDist(rng);
        id2 = idDist(rng);
        value = "value_" + std::to_string(id1);

        index1 = findOracleVertex(oracleIds, id1);
        index2 = findOracleVertex(oracleIds, id2);

        if (operation == 0) {
            actualResult = graph.addVertex(id1, value);
            expectedResult = (index1 < 0 && !value.empty());

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addVertex result did not match oracle expectation during clear stress.");
            }

            if (passed && expectedResult) {
                oracleIds.push_back(id1);
                oracleData.push_back(value);
                oracleNeighbors.push_back(std::vector<int>());
            }
        }
        else if (operation == 1) {
            actualResult = graph.addEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              index1 >= 0 &&
                              index2 >= 0 &&
                              !oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("addEdge result did not match oracle expectation during clear stress.");
            }

            if (passed && expectedResult) {
                oracleAddNeighbor(oracleNeighbors[index1], id2);
                oracleAddNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount++;
            }
        }
        else if (operation == 2) {
            actualResult = graph.removeVertex(id1);
            expectedResult = (index1 >= 0);

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeVertex result did not match oracle expectation during clear stress.");
            }

            if (passed && expectedResult) {
                oracleEdgeCount -= static_cast<int>(oracleNeighbors[index1].size());

                for (int j = 0; j < static_cast<int>(oracleNeighbors[index1].size()); j++) {
                    index2 = findOracleVertex(oracleIds, oracleNeighbors[index1][j]);

                    if (index2 >= 0) {
                        oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                    }
                }

                oracleIds.erase(oracleIds.begin() + index1);
                oracleData.erase(oracleData.begin() + index1);
                oracleNeighbors.erase(oracleNeighbors.begin() + index1);
            }
        }
        else if (operation == 3) {
            actualResult = graph.removeEdge(id1, id2);
            expectedResult = (id1 != id2 &&
                              oracleHasEdge(oracleIds, oracleNeighbors, id1, id2));

            if (actualResult != expectedResult) {
                passed = false;
                printFailureDetail("removeEdge result did not match oracle expectation during clear stress.");
            }

            if (passed && expectedResult) {
                oracleRemoveNeighbor(oracleNeighbors[index1], id2);
                oracleRemoveNeighbor(oracleNeighbors[index2], id1);
                oracleEdgeCount--;
            }
        }
        else {
            graph.clear();
            oracleIds.clear();
            oracleData.clear();
            oracleNeighbors.clear();
            oracleEdgeCount = 0;

            if (!graph.isEmpty()) {
                passed = false;
                printFailureDetail("Expected graph to be empty immediately after clear.");
            }

            if (graph.getVertexCount() != 0) {
                passed = false;
                printFailureDetail("Expected vertex count to be 0 immediately after clear.");
            }

            if (graph.getEdgeCount() != 0) {
                passed = false;
                printFailureDetail("Expected edge count to be 0 immediately after clear.");
            }
        }

        if (passed) {
            passed = validateGraphAgainstOracle(graph,
                                                oracleIds,
                                                oracleData,
                                                oracleNeighbors,
                                                oracleEdgeCount);
        }
    }

    printTestResult("testGraphRandomizedClearAndRebuildStress", passed);
}

// Randomized test runner
void runGraphRandomizedTests() {
    /*************************************************
    * Runs all randomized Graph tests.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Executes randomized oracle-based stress testing for the Graph.
    *************************************************/
    printSectionHeader("GRAPH RANDOMIZED TESTS");

    printTestHeader("testGraphRandomizedSmallStress");
    testGraphRandomizedSmallStress();

    printTestHeader("testGraphRandomizedMediumStress");
    testGraphRandomizedMediumStress();

    printTestHeader("testGraphRandomizedLargeStress");
    testGraphRandomizedLargeStress();

    printTestHeader("testGraphRandomizedClearAndRebuildStress");
    testGraphRandomizedClearAndRebuildStress();
}

/***************
Full test runner
***************/
void runAllTests() {
    /*************************************************
    * Runs the full test suite for the assignment.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Executes deterministic and randomized Graph tests in sequence.
    *************************************************/
    printSectionHeader("BEGINNING FULL GRAPH TEST SUITE");

    runGraphDeterministicTests();
    runGraphRandomizedTests();

    printSectionHeader("END OF GRAPH TEST SUITE");
}