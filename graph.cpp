//=================================================================
// CS 271 - Project 6
// Graph.cpp
// Fall 2025
// This is the implementation file for the Graph class
// TO-DO: Implement BFS, shortestPath, and asAdjMatrix methods
//=================================================================

#include <queue>
#include <climits>
#include <vector>
#include <tuple>
#include <map>
#include <string>
#include <sstream>
#include <stdexcept>
#include <list> // if adj is list
#include <iostream> // for debug prints
#include <queue>


//=================================================================
// Default constructor
// Creates an empty graph
// Parameters:  none
// Returns:     none
//=================================================================
template <class K, class D>
Graph<K,D>::Graph ( )
{
    numV = 0;
    numE = 0;
}

//=================================================================
// Constructor
// Creates a graph with given vertices and edges
// Parameters:  keys - vector of vertex keys
//              data - vector of vertex data
//              edges - vector of edges as tuples(vertex1, vertex2, weight)
// Returns:     none
//=================================================================
template <class K, class D>
Graph<K,D>::Graph ( vector<K> keys, vector<D> data, vector<tuple<K,K,int>> edges )
{
    numV = 0;
    numE = 0;
    for (int i = 0; i < keys.size(); i++)
        insertVertex(keys[i], data[i]);
    for (int j = 0; j < edges.size(); j++)
    {
        K v1 = get<0>(edges[j]);
        K v2 = get<1>(edges[j]);
        int w = get<2>(edges[j]);
        insertEdge(v1, v2, w);
    }
}

//=================================================================
// Destructor
// Destroys the graph
// Parameters:  none
// Returns:     none
//=================================================================
template <class K, class D>
Graph<K,D>::~Graph ( ) {}

//=================================================================
// isEdge
// Checks if there is an edge between two vertices
// Parameters:  v1 - key of the first vertex
//              v2 - key of the second vertex
// Returns:     true if edge exists in graph, false otherwise
//=================================================================
template <class K, class D>
bool Graph<K,D>::isEdge ( K v1, K v2 ) const{
    if (vertices.find(v1) == vertices.end() || vertices.find(v2) == vertices.end())
        throw invalid_argument("Error in isEdge: One or both vertices not found.");
    // get the adjacency list of v1
    const list<tuple<K, int>>& adj = vertices[v1].adj;
    // check if v2 is in the adjacency list
    for (const auto& edge : adj) {
        if (get<0>(edge) == v2)
            return true;
    }
    return false;
 }

//=================================================================
// getWeight
// Returns the weight of the edge between two vertices
// Parameters:  v1 - key of the first vertex
//              v2 - key of the second vertex
// Returns:     weight of the edge if it exists, INT_MAX otherwise
//=================================================================
template <class K, class D>
int Graph<K,D>::getWeight ( K v1, K v2 ) const {
    if (!isEdge(v1, v2))
        return INT_MAX;
    // get the adjacency list of v1
    const list<tuple<K, int>>& adj = vertices[v1].adj;
    for (const auto& edge : adj) {
        if (get<0>(edge) == v2) // first element in tuple is the adjacent vertex key
            return get<1>(edge); // second element is the weight
    }
    return INT_MAX;
}

//=================================================================
// insertEdge
// Inserts an edge between two vertices with a given weight
// Parameters:  v1 - key of the first vertex
//              v2 - key of the second vertex
//              w  - weight of the edge
// Returns:     none
//=================================================================
template <class K, class D>
void Graph<K,D>::insertEdge ( K v1, K v2, int w )
{
    if (vertices.find(v1) == vertices.end() || vertices.find(v2) == vertices.end())
        throw invalid_argument("Error in insertEdge: One or both vertices not found.");
        
    // if edge already exists, update weight
    for (auto& edge : vertices[v1].adj) {
        if (get<0>(edge) == v2) {
            edge = make_tuple(v2, w);
            return;
        }
    }
    // otherwise, add new edge to adjacency list
    vertices[v1].adj.push_back(make_tuple(v2, w));
    numE++;
}

//=================================================================
// insertVertex
// Inserts a vertex with a given key and data
// Parameters:  key  - key of the vertex
//              data - data associated with the vertex
// Returns:     none
//=================================================================
template <class K, class D>
void Graph<K,D>::insertVertex ( K key, D data )
{
    if (vertices.find(key) != vertices.end()){
        // vertex already exists, so just update data
        vertices[key].data = data;
    }
    else {
        VertexInfo<K,D> newVertex;
        newVertex.data = data;
        vertices[key] = newVertex;
        numV++;
    }
}

//=================================================================
// toString
// Represents the graph as a string, each line includes the 
//      adjacency list for a vertex
// Parameters:  none
// Returns:     string representation of the graph
//=================================================================
template <class K, class D>
string Graph<K,D>::toString ( ) const
{
    stringstream ss;
    for (const auto& pair : vertices) {
        ss << pair.first << ": ";
        for (const auto& edge : pair.second.adj) {
            ss << "(" << get<0>(edge) << ", weight: " << get<1>(edge) << ") ";
        }
        ss << endl;
    }
    return ss.str();
}

