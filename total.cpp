#ifndef AVLTREE_HPP
#define AVLTREE_HPP

#include <string>
#include <iostream>
struct AVLPostNode {
    std::string content;
    int timestamp;
    AVLPostNode* left;
    AVLPostNode* right;
    int height;
    AVLPostNode(std::string postContent, int ts)
        : content(postContent), timestamp(ts), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLPostNode* root;
    int getHeight(AVLPostNode* node);
    int getBalance(AVLPostNode* node);
    AVLPostNode* rightRotate(AVLPostNode* y);
    AVLPostNode* leftRotate(AVLPostNode* x);
    AVLPostNode* insertHelper(AVLPostNode* node, std::string content, int timestamp);
    void printRecentHelper(AVLPostNode* node, int& n);
    void clear(AVLPostNode* node);

public:
    AVLTree();
    ~AVLTree(); 
    void insert(std::string content, int timestamp);
    void outputPosts(int N);
};

#endif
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
#include "SocialNet.hpp"
#include <iostream>
#include <algorithm>
#include <cctype>    
#include <queue>     
#include <unordered_set>
#include <unordered_map>
#include <vector>

using namespace std;

SocialNet::SocialNet() : globalTimestamp(0) {}
SocialNet::~SocialNet() {
    for (auto const& pair : userMap) {
        delete pair.second; // 'pair.second' is the User* pointer
    }
}


std::string SocialNet::standardizeString(std::string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = std::tolower(static_cast<unsigned char>(s[i]));
    }
    return s;
}

// ---Social Network Operations ---

void SocialNet::addUser(string username) {
    string std_name = standardizeString(username);
    if (userMap.find(std_name) == userMap.end()) {
        User* newUser = new User(std_name); 
        userMap[std_name] = newUser;
        cout << "User " << std_name << " added." << endl;
    } else {
        cout << "Error: User " << std_name << " already exists." << endl;
    }
}

void SocialNet::addFriend(string user1, string user2) {
    string std_user1 = standardizeString(user1);
    string std_user2 = standardizeString(user2);

    if (userMap.find(std_user1) == userMap.end()) {
        cout << "Error: User " << std_user1 << " not found." << endl;
        return;
    }
    if (userMap.find(std_user2) == userMap.end()) {
        cout << "Error: User " << std_user2 << " not found." << endl;
        return;
    }
    
    if (std_user1 == std_user2) {
        cout << "Error: A user cannot be friends with themselves." << endl;
        return;
    }

    User* u1 = userMap[std_user1];
    User* u2 = userMap[std_user2];

    for (User* friendPtr : u1->friends) {
        if (friendPtr == u2) {
            cout << "Error: Users " << std_user1 << " and " << std_user2 << " are already friends." << endl;
            return;
        }
    }
    
    u1->friends.push_back(u2);
    u2->friends.push_back(u1);

    cout << "Friendship between " << std_user1 << " and " << std_user2 << " added." << endl;
}

void SocialNet::listFriends(string username) {
    string std_name = standardizeString(username);
    
    if (userMap.find(std_name) == userMap.end()) {
        cout << "Error: User " << std_name << " not found." << endl;
        return;
    }

    User* user = userMap[std_name];
    if (user->friends.empty()) {
        return; 
    }

    vector<string> friendNames;
    for (User* friendUser : user->friends) {
        friendNames.push_back(friendUser->username);
    }

    sort(friendNames.begin(), friendNames.end());

    for (const string& name : friendNames) {
        cout << name << endl;
    }
}

void SocialNet::suggestFriends(string username, int N) {
    if (N == 0) return;
    
    string std_name = standardizeString(username);
    if (userMap.find(std_name) == userMap.end()) {
        cout << "Error: User " << std_name << " not found." << endl;
        return;
    }

    User* u_self = userMap[std_name];

    unordered_set<User*> currentFriends(u_self->friends.begin(), u_self->friends.end());

    unordered_map<User*, int> candidates;

    for (User* friend_lvl1 : u_self->friends) {
        for (User* friend_lvl2 : friend_lvl1->friends) {
            if (friend_lvl2 == u_self) continue;
            if (currentFriends.find(friend_lvl2) != currentFriends.end()) continue;
            candidates[friend_lvl2]++;
        }
    }

    if (candidates.empty()) {
        return; 
    }

    vector<pair<User*, int>> sortedCandidates(candidates.begin(), candidates.end());

    // Sort vector with a custom comparator
    sort(sortedCandidates.begin(), sortedCandidates.end(), [](const pair<User*, int>& a, const pair<User*, int>& b) {
        // Primary sort: mutual friends descending
        if (a.second != b.second) {
            return a.second > b.second;
        }
        // Secondary sort (tie-breaker): username (string) ascending
        return a.first->username < b.first->username;
    });

    int count = 0;
    for (const auto& pair : sortedCandidates) {
        if (count >= N) break;
        cout << pair.first->username << endl;
        count++;
    }
}

