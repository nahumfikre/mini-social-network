#include "network.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <queue>
#include <stack>
#include <algorithm>
using namespace std;

Network::Network() {
    users_.clear();
}

User* Network::getUser(int id) {
    for (int i = 0; i < users_.size(); i++) {
        if (users_[i]->getId() == id) {
            return users_[i];
        }
    }
    return nullptr;
}

void Network::addUser(User* u) {
    users_.push_back(u);
}

int Network::getId(string name) {
    for (int i = 0; i < users_.size(); i++) {
        if (users_[i]->getName() == name) {
            return users_[i]->getId();
        }
    }
    return -1;
}

int Network::addConnection(string s1, string s2) {
    int id1 = getId(s1);
    int id2 = getId(s2);
    if (id1 == -1 || id2 == -1) return -1;

    users_[id1]->addFriend(id2);
    users_[id2]->addFriend(id1);
    return 0;
}

int Network::deleteConnection(string s1, string s2) {
    int id1 = getId(s1);
    int id2 = getId(s2);
    if (id1 == -1 || id2 == -1) return -1;

    users_[id1]->deleteFriend(id2);
    users_[id2]->deleteFriend(id1);
    return 0;
}

void Network::readUsers(const char* fname) {
    ifstream fin(fname);
    if (!fin.is_open()) {
        cerr << "Error: file not found.\n";
        return;
    }

    int n;
    fin >> n;
    fin.ignore();

    for (int i = 0; i < n; i++) {
        int id, year, zip;
        string name;
        set<int> friends;

        fin >> id;
        fin.ignore();

        getline(fin, name);
        if (!name.empty() && name[0] == '\t') name.erase(0, 1);
        while (!name.empty() && (name.back() == '\r' || name.back() == ' ')) name.pop_back();

        fin >> year;
        fin >> zip;

        string line;
        getline(fin, line);
        getline(fin, line);

        istringstream iss(line);
        int f;
        while (iss >> f) friends.insert(f);

        User* u = new User(id, name, year, zip, friends);
        users_.push_back(u);
    }

    fin.close();
}

void Network::writeUsers(const char* fname) const {
    ofstream file(fname);
    if (!file.is_open()) {
        cout << "Error: could not open file for writing.\n";
        return;
    }

    file << users_.size() << endl;

    for (size_t i = 0; i < users_.size(); i++) {
        User* u = users_[i];
        file << u->getId() << endl;
        file << "\t" << u->getName() << endl;
        file << "\t" << u->getYear() << endl;
        file << "\t" << u->getZip() << endl;

        file << "\t";
        set<int> friends = u->getFriends();
        int count = 0;
        for (int f : friends) {
            file << f;
            if (++count < friends.size()) file << " ";
        }
        file << endl;
    }

    file.close();
    cout << "Successfully wrote " << users_.size()
         << " users to file: " << fname << endl;
}

int Network::numUsers() const {
    return users_.size();
}

vector<int> Network::shortestPath(int from, int to) {
    if (from < 0 || from >= users_.size() || to < 0 || to >= users_.size()) {
        cout << "Invalid user IDs.\n";
        return {};
    }

    vector<int> prev(users_.size(), -1);
    vector<bool> visited(users_.size(), false);
    queue<int> q;

    visited[from] = true;
    q.push(from);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        set<int> friends = users_[cur]->getFriends();
        for (int neighbor : friends) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                prev[neighbor] = cur;
                q.push(neighbor);
            }
        }
    }

    if (!visited[to]) return {};

    vector<int> path;
    int cur = to;
    while (cur != -1) {
        path.push_back(cur);
        cur = prev[cur];
    }

    reverse(path.begin(), path.end());
    return path;
}

vector<int> Network::distanceUser(int from, int& to, int distance) {
    if (from < 0 || from >= users_.size()) {
        cout << "Invalid user ID.\n";
        to = -1;
        return {};
    }

    vector<int> dist(users_.size(), -1);
    vector<int> prev(users_.size(), -1);
    queue<int> q;

    dist[from] = 0;
    q.push(from);

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        set<int> friends = users_[cur]->getFriends();
        for (int neighbor : friends) {
            if (dist[neighbor] == -1) {
                dist[neighbor] = dist[cur] + 1;
                prev[neighbor] = cur;
                q.push(neighbor);

                if (dist[neighbor] == distance) {
                    to = neighbor;
                    vector<int> path;
                    int curNode = neighbor;
                    while (curNode != -1) {
                        path.push_back(curNode);
                        curNode = prev[curNode];
                    }
                    reverse(path.begin(), path.end());
                    return path;
                }
            }
        }
    }

    to = -1;
    return {};
}

vector<int> Network::suggestFriends(int who, int& score) {
    if (who < 0 || who >= users_.size()) {
        cout << "Invalid user ID.\n";
        score = 0;
        return {};
    }

    vector<int> scores(users_.size(), 0);
    set<int> userFriends = users_[who]->getFriends();

    for (int friendId : userFriends) {
        set<int> friendsOfFriend = users_[friendId]->getFriends();
        for (int potential : friendsOfFriend) {
            if (potential != who && userFriends.count(potential) == 0) {
                scores[potential]++;
            }
        }
    }

    int maxScore = 0;
    for (int s : scores) {
        if (s > maxScore) maxScore = s;
    }

    vector<int> suggestions;
    if (maxScore == 0) {
        score = 0;
        return suggestions;
    }

    for (int i = 0; i < scores.size(); i++) {
        if (scores[i] == maxScore) {
            suggestions.push_back(i);
        }
    }

    score = maxScore;
    return suggestions;
}

vector<vector<int>> Network::groups() {
    vector<vector<int>> allGroups;
    vector<bool> visited(users_.size(), false);

    for (int i = 0; i < users_.size(); i++) {
        if (!visited[i]) {
            vector<int> group;
            stack<int> s;
            s.push(i);
            visited[i] = true;

            while (!s.empty()) {
                int cur = s.top();
                s.pop();
                group.push_back(cur);

                set<int> friends = users_[cur]->getFriends();
                for (int neighbor : friends) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        s.push(neighbor);
                    }
                }
            }
            sort(group.begin(), group.end());
            allGroups.push_back(group);
        }
    }

    return allGroups;
}

