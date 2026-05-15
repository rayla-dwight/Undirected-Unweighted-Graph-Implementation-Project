/*********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Final Project - Graphs
* Purpose: Header file for the Graph class, an ADT. All
* directives for the Graph class methods are located here.
*********************************************************/

#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
using std::cout;
using std::endl;
#include <queue>
using std::queue;
#include "vertex.h"

class Graph {

public:
    /************************
    Constructor/Destructor
    ************************/
    Graph();
    ~Graph();

    /****************
    Getters/Accessors
    ****************/
    bool containsVertex(int) const;
    bool hasEdge(int, int) const;
    bool getVertexData(int, string&) const;
    bool isEmpty() const;
    int getVertexCount() const;
    int getEdgeCount() const;
    bool isConnected() const;
    vector<int> breadthFirstTraversal(int) const;
    vector<int> depthFirstTraversal(int) const;

    /***************
    Setters/Mutators
    ***************/
    bool addVertex(int, const string&);
    bool addEdge(int, int);
    bool removeVertex(int);
    bool removeEdge(int, int);
    bool setVertexData(int, const string&);
    void clear();

    /************
    Print Methods
    ************/
    void printGraph() const;

private:
    /*********
    Attributes
    *********/
    vector<VertexNode> vertices;
    int edgeCount;

    /****************
    Getters/Accessors
    ****************/
    int findVertex(int) const;
    bool isNeighbor(int, int) const;
    void depthFirstTraversalHelper(int, vector<int>&) const;

    /***************
    Setters/Mutators
    ***************/
    void removeNeighbor(int, int);

};

#endif //GRAPH_H