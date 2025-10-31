#include "Graph.h"
#include "Vertex.h"
#include <unordered_map>
#include <iostream>
#include <climits>

using namespace std;

void Graph::GetData()
{
    vertex.open("vertex.txt");
    string line;
    while (getline(vertex, line)) {
        istringstream iss(line);
        Vertex vertex;
        getline(iss, vertex.state_name, '|');

        string edgeData;
        while (getline(iss, edgeData, ',')) {
            istringstream edgeIss(edgeData);
            Edge edge;
            edgeIss >> edge.DestinationVertexname >> edge.distance;
            vertex.edgeList.push_back(edge);
        }

        vertices.push_back(vertex);
    }

    vertex.close();

}


void Graph::LoadData()
{
    vertex.open("vertex.txt");
    for (const auto& vertexe : vertices) {
        vertex << vertexe.state_name << "|";
        for (const auto& edge : vertexe.edgeList) {
            vertex << edge.DestinationVertexname << " " << edge.distance << ",";
        }
        vertex << endl;
    }
    vertex.close();
}

void Graph::clearData()
{
    vertex.open("vertex.txt", ios::out | ios::trunc);
    vertex << "";
    vertex.close();
    for (const auto& vertexe : vertices) {
        deleteVertex(vertexe.state_name);
    }

}
void Graph::clearDatafile()
{
    vertex.open("vertex.txt", ios::out | ios::trunc);
    vertex << "";
    vertex.close();
}


bool Graph::checkIfVertexExist(string vname)
{
    bool flag = false;
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices.at(i).state_name == vname) {
            return true;
        }
    }
    return flag;
}

void Graph::addVertex(Vertex newVertex)
{
    bool check = checkIfVertexExist(newVertex.state_name);
    if (check == true) {
        cout << "Vertex with this name already exist" << endl;
    }
    else {
        vertices.push_back(newVertex);
        cout << "New Vertex Added Successfully" << endl;
    }
}


Vertex Graph::getVertex(string vname)
{
    Vertex temp;
    for (int i = 0; i < vertices.size(); i++) {
        temp = vertices.at(i);
        if (temp.state_name == vname) {
            return temp;
        }
    }
    return temp;
}

bool Graph::checkIfEdgeExist(string fromVertex, string toVertex)
{
    Vertex v = getVertex(fromVertex);
    list < Edge > e;
    e = v.getEdgeList();
    bool flag = false;
    for (auto it = e.begin(); it != e.end(); it++) {
        if (it->getDestinationVertex() == toVertex) {
            flag = true;
            return flag;
            break;
        }

    }
    return flag;
}

void Graph::updateVertex(string oldVname, string vname)
{
    bool check = checkIfVertexExist(oldVname);
    if (check == true) {
        for (int i = 0; i < vertices.size(); i++) {
            if (vertices.at(i).state_name == oldVname) {
                vertices.at(i).setState(vname);
                break;
            }
        }
        cout << "Vertex(State) Updated Successfully " << endl;
    }
}

void Graph::addEdge(string fromVertex, string toVertex, int distance)
{
    bool check1 = checkIfVertexExist(fromVertex);
    bool check2 = checkIfVertexExist(toVertex);
    bool check3 = checkIfEdgeExist(fromVertex, toVertex);
    if ((check1 && check2 == true)) {

        if (check3 == true) {
            cout << "Edge between " << getVertex(fromVertex).getState() << "(" << fromVertex << ") and " << getVertex(toVertex).getState() << "(" << toVertex << ") Already Exist" << endl;
        }
        else if (fromVertex == toVertex) {
            cout << "\n**There is no distance between the city and itself**\n";
        }
        else {

            for (int i = 0; i < vertices.size(); i++) {

                if (vertices.at(i).state_name == fromVertex) {
                    Edge e(toVertex, distance);
                    vertices.at(i).edgeList.push_back(e);
                }
                else if (vertices.at(i).state_name == toVertex) {
                    Edge e(fromVertex, distance);
                    vertices.at(i).edgeList.push_back(e);
                }
            }

            cout << "Edge between " << fromVertex << " and " << toVertex << " added Successfully" << endl;
        }
    }
    else {
        cout << "Invalid Vertex name entered.";
    }
}

void Graph::updateEdge(string fromVertex, string toVertex, int newWeight)
{
    bool check = checkIfEdgeExist(fromVertex, toVertex);
    if (check == true) {
        for (int i = 0; i < vertices.size(); i++) {

            if (vertices.at(i).state_name == fromVertex) {
                for (auto it = vertices.at(i).edgeList.begin(); it != vertices.at(i).edgeList.end(); it++) {
                    if (it->getDestinationVertex() == toVertex) {
                        it->setWeight(newWeight);
                        break;
                    }

                }

            }
            else if (vertices.at(i).state_name == toVertex) {
                for (auto it = vertices.at(i).edgeList.begin(); it != vertices.at(i).edgeList.end(); it++) {
                    if (it->getDestinationVertex() == fromVertex) {
                        it->setWeight(newWeight);
                        break;
                    }

                }
            }
        }
        cout << "Edge Weight Updated Successfully " << endl;
    }
    else {
        cout << "Edge between " << getVertex(fromVertex).getState() << "(" << fromVertex << ") and " << getVertex(toVertex).getState() << "(" << toVertex << ") DOES NOT Exist" << endl;
    }
}

