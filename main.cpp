
#include "shared/include/User.h"
#include "userManagement/include/UserManagement.h"
#include "disasterIncident/include/Incident.h"
#include "constants/appConstants.h"

#include <iostream>
#include <string>
using namespace std;

// Input helper
string getInput(string message)
{
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

// Display available roles
void displayRoles()
{
    cout << "\n1. Admin";
    cout << "\n2. Emergency Coordinator";
    cout << "\n3. Volunteer";
    cout << "\n4. Relief Officer\n";
}

// Register a user through the application
void registerNewUser(UserManagement& users, int& nextID)
{
    string username = getInput("Enter username: ");
    string password = getInput("Enter password: ");

    displayRoles();

    string choice = getInput("Select role: ");
    int roleChoice = stoi(choice);

    UserRole role;

    switch (roleChoice)
    {
        case 1: role = UserRole::Admin; break;
        case 2: role = UserRole::EmergencyCoordinator; break;
        case 3: role = UserRole::Volunteer; break;
        case 4: role = UserRole::ReliefOfficer; break;

        default:
            cout << "\nInvalid role!\n";
            return;
    }

    users.registerUser(nextID++, username, password, role);
}

// Add a disaster incident
void addNewIncident(IncidentManagement& incidents)
{
    string idText = getInput("Enter Incident ID: ");
    int id = stoi(idText);

    string type = getInput("Enter Disaster Type: ");
    string location = getInput("Enter Location: ");
    string severity = getInput("Enter Severity: ");
    string description = getInput("Enter Description: ");
    string status = getInput("Enter Status: ");

    Incident incident(id, type, location,
                      severity, description, status);

    incidents.addIncident(incident);
}

// Update an existing incident
void updateExistingIncident(IncidentManagement& incidents)
{
    string idText = getInput("Enter Incident ID to update: ");
    int id = stoi(idText);

    string type = getInput("Enter New Disaster Type: ");
    string location = getInput("Enter New Location: ");
    string severity = getInput("Enter New Severity: ");
    string description = getInput("Enter New Description: ");
    string status = getInput("Enter New Status: ");

    incidents.updateIncident(id, type, location,
                             severity, description, status);
}

// Delete an incident
void deleteExistingIncident(IncidentManagement& incidents)
{
    string idText = getInput("Enter Incident ID to delete: ");
    int id = stoi(idText);

    incidents.deleteIncident(id);
}

// Incident Management Menu
void incidentMenu(UserRole role, IncidentManagement& incidents)
{
    int choice;

    do
    {
        cout << "\n===== DISASTER INCIDENT MANAGEMENT =====\n";

        cout << "1. Display Incidents\n";
        cout << "2. Search Incident\n";
        cout << "3. Display Incidents Backward\n";

        if (role == UserRole::Admin ||
            role == UserRole::EmergencyCoordinator)
        {
            cout << "4. Add Incident\n";
            cout << "5. Update Incident\n";
        }

        if (role == UserRole::Admin)
        {
            cout << "6. Delete Incident\n";
        }

        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1:
                incidents.displayForward();
                break;

            case 2:
            {
                int id;
                cout << "Enter Incident ID: ";
                cin >> id;
                cin.ignore();

                Incident* found = incidents.searchIncident(id);

                if (found != nullptr)
                    found->displayIncident();
                else
                    cout << "\nIncident not found!\n";

                break;
            }

            case 3:
                incidents.displayBackward();
                break;

            case 4:
                if (role == UserRole::Admin ||
                    role == UserRole::EmergencyCoordinator)
                {
                    addNewIncident(incidents);
                }
                else
                {
                    cout << "\nAccess denied!\n";
                }
                break;

            case 5:
                if (role == UserRole::Admin ||
                    role == UserRole::EmergencyCoordinator)
                {
                    updateExistingIncident(incidents);
                }
                else
                {
                    cout << "\nAccess denied!\n";
                }
                break;

            case 6:
                if (role == UserRole::Admin)
                {
                    deleteExistingIncident(incidents);
                }
                else
                {
                    cout << "\nAccess denied!\n";
                }
                break;

            case 0:
                cout << "\nReturning to main menu...\n";
                break;

            default:
                cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);
}

// Main application
int main()
{
    UserManagement users;
    IncidentManagement incidents;

    int nextUserID = NEXT_USER_ID;

    // Demo accounts for testing
    users.registerUser(FIRST_USER_ID, "admin", "admin123", UserRole::Admin);

    users.registerUser(FIRST_USER_ID + 1, "coordinator", "coord123",
                       UserRole::EmergencyCoordinator);

    users.registerUser(FIRST_USER_ID + 2, "volunteer", "vol123",
                       UserRole::Volunteer);

    users.registerUser(FIRST_USER_ID + 3, "officer", "off123",
                       UserRole::ReliefOfficer);

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << " DISASTER RELIEF & EMERGENCY SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Login\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1)
        {
            string username = getInput("Enter Username: ");
            string password = getInput("Enter Password: ");

            User* loggedInUser = users.login(username, password);

            if (loggedInUser != nullptr)
            {
                UserRole role = loggedInUser->getRole();

                int menuChoice;

                do
                {
                    cout << "\n===== MAIN MENU =====\n";

                    cout << "1. User Management\n";
                    cout << "2. Disaster Incident Management\n";
                    cout << "0. Logout\n";

                    cout << "Enter choice: ";
                    cin >> menuChoice;
                    cin.ignore();

                    switch (menuChoice)
                    {
                        case 1:
                            if (role == UserRole::Admin)
                            {
                                cout << "\n===== USER MANAGEMENT =====\n";
                                cout << "1. Register New User\n";
                                cout << "2. Display All Users\n";
                                cout << "Enter choice: ";

                                int userChoice;
                                cin >> userChoice;
                                cin.ignore();

                                if (userChoice == 1)
                                    registerNewUser(users, nextUserID);
                                else if (userChoice == 2)
                                    users.displayUsers();
                                else
                                    cout << "\nInvalid choice!\n";
                            }
                            else
                            {
                                cout << "\nAccess denied! Admin only.\n";
                            }
                            break;

                        case 2:
                            incidentMenu(role, incidents);
                            break;

                        case 0:
                            cout << "\nLogged out successfully!\n";
                            break;

                        default:
                            cout << "\nInvalid choice!\n";
                    }

                } while (menuChoice != 0);
            }
        }
        else if (choice != 0)
        {
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);

    cout << "\nThank you for using the system!\n";

    return 0;
}
