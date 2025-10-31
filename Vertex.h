#pragma once
#include <iostream>
#include"Edge.h"
#include <vector>
#include <list>
#include <iterator>
#include <string>
using namespace std;
class Vertex
{
public:
    string state_name;
    list < Edge > edgeList;
    Vertex();
    Vertex(string sname);
    string getState();
    void setState(string sname);
    list < Edge > getEdgeList();
    void addEdgeToEdgelist(string toVertexname, int distance);
    void printEdgeList();
    void updateVertexName(string sname);
};
