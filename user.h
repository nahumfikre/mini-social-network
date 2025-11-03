#ifndef USER_H
#define USER_H

#include <vector>
#include <set>
#include <string>

/* Pre:
Post: creates a User object with an associated id, name, year, zip, and set of friends' id's
*/
class User{
public:
	/* Pre:
Post: User with arbitrary values created
*/
	User();
	//pre: id, name, year, and zip is information stored in the private sector
	//post: initializes a User object with data for id,name,year,zip, and friends
	User(int id, std::string name, int year, int zip, std::set<int> friends);

	//pre: none
	//post: returns a user's id
	int getId() const;

	//pre: none
	//post: return's the users name in a first last name format
	const std::string getName() const;

	//pre: none
	//post: returns the users birth year
	int getYear() const;

	//pre: none
	//post: returns user's zip
	int getZip() const;

	//pre: none
	//post: returns a reference to set of friend ids
	const std::set<int>& getFriends() const;

	//pre: id is an alternate users id
	//post: takes the given id and adds to initial user's friend set if not already there
	void addFriend(int id);

	//pre: id is an alternate user's id
	//post: deletes givem id from initial user's friend set if there is a friendship
	void deleteFriend(int id);

private:
	int id_;
	std::string name_;
	int year_;
	int zip_;
	std::set<int> friends_;
};

#endif