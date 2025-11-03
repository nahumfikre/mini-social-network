#include <iostream>
#include <string>
#include "network.h"
#include "user.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./social_network <filename>" << endl;
        return 1;
    }

    Network network;
    network.readUsers(argv[1]);

    int option = 0;
    while (true) {
        cout << endl;
        cout << "1. Add a user" << endl;
        cout << "2. Add friend connection" << endl;
        cout << "3. Delete friend connection" << endl;
        cout << "4. Write to file" << endl;
        cout << "5. Exit" << endl;
        cout << "6. Find shortest path" << endl;
        cout << "7. Find user at given distance" << endl;
        cout << "8. Suggest friends" << endl;
        cout << "Enter an option: ";
        cin >> option;

        if (option == 1) {
            string first, last;
            int year, zip;
            cout << "Enter first name: ";
            cin >> first;
            cout << "Enter last name: ";
            cin >> last;
            cout << "Enter birth year: ";
            cin >> year;
            cout << "Enter ZIP code: ";
            cin >> zip;
            string name = first + " " + last;

            User* u = new User(network.numUsers(), name, year, zip, {});
            network.addUser(u);
            cout << "User added successfully." << endl;
        }
        else if (option == 2) {
            cin.ignore();
            string name1, name2;
            cout << "Enter first user name (First Last): ";
            getline(cin, name1);
            cout << "Enter second user name (First Last): ";
            getline(cin, name2);
            if (network.addConnection(name1, name2) == 0)
                cout << "Connection added successfully." << endl;
            else
                cout << "Error: one or both users not found." << endl;
        }
        else if (option == 3) {
            cin.ignore();
            string name1, name2;
            cout << "Enter first user name (First Last): ";
            getline(cin, name1);
            cout << "Enter second user name (First Last): ";
            getline(cin, name2);
            if (network.deleteConnection(name1, name2) == 0)
                cout << "Connection deleted successfully." << endl;
            else
                cout << "Error: one or both users not found." << endl;
        }
        else if (option == 4) {
            string outFile;
            cout << "Enter filename to write to: ";
            cin >> outFile;
            network.writeUsers(outFile.c_str());
            cout << "Network written to " << outFile << " successfully." << endl;
        }
        else if (option == 5) {
            cout << "Goodbye!" << endl;
            break;
        }
        else if (option == 6) {
            cin.ignore();
            string name1, name2;
            cout << "Enter first user name (First Last): ";
            getline(cin, name1);
            cout << "Enter second user name (First Last): ";
            getline(cin, name2);

            int id1 = network.getId(name1);
            int id2 = network.getId(name2);

            if (id1 == -1 || id2 == -1) {
                cout << "Error: one or both users not found." << endl;
            } else {
                vector<int> path = network.shortestPath(id1, id2);
                if (path.empty()) {
                    cout << "No path found between " << name1 << " and " << name2 << "." << endl;
                } else {
                    cout << "Shortest path:" << endl;
                    for (size_t i = 0; i < path.size(); i++) {
                        cout << network.getUser(path[i])->getName();
                        if (i < path.size() - 1) cout << " -> ";
                    }
                    cout << endl;
                }
            }
        }
        else if (option == 7) {
            cin.ignore();
            string name;
            int dist;
            cout << "Enter user name (First Last): ";
            getline(cin, name);
            cout << "Enter distance: ";
            cin >> dist;
            cin.ignore();

            int from = network.getId(name);
            int to;
            vector<int> path = network.distanceUser(from, to, dist);

            if (to == -1) {
                cout << "No user found at distance " << dist << "." << endl;
            } else {
                cout << "User at distance " << dist << ": " 
                     << network.getUser(to)->getName() << endl;
                cout << "Path: ";
                for (size_t i = 0; i < path.size(); i++) {
                    cout << network.getUser(path[i])->getName();
                    if (i < path.size() - 1) cout << " -> ";
                }
                cout << endl;
            }
        }
        else if (option == 8) {
            cin.ignore();
            string name;
            cout << "Enter user name (First Last): ";
            getline(cin, name);
            int id = network.getId(name);

            if (id == -1) {
                cout << "User not found." << endl;
            } else {
                int score = 0;
                vector<int> suggestions = network.suggestFriends(id, score);

                if (suggestions.empty()) {
                    cout << "No friend suggestions for " << name << "." << endl;
                } else {
                    cout << "Friend suggestions for " << name << ":" << endl;
                    for (int s : suggestions) {
                        cout << "  " << network.getUser(s)->getName()
                             << " (" << score << " mutual friends)" << endl;
                    }
                }
            }
        }
        else {
            cout << "Invalid option. Try again." << endl;
        }
    }

    return 0;
}
