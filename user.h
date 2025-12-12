#ifndef USER_H
#define USER_H

#include <string>
#include <set>

class User {
private:
    int id_;
    std::string name_;
    int year_;
    int zip_;
    std::set<int> friends_;

public:
    User();                                  // Pre: None
                                             // Post: Creates a User with default values       

    User( int id, const std::string &name, int year, int zip, const std::set<int> &friends);        //Pre: Valid id, name, year, zip provided
                                                                                                    //Post: Initializes User with given parameters

    int getId() const;                      // Pre: User object exists
                                            // Post: Returns user id

    std::string getName()const;             // Pre: User object exists
                                            // Post: Returns user name

    int getYear() const;                    // Pre: User object exists
                                            // Post: Returns user birth year

    int getZip() const;                     // Pre: User object exists
                                            // Post: Returns user zip code

    std::set<int>& getFriends();            // Pre: User object exists
                                            // Post: Returns reference to user's friends set

    void addFriend(int id);                 // Pre: id not already in friends
                                            // Post: Adds id to friends

    void deleteFriend(int id);              // Pre: id exists in friends_
                                            // Post: Removes id from friends_

};
#endif