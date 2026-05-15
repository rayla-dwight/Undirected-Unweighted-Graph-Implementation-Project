/*********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Final Project - Graphs
* Purpose: This is a class file which contains all the methods necessary
* to create, access, mutate, and destroy Graph ADT objects.
*********************************************************/

#include "graph.h"

/************************
Constructor/Destructor
************************/
Graph::Graph() {
    /****************************************************************
    Constructor for Graph. It accepts no parameters.

    @param na : na
    @return na : na
    @exception na : na
    @note When the constructor completes, the object is fully
    ready for use. No further set-up needed.
    ****************************************************************/

}

Graph::~Graph() {
    /****************************************************************
    Destructor for Graph. It calls the clear() function to empty the
    Graph and deallocate memory.

    @param na : na
    @return na : na
    @exception na : na
    @note na
    *****************************************************************/

    clear();
}

/****************
Getters/Accessors
****************/
bool Graph::containsVertex(int id) const {
    /* *************************************************************************
    * This function determines whether the Graph contains a specific vertex.
    *
    * @param (int) id : the id of the vertex to find
    * @return (bool) : true if the vertex with the passed id exists
    * @exception na : na
    * @note na
    * ************************************************************************/

    return false;
}

bool Graph::hasEdge(int id1, int id2) const {
    /* *************************************************************************
    * This function determines whether the Graph has an edge between two vertices
    *
    * @param (int) id1 : the id of the first vertex
    * @param (int) id2 : the id of the second vertex
    * @return (bool) : true if there is an edge between the two vertices
    * @exception na : na
    * @note na
    * ************************************************************************/

    return false;
}

bool Graph::getVertexData(int id, string& data) const {
    /* *************************************************************************
    * This function returns the data of the specified vertex with the passed id.
    *
    * @param (int) id : the id of the vertex to locate
    * @param (string&) data : the address of an empty string to pass the vertex data to
    * @return (bool) : true if such a vertex exists and the data is passed successfully
    * @exception na : na
    * @note na
    * ************************************************************************/

    return false;
}

bool Graph::isEmpty() const {
    /* *************************************************************************
    * This function determines whether the Graph is empty.
    *
    * @param na : na
    * @return (bool) : true if the Graph is empty, false otherwise
    * @exception na : na
    * @note na
    * ************************************************************************/

    return true;
}

int Graph::getVertexCount() const {
    /* *************************************************************************
    * This function returns the number of vertices currently in the graph.
    *
    * @param na : na
    * @return (int) vertexCount : the number of vertices in the graph
    * @exception na : na
    * @note na
    * ************************************************************************/

    return 0;
}

int Graph::getEdgeCount() const {
    /* *************************************************************************
    * This function returns the number of edges currently in the graph.
    *
    * @param na : na
    * @return (int) edgeCount : the number of edges in the graph
    * @exception na : na
    * @note na
    * ************************************************************************/

    return 0;
}

bool Graph::isConnected() const {
    /* *************************************************************************
    * This function determines whether the graph is connected or disconnected.
    *
    * @param na : na
    * @return (bool) connected: true if all vertices are connected
    * @exception na : na
    * @note na
    * ************************************************************************/

    return true;
}

vector<int> breadthFirstTraversal(int startId) const {
    /* *************************************************************************
    * This function traverses the graph in breadth first fashion.
    *
    * @param (int) startId : the id of the vector to begin traversal from
    * @return (vector<int>) breadthOrder : the vector of vertices in order of access
    * @exception na : na
    * @note na
    * ************************************************************************/

    return vector<int>();
}

vector<int> depthFirstTraversal(int startId) const {
    /* *************************************************************************
    * This function traverses the graph in depth first fashion.
    *
    * @param (int) startID : the id of the vector to start traversal from
    * @return (vector<int>) depthOrder : the vector of vertices in order of access
    * @exception na : na
    * @note na
    * ************************************************************************/

    return vector<int>();
}

/***************
Setters/Mutators
***************/


/************
Print Methods
************/


/************************
Private Getters/Accessors
************************/


/***********************
Private Setters/Mutators
***********************/