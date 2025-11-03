// user.cpp
#include "user.h"
#include <iostream>

User::User(){
	id_ = -1;
	name_ = "John Doe";
	year_ = 1934;
	zip_ = 89591;
	friends_.clear();

}

User::User(int id, std::string name, int year, int zip, std::set<int> friends){
	id_ = id;
	year_ = year;
	zip_ = zip;
	name_ = name;
	friends_ = friends;
}

int User::getId() const{
	return id_;
}

const std::string User::getName() const{
	return name_;
}

int User::getYear() const{
	return year_;
}
int User::getZip() const{
	return zip_;
}

const std::set<int>& User::getFriends() const{
	return friends_;
}

void User::addFriend(int id){
	friends_.insert(id);
}

void User::deleteFriend(int id){
	friends_.erase(id);
}

