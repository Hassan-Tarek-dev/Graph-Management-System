#include "Vertex.h"
#include<iostream>
using namespace std;
Vertex::Vertex()
{
	state_name = "";
}

Vertex::Vertex(string sname)
{
	state_name = sname;
}

string Vertex::getState()
{
	return state_name;
}

void Vertex::setState(string sname)
{
	state_name = sname;
}

list<Edge> Vertex::getEdgeList()
{
	return edgeList;
}

void Vertex::addEdgeToEdgelist(string toVertexname, int distance)
{
	Edge e(toVertexname, distance);
	edgeList.push_back(e);
	cout << "Edge between " << state_name << " and " << toVertexname << " added Successfully" << endl;
}

void Vertex::printEdgeList()
{
	cout << "[";
	for (auto it = edgeList.begin(); it != edgeList.end(); it++) {
		cout << it->getDestinationVertex() << "(" << it->getWeight() << ") , ";
	}
	cout << "]";
	cout << endl;
}

void Vertex::updateVertexName(string sname)
{
	state_name = sname;
	cout << "Vertex Name Updated Successfully";
}