void SocialNet::degreesOfSeparation(string user1, string user2) {
    string std_user1 = standardizeString(user1);
    string std_user2 = standardizeString(user2);

    if (userMap.find(std_user1) == userMap.end() || userMap.find(std_user2) == userMap.end()) {
        cout << -1 << endl;
        return;
    }
    
    User* startNode = userMap[std_user1];
    User* endNode = userMap[std_user2];

    if (startNode == endNode) {
        cout << 0 << endl;
        return;
    }

    queue<pair<User*, int>> q;
    unordered_set<User*> visited;

    q.push({startNode, 0});
    visited.insert(startNode);

    while (!q.empty()) {
        User* currentUser = q.front().first;
        int dist = q.front().second;
        q.pop();

        for (User* neighbor : currentUser->friends) {
            if (neighbor == endNode) {
                cout << dist + 1 << endl;
                return;
            }

            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push({neighbor, dist + 1});
            }
        }
    }
    cout << -1 << endl;
}


// ---User Content Operations ---

void SocialNet::addPost(string username, string content) {
    string std_name = standardizeString(username);
    
    if (userMap.find(std_name) != userMap.end()) {
        User* user = userMap[std_name];
        string std_content = standardizeString(content);
        user->posts.insert(std_content, globalTimestamp++);
    } else {
        cout << "Error: User " << std_name << " not found." << endl;
    }
}

void SocialNet::outputPosts(string username, int N) {
    string std_name = standardizeString(username);

    if (userMap.find(std_name) != userMap.end()) {
        User* user = userMap[std_name];
        user->posts.outputPosts(N);
    } else {
        cout << "Error: User " << std_name << " not found." << endl;
    }
}
#include "SocialNet.hpp"
#include <iostream>
#include <string>
#include <sstream> // To parse command line

using namespace std; 

string getRestOfLine(stringstream& ss) {
    string restOfLine;
    
    string firstPart;
    ss >> firstPart;
    
    string remaining;
    getline(ss, remaining);
    
    if (remaining.empty()) {
        return firstPart; 
    } else {
        if (!remaining.empty() && remaining[0] == ' ') {
            restOfLine = firstPart + remaining;
        } else {
            restOfLine = firstPart + " " + remaining;
        }
    }
    return restOfLine;
}


int main() {
    SocialNet network;
    string line;

    // Read commands from stdin until EOF
    while (getline(cin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string command;
        ss >> command;

        if (command == "ADD_USER") {
            string username;
            ss >> username;
            if (!username.empty()) {
                network.addUser(username);
            }
        } 
        else if (command == "ADD_FRIEND") {
            string user1, user2;
            ss >> user1 >> user2;
            if (!user1.empty() && !user2.empty()) {
                network.addFriend(user1, user2);
            }
        } 
        else if (command == "LIST_FRIENDS") {
            string username;
            ss >> username;
            if (!username.empty()) {
                network.listFriends(username);
            }
        } 
        else if (command == "SUGGEST_FRIENDS") {
            string username;
            int N;
            ss >> username >> N;
            if (!username.empty()) {
                network.suggestFriends(username, N);
            }
        } 
        else if (command == "DEGREES_OF_SEPARATION") {
            string user1, user2;
            ss >> user1 >> user2;
            if (!user1.empty() && !user2.empty()) {
                network.degreesOfSeparation(user1, user2);
            }
        } 
        else if (command == "ADD_POST") {
            string username;
            ss >> username;
            string content = getRestOfLine(ss);

            if (!username.empty() && !content.empty()) {
                network.addPost(username, content);
            }
        } 
        else if (command == "OUTPUT_POSTS") {
            string username;
            int N;
            ss >> username >> N;
            if (!username.empty()) {
                network.outputPosts(username, N);
            }
        } 
        else {
            cout << "Error: Unknown command." << endl;
        }
    }

    return 0;
}
