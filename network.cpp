#include "network.h"
#include "user.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

Network::Network() { } //Default constructor

User* Network::getUser(int id) const{
    if (id >= 0 && id <users_.size()) {         // Checks if id is withing range
        return users_[id];
    }
    return nullptr;                            // Returns null if id is invalid
}

void Network:: addUser(User* user) {
    users_.push_back(user);                     // Stores user pointer in vector
}

int Network::addConnection(const std::string &s1, const std::string &s2) {
    int id1 = getId(s1);
    int id2 = getId(s2);
    if(id1 == -1 || id2 == -1) return -1;       // Checks if one or both users are not found

    // Adds each user to the other’s friend list
    users_[id1]->addFriend(id2);
    users_[id2]->addFriend(id1);
    return 0;
}

int Network::deleteConnection(const std::string &s1, const std::string &s2){
    int id1 = getId(s1);
    int id2 = getId(s2);
    if(id1 == -1 || id2 == -1) return -1;       // Checks if one or both users are not found

    // Removes each user from the other’s friend list
    users_[id1]->deleteFriend(id2);
    users_[id2]->deleteFriend(id1);
    return 0;
}

int Network::getId(const std::string &name) const{
    for (int i = 0; i < users_.size(); ++i) {       // search for user name match
        if (users_[i]->getName()==name) {
            return users_[i]->getId();        
        }
    }
    return -1;                                      // User not found
}

int Network::numUsers() const{
    return users_.size();                       // Returns the total number of users
}

void Network::readUsers(const char* fname) {
    std::ifstream infile(fname);
    int numUsers;
    infile >> numUsers;
    infile.ignore();                                // Ignores newline after number of users

    for (int i = 0; i < numUsers; i++){
        int id, year, zip;
        std::string name;
        std::set<int> friends;

        infile >> id;
        infile.ignore();                            // Skips newline before reading name line

        getline(infile, name);                      // Read line containing name
        name = name.substr(1);                      // Remove leading tab or space

        infile >> year >> zip;                      // Read birth year and ZIP
        infile.ignore();                            // Skip newline before friends list

        std::string myline;
        getline(infile, myline);                    // Read line with friend IDs
        std::stringstream ss(myline);
        int friendId;

        // Parse friend IDs from the line into a set
        while(ss >>friendId) {
            friends.insert(friendId);
        }

        // Dynamically create User and add to network
        User* user = new User (id, name, year, zip, friends);
        addUser(user);
    }
    infile.close();

}

void Network::writeUsers(const char* fname) {
    std::ofstream outfile(fname);
    outfile << numUsers() << "\n";                  // Write number of users first

    for(User* user : users_) {
        outfile << user->getId() << "\n";
        outfile << "\t" << user->getName() << "\n";
        outfile << "\t" << user->getYear() << "\n";
        outfile << "\t" << user->getZip() << "\n";

        const std::set<int>& friends = user->getFriends();

        // Write friend IDs separated by spaces
        for(int friendId:friends) {
            outfile << friendId << " ";
        }
        outfile << "\n";
    }
    outfile.close();
}

std::vector<int> Network::shortestPath(int from, int to) {
    int n = numUsers();
    std::queue<int> q;
    std::vector<bool>visited (n, 0);
    std::vector<int>prev (n, -1);
    std::vector<int>output;

    visited[from] = true;
    q.push(from);

    // BFS traversal to explore all reachable users
    while(q.size() > 0) {
        int cur = q.front();
        q.pop();
        User* user = getUser(cur);

        // Visit each unvisited friend and record their previous node
        for (auto neighbour : user->getFriends()) {
            if (!visited[neighbour]) {
                prev[neighbour] = cur;
                visited[neighbour] = true;
                q.push(neighbour); 
            }
        }
    }
    // If 'to' was never reached, return an empty path
    if (!visited[to]) return std::vector<int>();

    // Reconstruct path from 'to' back to 'from' using prev[]
    int cur = to;
    while (cur != -1 && cur != from ) {
        output.push_back(cur);
        cur = prev[cur];
    }
    output.push_back(from);
    reverse(output.begin(), output.end());
    return output;
}

