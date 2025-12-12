#include "user.h"

// Default constructor: initializes with placeholder values
User::User() : id_(0), name_("John Doe"), year_(1234), zip_(12345) {}

// Parameterized constructor: initializes all data members with given values
User:: User(int id, const std::string &name, int year, int zip, const std::set<int> &friends): id_(id), name_(name), year_(year), zip_(zip), friends_(friends) {}

// Return user's unique ID
int User:: getId() const {return id_;}

// Return user's full name
std::string User::getName() const {return name_;}

// Return user's birth year
int User::getYear() const {return year_;}

// Return user's ZIP code
int User::getZip() const {return zip_;}

// Return reference to user's set of friend IDs
std::set<int>& User::getFriends() { return friends_;}

// Add a friend ID to the user's friend list
void User::addFriend(int id) {
    friends_.insert(id);            // set ensures duplicates are ignored automatically
}

// Remove a friend ID from the user's friend list
void User::deleteFriend(int id) {
    friends_.erase(id);             // erase does nothing if id not found
}

