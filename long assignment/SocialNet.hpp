#ifndef SOCIALNET_HPP
#define SOCIALNET_HPP

#include "AVLTree.hpp"
#include <string>
#include <vector>
#include <list>
#include <unordered_map>

struct User {
    std::string username;   // username stored in lowercase
    AVLTree posts;          // user's posts
    std::list<User*> friends; // list of friends

    User(std::string name) : username(name) {}
};

class SocialNet {
private:
    std::unordered_map<std::string, User*> userMap;
    int globalTimestamp;

    // turns a string into lowercase so usernames aren't case-sensitive
    std::string standardizeString(std::string s);

public:
    SocialNet();
    ~SocialNet();
    // -- social network  -
    void addUser(std::string username);
    void addFriend(std::string user1, std::string user2);
    void listFriends(std::string username);
    void suggestFriends(std::string username, int N);
    void degreesOfSeparation(std::string user1, std::string user2);

    // - user content--
    void addPost(std::string username, std::string content);
    void outputPosts(std::string username, int N);
};

#endif
