// TO DO: #include all the standard libraries and your own libraries here

// To DO: define the class Event with the necessary functions' prototypes and data fields

// This is a function that allows you to compare two events based on their name. 
// You may directly include it in your class definition. 
// You don't need to modify it but will have to put it inside your class. 
// Operator overloading function prototype:
#ifndef EVENT_H
#define EVENT_H

#include <string>

class Event {
protected:
    std::string name;
    std::string description;
    int rating;
    int ticketsSold;
public:
    Event();
    Event(const std::string& n, const std::string& d, int r);
    virtual ~Event();
    const std::string& getName() const;
    const std::string& getDescription() const;
    int getRating() const;
    int getTicketsSold() const;
    void setName(const std::string& n);
    void setDescription(const std::string& d);
    void setRating(int r);
    virtual void display() const;
    virtual void sell();
    bool operator==(const Event& otherEvent) const;
};

class VirtualEvent : public Event {
private:
    std::string streamLink;
    std::string audience;
public:
    VirtualEvent();
    VirtualEvent(const std::string& n, const std::string& d, int r, const std::string& link, const std::string& aud);
    void setStreamLink(const std::string& s);
    void setAudience(const std::string& a);
    const std::string& getStreamLink() const;
    const std::string& getAudience() const;
    void display() const override;
    void sell() override;
};

class VenueEvent : public Event {
private:
    std::string venue;
    std::string dateTime;
    int capacity;
public:
    VenueEvent();
    VenueEvent(const std::string& n, const std::string& d, int r, const std::string& v, const std::string& dt, int cap);
    void setVenue(const std::string& v);
    void setDateTime(const std::string& dt);
    void setCapacity(int c);
    const std::string& getVenue() const;
    const std::string& getDateTime() const;
    int getCapacity() const;
    void display() const override;
    void sell() override;
};

#endif

//bool operator==(const Event& otherEvent) const; 

