#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include "EventTicket340.h"
#include "Event.h"

using namespace std;

static void clearLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int parseDigits(const string& s) {
    string t;
    for (char c : s) if (isdigit(static_cast<unsigned char>(c))) t.push_back(c);
    if (t.empty()) return 0;
    try { return stoi(t); } catch (...) { return 0; }
}

void displayOrganizerMenu(Organizer& organizer){
    int organizerChoice = 0;
    do {
        cout << "\nHi, " << organizer.getUsername() << ", what would you like to do:\n"
        << "1. Display Profile\n"
        << "2. Modify Password\n"
        << "3. Create Event\n"
        << "4. Display All Events\n"
        << "5. Display Kth Event\n"
        << "6. Modify Event\n"
        << "7. Sell Tickets\n"
        << "8. Delete Event\n"
        << "0. Logout\n"
        << "Choice: ";
        if (!(cin >> organizerChoice)) {
            cin.clear();
            clearLine();
            cout << "Invalid choice.\n";
            continue;
        }
        clearLine();

        switch (organizerChoice) {
            case 1: {
                organizer.displayProfile();
                break;
            }
            case 2: {
                cout << "Enter new password: ";
                string newPass;
                getline(cin, newPass);
                organizer.setPassword(newPass);
                cout << "Password updated.\n";
                break;
            }
            case 3: {
                int typeChoice;
                cout << "Enter 1 for Virtual Event or 2 for Venue Event: ";
                if (!(cin >> typeChoice)) { cin.clear(); clearLine(); cout << "Invalid type.\n"; break; }
                clearLine();

                string name, desc;
                int rating;
                cout << "Event name: ";
                getline(cin, name);
                cout << "Event description: ";
                getline(cin, desc);
                cout << "Rating (integer): ";
                if (!(cin >> rating)) { cin.clear(); clearLine(); cout << "Invalid rating.\n"; break; }
                clearLine();

                if (typeChoice == 1) {
                    string link, audience;
                    cout << "Stream link: ";
                    getline(cin, link);
                    cout << "Audience: ";
                    getline(cin, audience);
                    Event* e = new VirtualEvent(name, desc, rating, link, audience);
                    organizer.addEvent(e);
                    cout << "Virtual event created.\n";
                } else if (typeChoice == 2) {
                    string venue, date, capStr;
                    cout << "Venue: ";
                    getline(cin, venue);
                    cout << "Date and time: ";
                    getline(cin, date);
                    cout << "Capacity: ";
                    getline(cin, capStr);                    // accepts "10000" or "10,000"
                    int capacity = parseDigits(capStr);
                    Event* e = new VenueEvent(name, desc, rating, venue, date, capacity);
                    organizer.addEvent(e);
                    cout << "Venue event created.\n";
                } else {
                    cout << "Invalid event type.\n";
                }
                break;
            }
            case 4: {
                if (organizer.getEventsCount() == 0) cout << "No events to display.\n";
                else organizer.displayAllEvents();
                break;
            }
            case 5: {
                cout << "Enter k (1-based): ";
                int k; 
                if (!(cin >> k)) { cin.clear(); clearLine(); cout << "Invalid index.\n"; break; }
                clearLine();
                int count = organizer.getEventsCount();
                if (k <= 0 || k > count) {
                    cout << "Invalid index. You have " << count << " events.\n";
                } else {
                    Event* e = organizer.getKthEvent(k - 1);
                    e->display();
                }
                break;
            }
            case 6: {
                cout << "Enter event index (1-based) to modify: ";
                int index; 
                if (!(cin >> index)) { cin.clear(); clearLine(); cout << "Invalid index.\n"; break; }
                clearLine();
                int count = organizer.getEventsCount();
                if (index <= 0 || index > count) {
                    cout << "Invalid index. You have " << count << " events.\n";
                } else {
                    string newName, newDesc;
                    cout << "New event name: ";
                    getline(cin, newName);
                    cout << "New description: ";
                    getline(cin, newDesc);
                    if (organizer.modifyEventAt(index - 1, newName, newDesc))
                        cout << "Event modified.\n";
                    else cout << "Could not modify event.\n";
                }
                break;
            }
            case 7: {
                cout << "Enter event index (1-based) to sell ticket: ";
                int idx; 
                if (!(cin >> idx)) { cin.clear(); clearLine(); cout << "Invalid index.\n"; break; }
                clearLine();
                int count = organizer.getEventsCount();
                if (idx <= 0 || idx > count) {
                    cout << "Invalid index. You have " << count << " events.\n";
                } else {
                    if (!organizer.sellTicketsAt(idx - 1))
                        cout << "Error selling ticket.\n";
                }
                break;
            }
            case 8: {
                cout << "Enter event index (1-based) to delete: ";
                int idx; 
                if (!(cin >> idx)) { cin.clear(); clearLine(); cout << "Invalid index.\n"; break; }
                clearLine();
                int count = organizer.getEventsCount();
                if (idx <= 0 || idx > count) {
                    cout << "Invalid index. You have " << count << " events.\n";
                } else {
                    if (organizer.deleteEventAt(idx - 1))
                        cout << "Event deleted.\n";
                    else
                        cout << "Error deleting event.\n";
                }
                break;
            }
            case 0: {
                cout << "Logging you out.\n";
                break;
            }
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (organizerChoice != 0);
}

int main() {
    EventTicket340 eventTicket340;
    cout << "Welcome to EventTicket340" << endl;
    string u, e, p, b, pic;
    cout << "Username: "; getline(cin, u);
    cout << "Email: "; getline(cin, e);
    cout << "Password: "; getline(cin, p);
    cout << "Bio: "; getline(cin, b);
    cout << "ProfilePicturePath: "; getline(cin, pic);
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    eventTicket340.createOrganizer(u, e, p, b, pic);
    Organizer currentOrganizer = eventTicket340.getOrganizer();
    displayOrganizerMenu(currentOrganizer);
    return 0;
}
