// TO DO: #include all the standard libraries and your own libraries here

// To DO: define the class Organizer with the necessary functions and data fields

// This is a function that allows you to compare two organizers based on their username and email address.  
// You may directly include it in your class definition. 
// You don't need to modify it but will have to put it inside your class. 
// Operator == overloading function prototype:
#ifndef ORGANIZER_H
#define ORGANIZER_H

#include <string>
#include "LinkedBagDS/LinkedBag.h"
#include "Event.h"

class Organizer {
private:
    std::string username;
    std::string email;
    std::string password;
    std::string bio;
    std::string profilePicture;
    LinkedBag<Event*> events;
public:
    Organizer();
    Organizer(const std::string& u, const std::string& e, const std::string& p, const std::string& b, const std::string& pic);
    ~Organizer();
    const std::string& getUsername() const;
    const std::string& getEmail() const;
    const std::string& getBio() const;
    const std::string& getProfilePicture() const;
    void setPassword(const std::string& p);
    void displayProfile() const;
    void addEvent(Event* e);
    int getEventsCount() const;
    void displayAllEvents() const;
    Event* getKthEvent(int k) const;
    bool modifyEventAt(int index, const std::string& newName, const std::string& newDesc);
    bool sellTicketsAt(int index);
    bool deleteEventAt(int index);
    bool operator==(const Organizer& otherOrganizer) const;
};

#endif
