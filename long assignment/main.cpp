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
