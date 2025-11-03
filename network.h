#ifndef NETWORK_H
#define NETWORK_H

#include <string>
#include <vector>
#include <set>
#include "user.h"

class Network {
public:
    Network();

    // Pre: s1 and s2 are full names of existing users in the network.
    // Post: Creates an undirected friendship between users. Returns 0 if success, -1 if fail.
    int addConnection(std::string s1, std::string s2);

    // Pre: same as addConnection.
    // Post: Removes a friendship between users. Returns 0 if success, -1 otherwise.
    int deleteConnection(std::string s1, std::string s2);

    // Pre: name matches the full name of an existing user.
    // Post: Returns the user's id or -1 if not found.
    int getId(std::string name);

    // Pre: none
    // Post: Returns total number of users in the network.
    int numUsers() const;

    // Pre: fname points to a readable file path.
    // Post: Reads all users and friendships from file.
    void readUsers(const char* fname);

    // Pre: fname points to a writable file path.
    // Post: Writes all users and friendships to file.
    void writeUsers(const char* fname) const;

    // Pre: 'from' and 'to' are valid user IDs that exist in the network.
    // Post: Returns shortest path of user IDs from 'from' to 'to' (inclusive).
    //       Returns empty vector if no path exists.
    std::vector<int> shortestPath(int from, int to);

    // Pre: 'from' is a valid user ID. 'distance' >= 1.
    // Post: Finds a user exactly 'distance' edges away from 'from'.
    //       Returns shortest path, sets 'to' to that user's ID.
    //       If not found, returns empty vector and sets 'to' = -1.
    std::vector<int> distanceUser(int from, int& to, int distance);

    // Pre: 'who' is a valid user ID.
    // Post: Calculates mutual-friend scores for all other users.
    //       Returns vector of suggested friend IDs with the highest score.
    //       Sets 'score' to that mutual friend count.
    std::vector<int> suggestFriends(int who, int& score);

    // Pre: none
    // Post: Returns vector of groups, each a connected component of user IDs.
    std::vector<std::vector<int>> groups();

    // Pre: id is a valid user index.
    // Post: Returns a pointer to the User object with that ID.
    User* getUser(int id);

    // Pre: u is a valid User pointer.
    // Post: Adds the given user to the network.
    void addUser(User* u);

private:
    std::vector<User*> users_;
};

#endif
