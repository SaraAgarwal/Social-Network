#include "post.h"

Post::Post() {
    messageId_ = -1;
    profileId_ = 0;
    authorId_ = 0;
    message_ = "";
    likes_ = 0;
}

Post::Post(int profileId, int authorId, std::string message, int likes) {
    messageId_ = -1;
    profileId_ = profileId;
    authorId_ = authorId;
    message_ = message;
    likes_ = likes;
}

int Post::getMessageId() const {
    return messageId_;
}

void Post::setMessageId( int id) {
    messageId_ = id;
}

int Post::getProfileId() const{
    return profileId_;
}

int Post::getAuthorId() const{
    return authorId_;
}

std::string Post::getMessage() const {
    return message_;
}

int Post::getLikes() const{
    return likes_;
}

std::string Post::getURL() const{
    return "";
}

std::string Post::toString() const{
    return message_ + " (" + std::to_string(likes_) + " likes)"; 
}


LinkPost::LinkPost() :Post() {
    url_ = "";
}

LinkPost::LinkPost(int profileId, int authorId, std::string message, int likes, std::string url) : Post(profileId, authorId, message, likes) {
    url_ = url;
}

std::string LinkPost::getURL() const {
    return url_;
}

std::string LinkPost::toString() const {
    return getMessage() + " (url: " + url_ + ") (" + std::to_string(getLikes()) + " likes)"; 
}


void Post::addReaction(int userId, std::string type) {
    // Check if user already reacted
    for (auto it = reactions_.begin(); it != reactions_.end(); ++it) {
        if (it->first == userId) {
            if (it->second == type) {
                // Same reaction - remove it (toggle off)
                reactions_.erase(it);
                return;
            } else {
                // Different reaction - update it
                it->second = type;
                return;
            }
        }
    }
    // User hasn't reacted yet - add new reaction
    reactions_.push_back(std::make_pair(userId, type));
}

void Post::removeReaction(int userId) {
    for (auto it = reactions_.begin(); it != reactions_.end(); ++it) {
        if (it->first == userId) {
            reactions_.erase(it);
            return;
        }
    }
}

int Post::countReactionType(std::string type) const {
    int count = 0;
    for (const auto& reaction : reactions_) {
        if (reaction.second == type) {
            count++;
        }
    }
    return count;
}

std::vector<std::pair<int, std::string>> Post::getReactions() const {
    return reactions_;
}

bool Post::hasUserReacted(int userId, std::string& outType) const {
    for (const auto& reaction : reactions_) {
        if (reaction.first == userId) {
            outType = reaction.second;
            return true;
        }
    }
    return false;
}








