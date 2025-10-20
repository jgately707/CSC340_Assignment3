// TO DO: #include needed standard libraries and your own libraries here

// TO DO: function implementations

// Operator == overloading implementation
#include "Organizer.h"
#include <iostream>

Organizer::Organizer() : username(""), email(""), password(""), bio(""), profilePicture("") {}
Organizer::Organizer(const std::string& u, const std::string& e, const std::string& p, const std::string& b, const std::string& pic) : username(u), email(e), password(p), bio(b), profilePicture(pic) {}
Organizer::~Organizer(){
    std::vector<Event*> v = events.toVector();
    for (auto* ptr : v) delete ptr;
}
const std::string& Organizer::getUsername() const { return username; }
const std::string& Organizer::getEmail() const { return email; }
const std::string& Organizer::getBio() const { return bio; }
const std::string& Organizer::getProfilePicture() const { return profilePicture; }
void Organizer::setPassword(const std::string& p) { password = p; }
void Organizer::displayProfile() const {
    std::cout << "Username: " << username << std::endl;
    std::cout << "Email: " << email << std::endl;
    std::cout << "Bio: " << bio << std::endl;
    std::cout << "ProfilePicturePath: " << profilePicture << std::endl;
}

void Organizer::addEvent(Event* e){
    events.reverseAppendK(e,0);
}
int Organizer::getEventsCount() const { return events.getCurrentSize(); }
void Organizer::displayAllEvents() const {
    std::vector<Event*> v = events.toVector();
    for (auto* ptr : v) ptr->display();
}
Event* Organizer::getKthEvent(int k) const {
    if (k < 0 || k >= events.getCurrentSize()) return nullptr;
    auto* node = events.findKthItem(k);
    if (!node) return nullptr;
    return node->getItem();
}
bool Organizer::modifyEventAt(int index, const std::string& newName, const std::string& newDesc){
    Event* e = getKthEvent(index);
    if (!e) return false;
    e->setName(newName);
    e->setDescription(newDesc);
    return true;
}
bool Organizer::sellTicketsAt(int index){
    Event* e = getKthEvent(index);
    if (!e) return false;
    e->sell();
    return true;
}
bool Organizer::deleteEventAt(int index){
    Event* e = getKthEvent(index);
    if (!e) return false;
    bool ok = events.remove(e);
    if (ok) delete e;
    return ok;
}
bool Organizer::operator==(const Organizer& otherOrganizer) const {
	return (Organizer::username == otherOrganizer.username) && (Organizer::email == otherOrganizer.email);
}