std::vector<int> Network::distanceUser(int from, int& to, int distance) {
     for(int id =0; id <users_.size(); id++) {
        if(id != from) {        // Check if the given 'to' user index is valid
            std::vector<int> output = shortestPath(from, id);
            // Check if the number of edges matches desired distance
            if (output.size()-1 == distance){
                to = id;
                return output;
            }
        }
    }

    to = -1;
    return std::vector<int>(); // Return empty if 'to' user doesn't exist
}

std::vector<int> Network::suggestFriends(int who, int& score) {
    std::vector<int> suggestions;
    std::vector<std::set<int> > friendsOfFriends(numUsers());
    std::set<int> visited;                                            // To exclude the user and their direct friends

    User* currentUser = getUser(who);
    if (!currentUser) {
        score = 0;
        return std::vector<int>();                                     // Return empty if user not found
    }

    // Mark the user and their direct friends as visited
    visited.insert(who);
    for (int friendId : currentUser->getFriends()) {
        visited.insert(friendId);
    }

    // Populate potential friends' list with non-direct friends
    for (int friendId : currentUser->getFriends()) {
        User* friendUser = getUser(friendId);
        for (int potentialFriendId : friendUser->getFriends()) {
            if (visited.find(potentialFriendId) == visited.end()) {     // Ensure the friend user object is valid
                friendsOfFriends[friendId].insert(potentialFriendId);
            }
        }
    }

    // Determine the highest score of common friends
    score = 0;
    std::vector<int> potentialScores(numUsers(), 0);                    // Scores for each user
    for (int friendId : currentUser->getFriends()) {
        for (int potentialFriendId : friendsOfFriends[friendId]) {
            potentialScores[potentialFriendId]++;
            if (potentialScores[potentialFriendId] > score) {
                score = potentialScores[potentialFriendId];             // Update the highest score found
            }
        }
    }
    if (score == 0) return std::vector<int>();

    // Collect all users with the highest score
    for (int i = 0; i < potentialScores.size(); i++) {
        if (potentialScores[i] == score && visited.find(i) == visited.end()) {
            suggestions.push_back(i);
        }
    }

    return suggestions;
}

 std::vector<std::vector<int> > Network::groups() {
    std::vector<std::vector<int> > connected;
    int n = numUsers();
    std::vector<bool> visited(n, 0); // tracking visited users

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            std::vector<int> component; // storing the current connected component
            std::stack<int> s;
            s.push(i);

            while (s.size()>0) {
                int cur = s.top();
                s.pop();

                // If this user hasn't been visited, mark as visited
                if (!visited[cur]) {
                    visited[cur] = true;
                    component.push_back(cur); // Add user to the current component

                    // pushing all unvisited friends of the current user to stack
                    for (int friendId : users_[cur]->getFriends()) {
                        if (!visited[friendId]) {
                            s.push(friendId);
                        }
                    }
                }
            }

            // After DFS completes, add the connected component to the result
            connected.push_back(component);
        }
    }

    return connected; 
}

void Network::addPost(Post* post) {
    int profileId = post->getProfileId();
    while(posts_.size() <= profileId) {
        posts_.push_back(std::vector<Post*>());
    }
    
    // Calculate total number of posts across ALL profiles
    int totalPosts = 0;
    for (int i = 0; i < posts_.size(); i++) {
        totalPosts += posts_[i].size();
    }
    
    // Set messageId to the total count (global messageId)
    post->setMessageId(totalPosts);
    posts_[profileId].push_back(post);
}

std::vector<Post*> Network::getPosts(int id) {
    if (id < 0 || id >= posts_.size()) {
        return std::vector<Post*>();  // Return empty vector if invalid
    }
    return posts_[id];
}

std::string Network::postDisplayString(Post* post) {
    int authorId = post->getAuthorId();
    User* author = getUser(authorId);

    if (!author) {
        return "";
    }

    return author->getName() + " wrote: " + post->getMessage();
}


