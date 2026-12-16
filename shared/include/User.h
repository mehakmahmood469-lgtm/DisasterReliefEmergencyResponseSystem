
#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
using namespace std;

// Available user roles in the system
enum class UserRole
{
    Admin,
    EmergencyCoordinator,
    Volunteer,
    ReliefOfficer
};

// User class stores account information
class User
{
private:
    int userId;
    string username;
    string password;
    UserRole role;

public:
    // Constructor
    User(int id, string name, string pass, UserRole userRole);

    // Getter functions
    int getUserId() const;
    string getUsername() const;
    string getPassword() const;
    UserRole getRole() const;

    // Display user information
    void displayUser() const;
};

#endif
