#ifndef NETWORK_H
#define NETWORK_H

#include "user.h"
#include "post.h"
#include <vector>
#include <string>

class Network{
    private:
    std::vector<User*> users_;
    std::vector<std::vector<Post*>> posts_;

    public:
    Network();                                                          // Pre: None
                                                                        // Post: Creates an empty network


    User* getUser(int id) const;                                        // Pre: id is within valid range 
                                                                        // Post: Returns pointer to User with given id


    void addUser(User* user);                                           // Pre: user is a valid non-null pointer
                                                                        // Post: Adds user to users_ list


    int addConnection(const std::string &s1, const std::string &s2);    // Pre: Both s1 and s2 exist as valid user names
                                                                        // Post: Adds each user to the other's friends set


    int deleteConnection(const std::string &s1, const std::string &s2); // Pre: Both s1 and s2 exist as valid user names
                                                                        // Post: Removes each user from the other's friends set


    int getId(const std::string &name) const;                           // Pre: name corresponds to an existing user
                                                                        // Post: Returns user’s id if found, -1 otherwise


    int numUsers() const;                                               // Pre: None
                                                                        // Post: Returns total number of users in the network


    void readUsers(const char* fname);                                  // Pre: fname points to a valid readable file
                                                                        // Post: Populates users_ with data read from file


    void writeUsers(const char* fname);                                 // Pre: fname points to a valid writeable file
                                                                        // Post: Writes all user data from users_ to file

    std::vector<int> shortestPath(int from, int to);                    // Pre: 'from' and 'to' are valid user IDs within range
                                                                        // Post: Returns a vector of user IDs forming the shortest path from 'from' to 'to'. returns empty if no path exists.

    std::vector<int> distanceUser(int from, int& to, int distance);     // Pre: 'from' is a valid user ID; 'distance' >= 0
                                                                        // Post: Sets 'to' to a user exactly 'distance' steps away from 'from'. returns the shortest path if found, otherwise sets 'to' = -1 and returns empty

    std::vector<int> suggestFriends(int who, int& score);               // Pre: 'who' is a valid user ID within range
                                                                        // Post: Sets 'score' to the highest mutual friend count. returns a list of suggested user IDs with that score or empty if none found

    std::vector<std::vector<int> > groups();                            // Pre: Network contains one or more users
                                                                        // Post: Returns a vector of connected components, each containing user IDs in the same group.

    void addPost(Post* post);                                           // Pre: post is a valid non-null pointer
                                                                        // Post: Assigns a unique global messageId to the post and adds it to posts_[profileId]

    std::vector<Post*> getPosts(int id);                                // Pre: id is a valid user ID
                                                                        // Post: Returns vector of Post pointers for user with given id, returns empty vector if id is invalid or user has no posts

    std::string postDisplayString(Post* post);                          // Pre: post is a valid non-null pointer with valid authorId
                                                                        // Post: Returns formatted string "[author name] wrote: [post.toString()]", returns empty string if author not found

    std::string getPostsString(int profileId, int howMany);             // Pre: profileId is a valid user ID, howMany >= 0
                                                                        // Post: Returns string containing the most recent howMany posts for user profileId, with posts separated by two newlines, returns empty string if user has no posts or invalid profileId

    int readPosts(const char* fname);                                   // Pre: fname points to a valid readable file with proper post format
                                                                        // Post: Reads posts from file and adds them to the network, returns 0 on success, -1 if file cannot be opened

    int writePosts(const char* fname);                                  // Pre: fname points to a valid writeable file path
                                                                        // Post: Writes all posts from all users to file sorted by messageId, returns 0 on success, -1 if file cannot be opened

};

#endif
