
#ifndef INCIDENT_H
#define INCIDENT_H

#include <iostream>
#include <string>
using namespace std;

// Stores disaster incident information
class Incident
{
private:
    int incidentID;
    string disasterType;
    string location;
    string severity;
    string description;
    string status;

public:

    // Constructor
    Incident(int id, string type, string loc,
             string sev, string desc, string stat);

    // Getter functions
    int getIncidentID() const;
    string getDisasterType() const;
    string getLocation() const;
    string getSeverity() const;
    string getDescription() const;
    string getStatus() const;

    // Update incident information
    void updateIncident(string type, string loc,
                        string sev, string desc, string stat);

    // Display incident information
    void displayIncident() const;
};


// Doubly Linked List for incident management
class IncidentManagement
{
private:

    // Node structure
    struct Node
    {
        Incident data;
        Node* next;
        Node* prev;

        Node(Incident incident);
    };

    Node* head;
    Node* tail;

public:

    // Constructor
    IncidentManagement();

    // Destructor
    ~IncidentManagement();

    // Add new incident
    void addIncident(Incident incident);

    // Display incidents
    void displayForward() const;
    void displayBackward() const;

    // Search incident by ID
    Incident* searchIncident(int id);

    // Update incident
    bool updateIncident(int id, string type,
                        string loc, string sev,
                        string desc, string stat);

    // Delete incident
    bool deleteIncident(int id);
};

#endif
