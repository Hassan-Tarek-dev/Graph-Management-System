#pragma once
#include <string>
using namespace std;
class Edge
{
public:
    string DestinationVertexname;
    int distance;

    Edge();
    Edge(string destVname, int w);
    void setEdgeValues(string destVname, int w);
    void setWeight(int w);
    string getDestinationVertex();
    int getWeight();
};

