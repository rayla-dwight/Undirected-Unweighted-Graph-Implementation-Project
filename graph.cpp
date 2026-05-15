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

    edgeCount = 0;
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
    * @return (bool) vertexFound : true if the vertex with the passed id exists
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool vertexFound = false;

    if (findVertex(id) >= 0) {
        vertexFound = true;
    }

    return vertexFound;
}

bool Graph::hasEdge(int id1, int id2) const {
    /* *************************************************************************
    * This function determines whether the Graph has an edge between two vertices.
    *
    * @param (int) id1 : the id of the first vertex
    * @param (int) id2 : the id of the second vertex
    * @return (bool) edgeExists : true if there is an edge between the two vertices
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool edgeExists = isNeighbor(id1, id2) && isNeighbor(id2, id1);

    return edgeExists;
}

bool Graph::getVertexData(int id, string& data) const {
    /* *************************************************************************
    * This function returns the data of the specified vertex with the passed id.
    *
    * @param (int) id : the id of the vertex to locate
    * @param (string&) data : a reference variable used to store the vertex data
    * @return (bool) vertexDataExists : true if such a vertex exists and the data
    *                                   is passed successfully
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool vertexDataExists = false;
    int vertexIndex = findVertex(id);

    if (vertexIndex >= 0) {
        data = vertices[vertexIndex].vertex.data;
        vertexDataExists = true;
    }

    return vertexDataExists;
}

bool Graph::isEmpty() const {
    /* *************************************************************************
    * This function determines whether the Graph is empty.
    *
    * @param na : na
    * @return (bool) empty : true if the Graph is empty, false otherwise
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool empty = false;

    if (getVertexCount() == 0) {
        empty = true;
    }

    return empty;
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
    int vertexCount = vertices.size();

    return vertexCount;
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

    return edgeCount;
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
    bool connected = true;

    if (!isEmpty()) {
        vector<int> verticesVisited = breadthFirstTraversal(vertices[0].vertex.id);

        if (verticesVisited.size() != vertices.size()) {
            connected = false;
        }
    }

    return connected;
}

vector<int> Graph::breadthFirstTraversal(int startId) const {
    /* *************************************************************************
    * This function traverses the graph in breadth first fashion.
    *
    * @param (int) startId : the id of the vertex to begin traversal from
    * @return (vector<int>) breadthOrder : the vector of vertices in order of access
    * @exception na : na
    * @note na
    * ************************************************************************/
    vector<int> breadthOrder;

    if (containsVertex(startId)) {
        queue<int> verticesToVisit;
        verticesToVisit.push(startId);
        breadthOrder.push_back(startId);

        while (!verticesToVisit.empty()) {
            int currentId = verticesToVisit.front();
            verticesToVisit.pop();

            int currentIndex = findVertex(currentId);

            if (currentIndex >= 0) {
                for (int i = 0; i < vertices[currentIndex].neighbors.size(); i++) {
                    int neighborId = vertices[currentIndex].neighbors[i];
                    bool alreadyVisited = false;

                    for (int j = 0; j < breadthOrder.size() && !alreadyVisited; j++) {
                        if (breadthOrder[j] == neighborId) {
                            alreadyVisited = true;
                        }
                    }

                    if (!alreadyVisited) {
                        verticesToVisit.push(neighborId);
                        breadthOrder.push_back(neighborId);
                    }
                }
            }
        }
    }

    return breadthOrder;
}

vector<int> Graph::depthFirstTraversal(int startId) const {
    /* *************************************************************************
    * This function traverses the graph in depth first fashion.
    *
    * @param (int) startId : the id of the vertex to begin traversal from
    * @return (vector<int>) depthOrder : the vector of vertices in order of access
    * @exception na : na
    * @note na
    * ************************************************************************/
    vector<int> depthOrder;

    if (containsVertex(startId)) {
        depthFirstTraversalHelper(startId, depthOrder);
    }

    return depthOrder;
}

/***************
Setters/Mutators
***************/
bool Graph::addVertex(int id, const string& data) {
    /* *************************************************************************
    * This function adds a new vertex to the graph.
    *
    * @param (int) id : the id of the vertex to add
    * @param (string&) data : a reference to the data string of the vertex to add
    * @return (bool) success : true if the vertex is added successfully
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool success = false;

    if (!containsVertex(id) && !data.empty()) {
        Vertex newVertex;
        newVertex.id = id;
        newVertex.data = data;

        VertexNode newNode;
        newNode.vertex = newVertex;

        vertices.push_back(newNode);

        success = true;
    }

    return success;
}

bool Graph::addEdge(int id1, int id2) {
    /* *************************************************************************
    * This function adds an edge between two vertices.
    *
    * @param (int) id1 : the id of the first vertex
    * @param (int) id2 : the id of the second vertex
    * @return (bool) success : true if an edge was successfully added
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool success = false;
    int index1 = findVertex(id1);
    int index2 = findVertex(id2);

    if (id1 != id2 && index1 >= 0 && index2 >= 0 && !hasEdge(id1, id2)) {
        vertices[index1].neighbors.push_back(id2);
        vertices[index2].neighbors.push_back(id1);
        edgeCount++;
        success = true;
    }

    return success;
}

bool Graph::removeVertex(int id) {
    /* *************************************************************************
    * This function removes the vertex with the passed id from the graph.
    *
    * @param (int) id : the id of the vertex to remove
    * @return (bool) success : true if the vertex was successfully removed
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool success = false;
    int vertexIndex = findVertex(id);

    if (vertexIndex >=0) {
        int removedEdges = 0;
        removedEdges = vertices[vertexIndex].neighbors.size();

        for (int i = 0; i <vertices[vertexIndex].neighbors.size(); i++) {
            removeNeighbor(vertices[vertexIndex].neighbors[i], id);
        }

        vertices.erase(vertices.begin() + vertexIndex);
        edgeCount -= removedEdges;

        success = true;
    }

    return success;
}

bool Graph::removeEdge(int id1, int id2) {
    /* *************************************************************************
    * This function removes the edge between two specified vertices.
    *
    * @param (int) id1 : the id of the first vertex
    * @param (int) id2 : the id of the second vertex
    * @return (bool) success : true if the edge was successfully removed
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool success = false;

    if (id1 != id2 && hasEdge(id1, id2)) {
        removeNeighbor(id1, id2);
        removeNeighbor(id2, id1);

        edgeCount--;

        success = true;
    }

    return success;
}

bool Graph::setVertexData(int id, const string& data) {
    /* *************************************************************************
    * This function modifies the data attribute of a specified vertex.
    *
    * @param (int) id : the id of the vertex to modify
    * @param (string&) data : a reference to the data string to be assigned to the vertex
    * @return (bool) success : true if the vertex data was modified successfully
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool success = false;
    int vertexIndex = findVertex(id);

    if (vertexIndex >=0 && !data.empty()) {
        vertices[vertexIndex].vertex.data = data;
        success = true;
    }

    return success;
}

void Graph::clear() {
    /* *************************************************************************
    * This function clears all edges and vertices from the graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note na
    * ************************************************************************/
    vertices.clear();
    edgeCount = 0;
}

