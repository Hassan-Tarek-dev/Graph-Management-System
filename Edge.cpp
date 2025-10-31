#include "Edge.h"

Edge::Edge()
{
	DestinationVertexname = "";
	distance = 0;
}

Edge::Edge(string destVname, int w)
{
	DestinationVertexname = destVname;
	distance = w;
}

void Edge::setEdgeValues(string destVname, int w)
{
	DestinationVertexname = destVname;
	distance = w;
}

void Edge::setWeight(int w)
{
	distance = w;
}

string Edge::getDestinationVertex()
{
	return DestinationVertexname;
}

int Edge::getWeight()
{
	return distance;
}
