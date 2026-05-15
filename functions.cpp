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