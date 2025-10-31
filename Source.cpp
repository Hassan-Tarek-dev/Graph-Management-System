#include<iostream>
#include<fstream>
#include"Edge.h"
#include "Vertex.h"
#include "Graph.h"
using namespace std;


int main()
{
    Graph g,temp;
    Vertex v1;
    string sname;
    string name1, name2;
    int  w;
    int option1, option2, option3;
    bool check;
    do {
        cout << "      *****************************************************************************************************\n";
        cout << "************************************************** Main Menu ****************************************************\n";
        cout << "      *****************************************************************************************************\n";

        cout << "What operation do you want to perform? \n" <<
            "Select Option number. Enter 0 to exit.\n";
        cout << "1) new graph(delete the graph in memory)\n";
        cout << "2) Add (cities/edges) to the graph(from memory)\n";
        cout << "3) Display graph data\n";
        cout << "4) Update graph data\n";
        cout << "5) Check if 2 Vertices are Neigbors\n";
        cout << "6) Print All Neigbors of a Vertex\n";
        cout << "7) Print MST \n";
        cout << "0) Exit Program\n";
        cout << "*****************************************************************************************************************\n";
        g.GetData();
        cin >> option1;
        switch (option1) {
        case 0:

            g.clearDatafile();
            g.LoadData();
            break;

        case 1:
            g.clearData();
            
            do {
                cout << "\nEnter 1 to add vertex :-\n";
                cout << "Enter 2 to add edge :-\n";
                cout << "Enter 0 to return to the main menu :-\n";
                cin >> option2;
                switch (option2) {
                case 0:

                    break;

                case 1:
                    cout << "Add Vertex Operation :-\n";
                    cout << "Enter State Name :-";
                    cin >> sname;
                    v1.setState(sname);
                    g.addVertex(v1);

                    break;
                case 2:
                    cout << "Add Edge Operation -" << endl;
                    cout << "Enter name of Source Vertex(State): ";
                    cin >> name1;
                    cout << "Enter name of Destination Vertex(State): ";
                    cin >> name2;
                    cout << "Enter Weight of Edge: ";
                    cin >> w;
                    g.addEdge(name1, name2, w);
                    break;

                default:
                    cout << "Enter availiable Option number " << endl;
                }
            } while (option2 != 0);
            break;
        case 2:
            do {
                cout << "\nEnter 1 to add vertex :-\n";
                cout << "Enter 2 to add edge :-\n";
                cout << "Enter 0 to return to the main menu :-\n";
                cin >> option2;
                switch (option2) {
                case 0:

                    break;

                case 1:
                    cout << "Add Vertex Operation :-\n";
                    cout << "Enter State Name :-";
                    cin >> sname;
                    v1.setState(sname);
                    g.addVertex(v1);

                    break;
                case 2:
                    cout << "Add Edge Operation -" << endl;
                    cout << "Enter name of Source Vertex(State): ";
                    cin >> name1;
                    cout << "Enter name of Destination Vertex(State): ";
                    cin >> name2;
                    cout << "Enter Weight of Edge: ";
                    cin >> w;
                    g.addEdge(name1, name2, w);
                    break;

                default:
                    cout << "Enter availiable Option number " << endl;
                }
            } while (option2 != 0);
            break;

        case 3:
            cout << "\nPrint Graph Operation -" << endl;
            g.printGraph();
            break;


        case 4:
            do {
                cout << "\nEnter 1 to Update Vertex\n";
                cout << "Enter 2 to Delete Vertex\n";
                cout << "Enter 3 to Update Edge\n";
                cout << "Enter 4 to Delete Edge\n";
                cout << "Enter 0 to return to the main menu :-\n";
                cin >> option3;
                switch (option3) {
                case 0:

                    break;

                case 1:
                    cout << "Update Vertex Operation :-" << endl;
                    cout << "Enter State name of Vertex(State) to update :-";
                    cin >> name1;
                    cout << "Enter State Name :-";
                    cin >> sname;
                    g.updateVertex(name1, sname);

                    break;
                case 2:
                    cout << "Delete Vertex Operation -" << endl;
                    cout << "Enter name of Vertex(State) to Delete : ";
                    cin >> name1;
                    g.deleteVertex(name1);
                    cout << "Vertex Deleted Successfully" << endl;
                    break;

                case 3:
                    cout << "Update Edge Operation :-" << endl;
                    cout << "Enter name of Source Vertex(State):- ";
                    cin >> name1;
                    cout << "Enter name of Destination Vertex(State):- ";
                    cin >> name2;
                    cout << "Enter UPDATED Weight of Edge:- ";
                    cin >> w;
                    g.updateEdge(name1, name2, w);

                    break;
                case 4:
                    cout << "Delete Edge Operation :-" << endl;
                    cout << "Enter name of Source Vertex(State):- ";
                    cin >> name1;
                    cout << "Enter name of Destination Vertex(State):- ";
                    cin >> name2;
                    g.deleteEdge(name1, name2);

                    break;
                }


            } while (option3 != 0);
            break;

        case 5:
            cout << "Check if 2 Vertices are Neigbors -" << endl;
            cout << "Enter name of Source Vertex(State): ";
            cin >> name1;
            cout << "Enter name of Destination Vertex(State): ";
            cin >> name2;
            check = g.checkIfEdgeExist(name1, name2);
            if (check == true) {
                cout << "Vertices are Neigbors (Edge exist)\n";
            }
            else {
                cout << "Vertices are NOT Neigbors (Edge does NOT exist)\n";
            }

            break;

        case 6:
            g.getAllNeigbors();

            break;

        case 7:
            g.mst(g);
        default:
            cout << "Enter availiable Option number " << endl;
            cout << endl;

        }
    } while (option1 != 0);

    return 0;
}