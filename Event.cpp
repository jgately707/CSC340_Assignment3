// TO DO: #include all the standard libraries and your own libraries here

// TO DO: function implementations

// ------------------------------------------------------------------------------
// Operator overloading implementation
#include "Event.h"
#include <iostream>
#include <cstdlib>

Event::Event() : name(""), description(""), rating(0), ticketsSold(0) {}
Event::Event(const std::string& n, const std::string& d, int r) : name(n), description(d), rating(r), ticketsSold(0) {}
Event::~Event() {}
const std::string& Event::getName() const { return name; }
const std::string& Event::getDescription() const { return description; }
int Event::getRating() const { return rating; }
int Event::getTicketsSold() const { return ticketsSold; }
void Event::setName(const std::string& n) { name = n; }
void Event::setDescription(const std::string& d) { description = d; }
void Event::setRating(int r) { rating = r; }
void Event::display() const { std::cout << name << " | " << description << " | " << rating << " | " << ticketsSold << std::endl; }
void Event::sell() { ticketsSold++; }
bool Event::operator==(const Event& otherEvent) const { return Event::name == otherEvent.name; }

VirtualEvent::VirtualEvent() : Event(), streamLink(""), audience("") {}
VirtualEvent::VirtualEvent(const std::string& n, const std::string& d, int r, const std::string& link, const std::string& aud) : Event(n,d,r), streamLink(link), audience(aud) {}
void VirtualEvent::setStreamLink(const std::string& s) { streamLink = s; }
void VirtualEvent::setAudience(const std::string& a) { audience = a; }
const std::string& VirtualEvent::getStreamLink() const { return streamLink; }
const std::string& VirtualEvent::getAudience() const { return audience; }
void VirtualEvent::display() const { std::cout << "[Virtual] " << name << " | " << description << " | " << rating << " | " << ticketsSold << " | " << streamLink << " | " << audience << std::endl; }
void VirtualEvent::sell() { ticketsSold++; std::cout << "AccessCode:" << name << ticketsSold << std::endl; }

VenueEvent::VenueEvent() : Event(), venue(""), dateTime(""), capacity(0) {}
VenueEvent::VenueEvent(const std::string& n, const std::string& d, int r, const std::string& v, const std::string& dt, int cap) : Event(n,d,r), venue(v), dateTime(dt), capacity(cap) {}
void VenueEvent::setVenue(const std::string& v) { venue = v; }
void VenueEvent::setDateTime(const std::string& dt) { dateTime = dt; }
void VenueEvent::setCapacity(int c) { capacity = c; }
const std::string& VenueEvent::getVenue() const { return venue; }
const std::string& VenueEvent::getDateTime() const { return dateTime; }
int VenueEvent::getCapacity() const { return capacity; }
void VenueEvent::display() const { std::cout << "[Venue] " << name << " | " << description << " | " << rating << " | " << ticketsSold << " | " << venue << " | " << dateTime << " | " << capacity << std::endl; }
void VenueEvent::sell() { if (capacity > 0) { capacity--; ticketsSold++; std::cout << "TicketSold" << std::endl; } else { std::cout << "SoldOut" << std::endl; } }




