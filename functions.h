/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Final Project - Graphs
* Purpose: Header file for the functions module which hosts the
* functions used to test the Graph. All directives for the
* testing functions are located here.
***********************************************************/

#ifndef GRAPH_TEST_FUNCTIONS_H
#define GRAPH_TEST_FUNCTIONS_H

#include "graph.h"
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <random>

/**************
Print functions
**************/
void printTestHeader(const std::string& testName);
void printSectionHeader(const std::string& sectionName);
void printTestResult(const std::string& testName, bool passed);
void printFailureDetail(const std::string& detail);
void printVector(const std::vector<int>& values);

/***********************
General helper functions
***********************/
bool vectorsMatch(const std::vector<int>& actual, const std::vector<int>& expected);
bool vectorContains(const std::vector<int>& values, int target);

/**********************
Oracle helper functions
**********************/
int findOracleVertex(const std::vector<int>& oracleIds, int id);
bool oracleHasEdge(const std::vector<int>& oracleIds,
                   const std::vector<std::vector<int>>& oracleNeighbors,
                   int id1,
                   int id2);
void oracleAddNeighbor(std::vector<int>& neighbors, int id);
void oracleRemoveNeighbor(std::vector<int>& neighbors, int id);
bool validateGraphAgainstOracle(const Graph& graph,
                                const std::vector<int>& oracleIds,
                                const std::vector<std::string>& oracleData,
                                const std::vector<std::vector<int>>& oracleNeighbors,
                                int oracleEdgeCount);

/*********************************
Graph deterministic test functions
*********************************/
// Constructor and empty graph tests
void testGraphStartsEmpty();
void testGraphClearOnEmptyGraph();

// Vertex operation tests
void testGraphAddSingleVertex();
void testGraphAddMultipleVertices();
void testGraphRejectDuplicateVertex();
void testGraphRejectEmptyVertexData();
void testGraphGetExistingVertexData();
void testGraphGetMissingVertexData();
void testGraphSetExistingVertexData();
void testGraphSetMissingVertexData();
void testGraphRejectSetEmptyVertexData();
void testGraphRemoveExistingVertex();
void testGraphRemoveMissingVertex();
void testGraphRemoveIsolatedVertex();
void testGraphVertexCountAccuracy();

// Edge operation tests
void testGraphAddSingleEdge();
void testGraphAddMultipleEdges();
void testGraphRejectDuplicateEdge();
void testGraphRejectSelfEdge();
void testGraphRejectEdgeWithMissingFirstVertex();
void testGraphRejectEdgeWithMissingSecondVertex();
void testGraphRejectEdgeWithBothVerticesMissing();
void testGraphRemoveExistingEdge();
void testGraphRemoveMissingEdge();
void testGraphRemoveSelfEdge();
void testGraphEdgeCountAccuracy();

// Vertex removal integrity tests
void testGraphRemoveVertexRemovesIncidentEdges();
void testGraphRemoveCenterVertexFromStar();
void testGraphRemoveVertexFromChain();
void testGraphRemoveVertexFromCycle();
void testGraphRemoveVertexMaintainsOtherEdges();

// Traversal tests
// Breadth First Traversal
void testGraphBreadthFirstTraversalOnEmptyGraph();
void testGraphBreadthFirstTraversalMissingStart();
void testGraphBreadthFirstTraversalSingleVertex();
void testGraphBreadthFirstTraversalConnectedGraph();
void testGraphBreadthFirstTraversalDisconnectedGraph();

// Depth First Traversal
void testGraphDepthFirstTraversalOnEmptyGraph();
void testGraphDepthFirstTraversalMissingStart();
void testGraphDepthFirstTraversalSingleVertex();
void testGraphDepthFirstTraversalConnectedGraph();
void testGraphDepthFirstTraversalDisconnectedGraph();

// Connectedness tests
void testGraphIsConnectedEmptyGraph();
void testGraphIsConnectedSingleVertex();
void testGraphIsConnectedSimpleConnectedGraph();
void testGraphIsConnectedDisconnectedGraph();
void testGraphIsConnectedWithIsolatedVertex();
void testGraphIsConnectedAfterAddingBridge();
void testGraphIsConnectedAfterRemovingBridge();

// Print method tests
void testGraphPrintEmpty();
void testGraphPrintPopulated();

// Deterministic test runner
void runGraphDeterministicTests();

/******************************
Graph randomized test functions
******************************/
void testGraphRandomizedSmallStress();
void testGraphRandomizedMediumStress();
void testGraphRandomizedLargeStress();
void testGraphRandomizedClearAndRebuildStress();

// Randomized test runner
void runGraphRandomizedTests();

/***************
Full test runner
***************/
void runAllTests();

#endif // GRAPH_TEST_FUNCTIONS_H