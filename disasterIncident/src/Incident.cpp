
#include "../include/Incident.h"

// Incident constructor
Incident::Incident(int id, string type, string loc,
                   string sev, string desc, string stat)
{
    incidentID = id;
    disasterType = type;
    location = loc;
    severity = sev;
    description = desc;
    status = stat;
}

// Getter functions
int Incident::getIncidentID() const
{
    return incidentID;
}

string Incident::getDisasterType() const
{
    return disasterType;
}

string Incident::getLocation() const
{
    return location;
}

string Incident::getSeverity() const
{
    return severity;
}

string Incident::getDescription() const
{
    return description;
}

string Incident::getStatus() const
{
    return status;
}

// Update incident information
void Incident::updateIncident(string type, string loc,
                              string sev, string desc,
                              string stat)
{
    disasterType = type;
    location = loc;
    severity = sev;
    description = desc;
    status = stat;
}

// Display incident information
void Incident::displayIncident() const
{
    cout << "\nIncident ID: " << incidentID;
    cout << "\nDisaster Type: " << disasterType;
    cout << "\nLocation: " << location;
    cout << "\nSeverity: " << severity;
    cout << "\nDescription: " << description;
    cout << "\nStatus: " << status << endl;
}

// Doubly Linked List node constructor
IncidentManagement::Node::Node(Incident incident)
    : data(incident), next(nullptr), prev(nullptr)
{
}

// Incident Management constructor
IncidentManagement::IncidentManagement()
{
    head = nullptr;
    tail = nullptr;
}

// Add new incident
void IncidentManagement::addIncident(Incident incident)
{
    // Prevent duplicate incident IDs
    if (searchIncident(incident.getIncidentID()) != nullptr)
    {
        cout << "\nIncident ID already exists!\n";
        return;
    }

    Node* newNode = new Node(incident);

    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    cout << "\nIncident added successfully!\n";
}

// Display incidents from head to tail
void IncidentManagement::displayForward() const
{
    if (head == nullptr)
    {
        cout << "\nNo incidents available.\n";
        return;
    }

    Node* current = head;

    cout << "\n===== INCIDENT LIST (FORWARD) =====\n";

    while (current != nullptr)
    {
        current->data.displayIncident();
        current = current->next;
    }
}

// Display incidents from tail to head
void IncidentManagement::displayBackward() const
{
    if (tail == nullptr)
    {
        cout << "\nNo incidents available.\n";
        return;
    }

    Node* current = tail;

    cout << "\n===== INCIDENT LIST (BACKWARD) =====\n";

    while (current != nullptr)
    {
        current->data.displayIncident();
        current = current->prev;
    }
}

// Search incident by ID
Incident* IncidentManagement::searchIncident(int id)
{
    Node* current = head;

    while (current != nullptr)
    {
        if (current->data.getIncidentID() == id)
        {
            return &(current->data);
        }

        current = current->next;
    }

    return nullptr;
}

// Update incident
bool IncidentManagement::updateIncident(
    int id, string type, string loc,
    string sev, string desc, string stat)
{
    Incident* incident = searchIncident(id);

    if (incident == nullptr)
    {
        cout << "\nIncident not found!\n";
        return false;
    }

    incident->updateIncident(type, loc, sev, desc, stat);

    cout << "\nIncident updated successfully!\n";

    return true;
}

// Delete incident
bool IncidentManagement::deleteIncident(int id)
{
    Node* current = head;

    while (current != nullptr)
    {
        if (current->data.getIncidentID() == id)
        {
            // If deleting the first node
            if (current == head)
            {
                head = current->next;
            }
            else
            {
                current->prev->next = current->next;
            }

            // If deleting the last node
            if (current == tail)
            {
                tail = current->prev;
            }
            else
            {
                current->next->prev = current->prev;
            }

            delete current;

            cout << "\nIncident deleted successfully!\n";

            return true;
        }

        current = current->next;
    }

    cout << "\nIncident not found!\n";

    return false;
}

// Destructor
IncidentManagement::~IncidentManagement()
{
    Node* current = head;

    while (current != nullptr)
    {
        Node* temp = current;
        current = current->next;

        delete temp;
    }

    head = nullptr;
    tail = nullptr;
}
