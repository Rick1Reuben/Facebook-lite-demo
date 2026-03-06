#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>
#include <ctime>

// A simple structure to represent a Post
struct Post {
    int id;
    int userId;
    std::string content;
    int likes;
    time_t timestamp;

    Post(int _id, int _uId, std::string _content) 
        : id(_id), userId(_uId), content(_content), likes(0) {
        timestamp = std::time(nullptr); // Sets the current time
    }
};

// A simple structure to represent a User
struct User {
    int id;
    std::string username;
    std::vector<int> friends; // This is the "Adjacency List" part of the Graph

    User(int _id, std::string _name) : id(_id), username(_name) {}
};

#endif
