#pragma once
#include "Vertex.h"
#include <vector>
#include <fstream>
#include <sstream>
#include<unordered_map>
class Graph
{
	vector < Vertex > vertices;
	fstream vertex;
public:
	void GetData();
	void LoadData();
	void clearData();
	void clearDatafile();
	bool checkIfVertexExist(string vname);
	void addVertex(Vertex newVertex);
	Vertex getVertex(string vname);
	bool checkIfEdgeExist(string fromVertex, string toVertex);
	void updateVertex(string oldVname, string vname);
	void addEdge(string fromVertex, string toVertex, int distance);
	void updateEdge(string fromVertex, string toVertex, int newWeight);
	void deleteEdge(string fromVertex, string toVertex);
	void deleteVertex(string vname);
	void getAllNeigbors();
	void printGraph();
	void mst(Graph& g);
	string selectMinVertex(unordered_map <string, bool>& setMST, unordered_map<string, int>& value);
};

