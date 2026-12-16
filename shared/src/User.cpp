
#include "../include/User.h"

// Constructor: initializes user information
User::User(int id, string name, string pass, UserRole userRole)
{
    userId = id;
    username = name;
    password = pass;
    role = userRole;
}

// Returns user ID
int User::getUserId() const
{
    return userId;
}

// Returns username
string User::getUsername() const
{
    return username;
}

// Returns password
string User::getPassword() const
{
    return password;
}

// Returns user role
UserRole User::getRole() const
{
    return role;
}

// Displays user information
void User::displayUser() const
{
    cout << "\nUser ID: " << userId;
    cout << "\nUsername: " << username;

    cout << "\nRole: ";

    switch (role)
    {
        case UserRole::Admin:
            cout << "Admin";
            break;

        case UserRole::EmergencyCoordinator:
            cout << "Emergency Coordinator";
            break;

        case UserRole::Volunteer:
            cout << "Volunteer";
            break;

        case UserRole::ReliefOfficer:
            cout << "Relief Officer";
            break;
    }

    cout << endl;
}
