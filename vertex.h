/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Final Project - Graphs
* Purpose: Header file for the data structs necessary to create
* vertexes for the graph.
***********************************************************/

#ifndef VERTEX_DATA_H
#define VERTEX_DATA_H

#include <string>
#include <vector>
using std::string;
using std::vector;

struct Vertex {
    int id;
    string information;
};

struct VertexNode {
    Vertex vertex;
    vector<int> neighbors;
};

#endif //VERTEX_DATA_H