//=================================================================
// DFSVisit
// Helper function for Depth-First Search
// Parameters:  u - the current vertex
//              time - the current time counter
// Returns:     none
//=================================================================
template <class K, class D>
void Graph<K,D>::DFSVisit ( K u, int& time )
{
    time++;
    vertices[u].d_time = time;
    vertices[u].color = 'g';
    for (const auto& edge : vertices[u].adj) {
        K v = get<0>(edge);
        if (vertices[v].color == 'w') {
            vertices[v].pre = &u;
            DFSVisit(v, time);
        }
    }
    vertices[u].color = 'b';
    time++;
    vertices[u].f_time = time;
}

//=================================================================
// DFS
// Performs Depth-First Search on the graph
// Parameters:  none
// Returns:     none
//=================================================================
template <class K, class D>
void Graph<K,D>::DFS ( )
{
    // set all vertices to initial state (white, no predecessor)
    // in vertices map, .first is key, .second is VertexInfo
    for (auto& u : vertices) {
        u.second.color = 'w';
        u.second.pre = nullptr;
    }
    int time = 0; // initialize time counter
    // visit each vertex
    for (auto& u : vertices) {
        if (u.second.color == 'w') {
            DFSVisit(u.first, time);
        }
    }
}

//=================================================================
// topologicalSort
// Returns a string representing the topological sort of the graph
//  (keys in decreasing finishing time order)
//   Main idea: visit each vertex only after all dependencies are
//   complete (i.e., all vertices along path to it have been visited)
//   Requires graph to be a DAG (Directed Acyclic Graph)
// Parameters:  none
// Returns:     string representation of the topological sort
//=================================================================
template <class K, class D>
string Graph<K,D>::topologicalSort( )
{
    DFS();

    // get all the finishing times, store in a priority queue with respective keys
    // priority determined by finishing time (max has highest priority)
    priority_queue<pair<int, K>> finishTimes;
    for (const auto& pair : vertices) {
        finishTimes.push({pair.second.f_time, pair.first});
    }
    // build the result string
    // only include "->" between keys, no trailing arrow
    stringstream ss;
    while (!finishTimes.empty()) {
        ss << finishTimes.top().second;
        finishTimes.pop();
        if (!finishTimes.empty()) {
            ss << "->";
        }
    }
    return ss.str();
}
//=================================================================
// BFS
// Performs Breadth-First Search starting from the given source vertex
// Parameters:  source - the starting vertex for BFS
// Returns:     none
//=================================================================
template <class K, class D>
void Graph<K,D>::BFS ( K source )
{
    // TO-DO: Implement BFS algorithm
    for (auto& [key, vertex] : vertices) {
        vertex.color = 'w';     
        vertex.d = INT_MAX;        
        vertex.pre = nullptr;      
    }
    // Lets make a queue


    std::queue<K> myQueue; // This is a queue that holds vertexes
    myQueue.push(source);
    vertices[source].d = 0;
    vertices[source].pre = nullptr;
    vertices[source].color = 'g';
    cout << "What I got " << endl;
    cout << source << " -> ";
    while (!myQueue.empty()) {
        K poppedKey = myQueue.front();
        myQueue.pop();

        for (const auto& [currentKey, weight] : vertices[poppedKey].adj) { // This is how we loop through a list of tuples
            if (vertices[currentKey].color == 'w') {
                vertices[currentKey].color = 'g';
                vertices[currentKey].d = vertices[poppedKey].d + 1;
                vertices[currentKey].pre = &(vertices.find(poppedKey)->first);
                myQueue.push(currentKey);
                cout << currentKey << " -> ";
            }
        }
        vertices[poppedKey].color = 'b';
    } 
    cout << " " <<  endl;
    return;
}

//=================================================================
// shortestPath
// Finds the shortest path between two vertices using BFS results
// Parameters:  s - source vertex key
//              d - destination vertex key
// Returns:     string representation of the shortest path
//=================================================================
template <class K, class D>
string Graph<K,D>::shortestPath(K s, K d)
{
    // This means the poath is non
    if (vertices[d].pre == nullptr && d != s)
        return "The path is none.";

    // This is another base case that will make our int our string
    if (d == s)
        return to_string(s);  

    // Otherwise re will call recursively to it's predesesccor
    const K* predesesccor = vertices[d].pre;
    return shortestPath(s, *predesesccor) + "->" + to_string(d);
}


//=================================================================
// asAdjMatrix
// Returns the adjacency matrix representation of the graph
//   smallest key value corresponds to row/column 0, etc.
//   use weight value for edges, INT_MAX for no edge
// Parameters:  none
// Returns:     2D array (matrix) of edge weights
//=================================================================
template <class K, class D>
int** Graph<K,D>::asAdjMatrix ( ) const
{   
    K myList[numV];
    int za = 0;
    for (auto&[key, value] : vertices) {
        myList[za] = key;
        za = za + 1;
    }

    int** myMatrix;
    myMatrix = new int*[numV];
    for (int i = 0; i < numV; i++) {
        int* myRow = new int[numV];
        myMatrix[i] = myRow; // This is my row on the matrix.
        K myKey = myList[i];
        list<tuple<K,int>> myAdjList = vertices.at(myKey).adj;
        for (int j = 0; j < numV; j++) {
            // We are performing our if statements.  // This is my key we will compare our adjacent list to if is in.
            int newWeightWhoDis = INT_MAX;
            K innerKey = myList[j];
            for (const auto& [keyValue, weight] : myAdjList) {
                if (keyValue == innerKey) {
                    newWeightWhoDis = weight;
                }
            }
            myRow[j] = newWeightWhoDis;
        }  
        cout << " " << endl;
    }
    return myMatrix; // placeholder
    }

    

