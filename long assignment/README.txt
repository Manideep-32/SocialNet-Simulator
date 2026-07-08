COL106 - SocialNet Simulator
This project is a command-line simulator for a social network's backend services, built for the COL106 Data Structures course.
It implements a social network graph where users are vertices and friendships are edges. Each user has their own collection of posts, which are stored in an AVL Tree to ensure they are sorted by creation time and can be inserted/retrieved efficiently. The main network is managed using an Adjacency List representation (via a User struct) and an unordered_map for O(1) average-time user lookup.

Project Structure
main.cpp: Handles reading commands from stdin, parsing them, and calling the appropriate SocialNet functions.
SocialNet.hpp / SocialNet.cpp: Defines the User struct and the main SocialNet class, which manages the graph of users and all high-level operations (e.g., addFriend, suggestFriends).
AVLTree.hpp / AVLTree.cpp: Defines the AVLPostNode struct and the AVLTree class, a self-balancing binary search tree used to store posts for each user.
compile.sh: A shell script to compile the entire project.

How to Compile
A compile.sh script is provided to compile all source files.
Make the script executable (only needs to be done once):
chmod +x compile.sh
Run the script:
./compile.sh
This will create a single executable file named SocialNet.

How to Run
The program reads all commands from stdin. You can run it in two ways:

Interactive Mode
Run the executable and type commands one by one:
./SocialNet
ADD_USER Alice
ADD_USER Bob
ADD_FRIEND Alice Bob
(etc...)
(Press Ctrl+D to exit)

File-Based Mode (Recommended for Testing)
This is the best way to run a large number of test commands.
Create a file (e.g., input.txt) containing all your commands.
Use input/output redirection to run the program:
./SocialNet < input.txt > output.txt
< input.txt: Feeds the contents of input.txt into the program.
output.txt: Captures all program output and saves it to output.txt.

Command Reference
Note: Usernames and post content are not case-sensitive. All input is standardized to lowercase.

Social Network Operations
ADD_USER <username>
Adds a new user to the network.

ADD_FRIEND <username1> <username2>
Establishes a bidirectional friendship between two users.

LIST_FRIENDS <username>
Prints an alphabetically sorted list of the specified user's friends.

SUGGEST_FRIENDS <username> <N>
Recommends up to N new friends. Candidates are "friends of a friend" and are ranked first by mutual friend count (descending), then by username (ascending).

DEGREES_OF_SEPARATION <username1> <username2>
Calculates the shortest friendship path between two users using BFS. Outputs 0 if they are the same user, or -1 if no path exists.

User Content Operations
ADD_POST <username> <post_content>
Adds a new post to the user's profile. The content is the entire string after the username.

OUTPUT_POSTS <username> <N>
Outputs the N most recent posts by the user.
If N = -1, all posts are output.
If N is greater than the total post count, all posts are output.