/************
Print Methods
************/
void Graph::printGraph() const {
    /* *************************************************************************
    * This function prints the graph.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note na
    * ************************************************************************/
    if (isEmpty()) {
        cout << "Graph is empty." << endl;
    } else {
        cout << "Graph:" << endl;

        for (int i = 0; i < vertices.size(); i++) {
            cout << "Vertex " << vertices[i].vertex.id;
            cout << " [" << vertices[i].vertex.data << "] -> ";

            if (vertices[i].neighbors.empty()) {
                cout << "none";
            } else {
                for (int j = 0; j < vertices[i].neighbors.size(); j++) {
                    cout << vertices[i].neighbors[j];

                    if (j < vertices[i].neighbors.size() - 1) {
                        cout << ", ";
                    }
                }
            }

            cout << endl;
        }
    }
}

/************************
Private Getters/Accessors
************************/
int Graph::findVertex(int id) const {
    /* *************************************************************************
    * This function finds a specified vertex in the graph.
    *
    * @param (int) id : the id of the vertex to find
    * @return (int) vertexIndex : the id of the vertex if found, otherwise -1
    * @exception na : na
    * @note na
    * ************************************************************************/
    int vertexIndex = -1;

    for (int i = 0; i < vertices.size() && vertexIndex == -1; i++) {
        if (vertices[i].vertex.id == id) {
            vertexIndex = i;
        }
    }

    return vertexIndex;
}

bool Graph::isNeighbor(int id1, int id2) const {
    /* *************************************************************************
    * This function determines if two specified vertices are neighbors.
    *
    * @param (int) id1 : the id of the first vertex
    * @param (int) id2 : the id of the second vertex
    * @return (bool) neighborFound : true if id2 is listed as a neighbor of id1
    * @exception na : na
    * @note na
    * ************************************************************************/
    bool neighborFound = false;
    int vertexIndex = findVertex(id1);

    if (vertexIndex >=0) {
        for (int i = 0; i < vertices[vertexIndex].neighbors.size() && !neighborFound; i++) {
            if (vertices[vertexIndex].neighbors[i] == id2) {
                neighborFound = true;
            }
        }
    }

    return neighborFound;
}

void Graph::depthFirstTraversalHelper(int startId, vector<int>& verticesVisited) const {
    /* *************************************************************************
    * This helper function assists in tracking which vertices have been visited
    * during depth first traversal.
    *
    * @param (int) startId : the id of the current vertex being visited
    * @param (vector<int>&) verticesVisited : a reference to an empty vector to add vertices
    *                                         in the order they are visited
    * @return na : na
    * @exception na : na
    * @note na
    * ************************************************************************/
    int vertexIndex = findVertex(startId);
    bool alreadyVisited = false;

    for (int i = 0; i < verticesVisited.size() && !alreadyVisited; i++) {
        if (verticesVisited[i] == startId) {
            alreadyVisited = true;
        }
    }

    if (vertexIndex >=0 && !alreadyVisited) {
        verticesVisited.push_back(startId);

        for (int i = 0; i < vertices[vertexIndex].neighbors.size(); i++) {
            int neighborId = vertices[vertexIndex].neighbors[i];
            alreadyVisited = false;

            for (int j = 0; j < verticesVisited.size() && !alreadyVisited; j++) {
                if (verticesVisited[j] == neighborId) {
                    alreadyVisited = true;
                }
            }

            if (!alreadyVisited) {
                depthFirstTraversalHelper(startId, verticesVisited);
            }
        }
    }
}

/***********************
Private Setters/Mutators
***********************/
void Graph::removeNeighbor(int id1, int id2) {
    /* *************************************************************************
    * This function removes id2 from id1's neighbor list
    *
    * @param (int) id1 : the id of the vertex whose neighbor list will be modified
    * @param (int) id2 : the id of the neighbor to be removed
    * @return na : na
    * @exception na : na
    * @note na
    * ************************************************************************/
    int vertexIndex =  findVertex(id1);

    if (vertexIndex >=0) {
        bool removed = false;
        for (int i = 0; i < vertices[vertexIndex].neighbors.size() && !removed; i++) {
            if (vertices[vertexIndex].neighbors[i] == id2) {
                vertices[vertexIndex].neighbors.erase(vertices[vertexIndex].neighbors.begin() + i);
                removed = true;
            }
        }
    }
}