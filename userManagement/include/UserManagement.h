
#ifndef USER_MANAGEMENT_H
#define USER_MANAGEMENT_H

#include "../../shared/include/User.h"
#include <string>
using namespace std;

class UserManagement
{
private:

    // Each node stores one user account
    struct Node
    {
        User data;
        Node* next;

        Node(User user);
    };

    // Hash table size
    static const int TABLE_SIZE = 10;

    // Array of linked-list pointers
    Node* table[TABLE_SIZE];

    // Generates hash index from username
    int hashFunction(string username) const;

public:

    // Constructor
    UserManagement();

    // Destructor
    ~UserManagement();

    // Register a new user
    bool registerUser(int id, string username,
                      string password, UserRole role);

    // Search and login user
    User* login(string username, string password);

    // Search user by username
    User* searchUser(string username);

    // Display all registered users
    void displayUsers() const;

};

#endif
