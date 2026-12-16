
#include "../include/UserManagement.h"

// Node constructor
UserManagement::Node::Node(User user)
    : data(user), next(nullptr)
{
}

// Hash Table constructor
UserManagement::UserManagement()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        table[i] = nullptr;
    }
}

// Hash function
int UserManagement::hashFunction(string username) const
{
    int hash = 0;

    for (char ch : username)
    {
        hash = (hash * 31 + ch) % TABLE_SIZE;
    }

    return hash;
}

// Register a new user
bool UserManagement::registerUser(
    int id, string username, string password, UserRole role)
{
    // Check duplicate username
    if (searchUser(username) != nullptr)
    {
        cout << "\nUsername already exists!\n";
        return false;
    }

    // Calculate hash index
    int index = hashFunction(username);

    // Create new user
    User newUser(id, username, password, role);

    // Insert node using separate chaining
    Node* newNode = new Node(newUser);

    newNode->next = table[index];
    table[index] = newNode;

    cout << "\nUser registered successfully!\n";

    return true;
}

// Search user by username
User* UserManagement::searchUser(string username)
{
    int index = hashFunction(username);

    Node* current = table[index];

    while (current != nullptr)
    {
        if (current->data.getUsername() == username)
        {
            return &(current->data);
        }

        current = current->next;
    }

    return nullptr;
}

// Login user
User* UserManagement::login(
    string username, string password)
{
    User* user = searchUser(username);

    if (user != nullptr &&
        user->getPassword() == password)
    {
        cout << "\nLogin successful!\n";
        cout << "Welcome, " << username << "!\n";

        return user;
    }

    cout << "\nInvalid username or password!\n";

    return nullptr;
}

// Display all registered users
void UserManagement::displayUsers() const
{
    cout << "\n===== REGISTERED USERS =====\n";

    bool found = false;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Node* current = table[i];

        while (current != nullptr)
        {
            current->data.displayUser();

            cout << "Hash Index: " << i << "\n";

            current = current->next;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No users registered yet.\n";
    }
}

// Destructor: release allocated memory
UserManagement::~UserManagement()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Node* current = table[i];

        while (current != nullptr)
        {
            Node* temp = current;
            current = current->next;

            delete temp;
        }
    }
}