std::string Network::getPostsString(int profileId, int howMany) {
    // Check if profileId is valid
    if (profileId < 0 || profileId >= numUsers()) {
        return "";
    }
    
    // Check if this user has any posts
    if (profileId >= posts_.size() || posts_[profileId].empty()) {
        return "";
    }
    
    std::string result = "";
    std::vector<Post*>& userPosts = posts_[profileId];
    
    // Determine how many posts to display
    int numToDisplay = howMany;
    if (howMany > userPosts.size()) {
        numToDisplay = userPosts.size();
    }
    
    // Use a safer loop - start from the end and count down
    int startIndex = userPosts.size() - numToDisplay;
    
    for (int i = userPosts.size() - 1; i >= startIndex; i--) {
        result += postDisplayString(userPosts[i]);
        
        // Add two newlines between posts (but not after the last one)
        if (i > startIndex) {
            result += "\n\n";
        }
    }
    
    return result;
}

int Network::readPosts(const char* fname) {
    std::ifstream infile(fname);

    if (!infile.is_open()) {
        return -1;
    }

    int numPosts;
    infile >> numPosts;
    infile.ignore();

    for (int i = 0; i < numPosts; i++) {
        int messageId, profileId, authorId, likes;
        std::string message, line;

        infile >> line;
        infile.ignore();

        getline(infile, message);
        if (!message.empty() && message[0] == '\t') {
            message = message.substr(1);
        }

        infile >> profileId;
        infile.ignore();

        infile >> authorId;
        infile.ignore();

        infile >> likes;
        infile.ignore();

        getline(infile, line);

        Post* post;
        if (line.empty() || line == "\t") {
            post = new Post(profileId, authorId, message, likes);
        } else {
            std::string url = (line.length() > 1 && line[0] == '\t') ? line.substr(1) : line;
            post = new LinkPost(profileId, authorId, message, likes, url);
        }

        // Read reactions
        getline(infile, line);
        if (!line.empty() && line != "\t") {
            std::string reactionLine = (line.length() > 1 && line[0] == '\t') ? line.substr(1) : line;
            std::stringstream ss(reactionLine);
            int userId;
            std::string reactionType;
            while (ss >> userId >> reactionType) {
                post->addReaction(userId, reactionType);
            }
        }

        addPost(post);
    }

    infile.close();
    return 0;
}

int Network::writePosts(const char* fname) {
    std::ofstream outfile(fname);
    
    if (!outfile.is_open()) {
        return -1;  // Return -1 if file cannot be opened
    }
    
    // Collect all posts from all users into a single vector
    std::vector<Post*> allPosts;
    for (int i = 0; i < posts_.size(); i++) {
        for (int j = 0; j < posts_[i].size(); j++) {
            allPosts.push_back(posts_[i][j]);
        }
    }
    
    // Sort posts by messageId using STL sort
    // We need a comparison function for Post pointers
    std::sort(allPosts.begin(), allPosts.end(), 
              [](Post* a, Post* b) { return a->getMessageId() < b->getMessageId(); });
    
    // Write number of posts
    outfile << allPosts.size() << "\n";
    
    // Write each post
    for (Post* post : allPosts) {
        outfile << "messageId_" << post->getMessageId() << "\n";
        outfile << "\t" << post->getMessage() << "\n";
        outfile << "\t" << post->getProfileId() << "\n";
        outfile << "\t" << post->getAuthorId() << "\n";
        outfile << "\t" << post->getLikes() << "\n";

        // Write reactions
        std::vector<std::pair<int, std::string>> reactions = post->getReactions();
        if (!reactions.empty()) {
            outfile << "\t";
            for (const auto& reaction : reactions) {
                outfile << reaction.first << " " << reaction.second << " ";
            }
            outfile << "\n";
        } else {
            outfile << "\n";
        }

        // Check if it's a LinkPost by checking if URL is not empty
        if (post->getURL() != "") {
            outfile << "\t" << post->getURL() << "\n";
        } else {
            outfile << "\n";  // Empty line for regular Post
        }
    }
    
    outfile.close();
    return 0;
}






