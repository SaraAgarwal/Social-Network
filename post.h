#ifndef POST_H
#define POST_H

#include <vector>
#include <string>

class Post {
    private:
        int messageId_;
        int profileId_;
        int authorId_;
        std::string message_;
        int likes_;
        std::vector<std::pair<int, std::string>> reactions_;


    public:
        Post();                                                         // Pre: None
                                                                        // Post: Creates a Post with messageId = -1, other fields set to default values

        Post(int profileId, int authorId, std::string message, int likes);  
                                                                        // Pre: Valid profileId, authorId, message, and likes provided
                                                                        // Post: Creates a Post with messageId = -1 and given parameters

        int getMessageId() const;                                       // Pre: Post object exists
                                                                        // Post: Returns the messageId of the post

        void setMessageId(int id);                                      // Pre: Valid id provided
                                                                        // Post: Sets the messageId to the given id

        int getProfileId() const;                                       // Pre: Post object exists
                                                                        // Post: Returns the profileId of the post

        int getAuthorId() const;                                        // Pre: Post object exists
                                                                        // Post: Returns the authorId of the post

        std::string getMessage() const;                                 // Pre: Post object exists
                                                                        // Post: Returns the message content of the post

        int getLikes() const;                                           // Pre: Post object exists
                                                                        // Post: Returns the number of likes on the post

        virtual std::string getURL() const;                             // Pre: Post object exists
                                                                        // Post: Returns empty string for Post, URL string for LinkPost

        virtual std::string toString() const;                           // Pre: Post object exists
                                                                        // Post: Returns formatted string "[message] ([likes] likes)"
        void addReaction(int userId, std::string type);
        void removeReaction(int userId);
        int countReactionType(std::string type) const;
        std::vector<std::pair<int, std::string>> getReactions() const;
        bool hasUserReacted(int userId, std::string& outType) const;
};

class LinkPost: public Post {
    private:
        std::string url_;

    public:
        LinkPost();                                                     // Pre: None
                                                                        // Post: Creates a LinkPost with messageId = -1, empty URL, other fields set to default values

        LinkPost(int profileId, int authorId, std::string message, int likes, std::string url);
                                                                        // Pre: Valid profileId, authorId, message, likes, and url provided
                                                                        // Post: Creates a LinkPost with messageId = -1, given parameters, and url

        std::string getURL() const override;                            // Pre: LinkPost object exists
                                                                        // Post: Returns the URL associated with the LinkPost

        std::string toString() const override;                          // Pre: LinkPost object exists
                                                                        // Post: Returns formatted string "[message] (url: [url]) ([likes] likes)"
};

#endif