void Graph::deleteEdge(string fromVertex, string toVertex)
{
    bool check = checkIfEdgeExist(fromVertex, toVertex);
    if (check == true) {
        for (int i = 0; i < vertices.size(); i++) {
            if (vertices.at(i).state_name == fromVertex) {
                for (auto it = vertices.at(i).edgeList.begin(); it != vertices.at(i).edgeList.end(); it++) {
                    if (it->getDestinationVertex() == toVertex) {
                        vertices.at(i).edgeList.erase(it);
                        break;
                    }
                }
            }

            if (vertices.at(i).state_name == toVertex) {

                for (auto it = vertices.at(i).edgeList.begin(); it != vertices.at(i).edgeList.end(); it++) {
                    if (it->getDestinationVertex() == fromVertex) {
                        vertices.at(i).edgeList.erase(it);
                        break;
                    }
                }
            }
        }
        cout << "Edge Between " << fromVertex << " and " << toVertex << " Deleted Successfully." << endl;
    }
}

void Graph::deleteVertex(string vname)
{
    int vIndex = 0;
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices.at(i).state_name == vname) {
            vIndex = i;
        }
    }
    for (int i = 0; i < vertices.size(); i++) {
        for (auto it = vertices.at(i).edgeList.begin(); it != vertices.at(i).edgeList.end(); it++) {
            if (it->getDestinationVertex() == vname) {
                vertices.at(i).edgeList.erase(it);
                break;
            }
        }

    }
    vertices.erase(vertices.begin() + vIndex);
}

void Graph::getAllNeigbors()
{
    string vname;
    cout << "Print All Neigbors of a Vertex -" << endl;
    cout << "Enter name of Vertex(State) to fetch all Neigbors : ";
    cin >> vname;
    cout << getVertex(vname).getState() << " --> ";
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices.at(i).state_name == vname) {
            cout << "[";
            for (auto it = vertices.at(i).edgeList.begin(); it != vertices.at(i).edgeList.end(); it++) {
                cout << it->getDestinationVertex() << "(" << it->getWeight() << ") --> ";
            }
            cout << "]";

        }
    }


}

void Graph::printGraph()
{
    for (int i = 0; i < vertices.size(); i++) {
        Vertex temp;
        temp = vertices.at(i);
        cout << temp.getState();
        temp.printEdgeList();
        cout << endl;
    }
}
void Graph::mst(Graph& g)
{
    unordered_map <string, int>value;
    for (auto it = g.vertices.begin(); it != g.vertices.end(); ++it)
        value[it->state_name] = INT_MAX;
    unordered_map <string, bool>setMST;
    for (auto it = g.vertices.begin(); it != g.vertices.end(); ++it)
        setMST[it->state_name] = false;
    unordered_map <string, string>parent;
    for (auto it = g.vertices.begin(); it != g.vertices.end(); ++it)
        parent[it->state_name] = "none";
    parent[g.vertices.at(0).state_name] = "none";	//Start node has no parent
    value[g.vertices.at(0).state_name] = 0;	//start node has value=0 to get picked 1st
    for (int i = 0; i < g.vertices.size() - 1; i++)

    {
        Vertex v;
        string U = selectMinVertex(setMST, value);
        setMST[U] = true;	//Include new Vertex in MST

        for (int j = 0; j < g.vertices.size(); j++)
            if (g.vertices.at(j).state_name == U)
            {
                v = g.vertices.at(j);
                break;
            }

        for (auto it = v.edgeList.begin(); it != v.edgeList.end(); ++it) {

            if (setMST[it->DestinationVertexname] == false && it->distance < value[it->DestinationVertexname]) {

                value[it->DestinationVertexname] = it->distance;
                parent[it->DestinationVertexname] = U;

            }

        }

    }
    for (auto it = parent.begin(); it != parent.end(); ++it)
    {
   
        cout << "U->V: " << parent[it->first] << "->" << it->first << "  wt = " << value[it->first] << "\n";
    }
}

string Graph::selectMinVertex(unordered_map <string, bool>& setMST, unordered_map <string, int>& value)
{


    int minumum = INT_MAX;
    string vertix;
    for (auto it = value.begin(); it != value.end(); ++it) {


        if (setMST[it->first] == false && value[it->first] < minumum)
        {
            vertix = it->first;
            minumum = it->second;
        }

    }
    return vertix;

}
