// Hotel Room Booking System - OOP with UML (LLT1)
// Compile: g++ -std=c++17 hotel_booking.cpp -o hotel
// Run    : ./hotel          (add "-i" for interactive menu mode)

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <memory>
#include <limits>
using namespace std;

// ---------------------------------------------------------------
// Abstraction: Person is an abstract class
// ---------------------------------------------------------------
class Person {
protected:
    string name;
    string phone;
public:
    Person(const string& n, const string& p) : name(n), phone(p) {}
    virtual ~Person() = default;
    virtual void displayInfo() const = 0;      // pure virtual
    string getName() const { return name; }
};

// Inheritance: Guest and Receptionist derive from Person
class Guest : public Person {
    int guestId;
public:
    Guest(int id, const string& n, const string& p) : Person(n, p), guestId(id) {}
    int getId() const { return guestId; }
    void displayInfo() const override {
        cout << "Guest ID: " << guestId << " | Name: " << name
             << " | Phone: " << phone << "\n";
    }
};

class Receptionist : public Person {
    int empId;
public:
    Receptionist(int id, const string& n, const string& p = "-")
        : Person(n, p), empId(id) {}
    void displayInfo() const override {
        cout << "Receptionist ID: " << empId << " | Name: " << name << "\n";
    }
};

// ---------------------------------------------------------------
// Abstraction + Encapsulation: Room is an abstract class
// ---------------------------------------------------------------
class Room {
protected:
    int roomNo;
    bool available;
public:
    explicit Room(int no) : roomNo(no), available(true) {}
    virtual ~Room() = default;
    int getRoomNo() const { return roomNo; }
    bool isAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }
    virtual double getPrice() const = 0;       // pure virtual
    virtual string getType() const = 0;        // pure virtual
};

// Inheritance + Polymorphism: each room type overrides getPrice()
class StandardRoom : public Room {
public:
    using Room::Room;
    double getPrice() const override { return 1500; }
    string getType() const override { return "Standard"; }
};

class DeluxeRoom : public Room {
public:
    using Room::Room;
    double getPrice() const override { return 3500; }
    string getType() const override { return "Deluxe"; }
};

class SuiteRoom : public Room {
public:
    using Room::Room;
    double getPrice() const override { return 6000; }
    string getType() const override { return "Suite"; }
};

// ---------------------------------------------------------------
// Reservation: links a Guest and a Room, calculates the bill
// ---------------------------------------------------------------
class Reservation {
    int bookingId;
    Guest* guest;
    Room* room;
    int nights;
    bool active;
public:
    Reservation(int id, Guest* g, Room* r, int n)
        : bookingId(id), guest(g), room(r), nights(n), active(true) {}

    int getBookingId() const { return bookingId; }
    bool isActive() const { return active; }

    double calculateBill() const {             // uses polymorphic getPrice()
        double amount = room->getPrice() * nights;
        double gst = amount * 0.12;
        return amount + gst;
    }

    void printBill() const {
        double amount = room->getPrice() * nights;
        double gst = amount * 0.12;
        cout << fixed << setprecision(2);
        cout << "------------ BILL ------------\n";
        cout << "Booking ID : " << bookingId << "\n";
        cout << "Guest      : " << guest->getName() << "\n";
        cout << "Room       : " << room->getRoomNo()
             << " (" << room->getType() << ")\n";
        cout << "Nights     : " << nights << "\n";
        cout << "Amount     : Rs. " << amount << "\n";
        cout << "GST (12%)  : Rs. " << gst << "\n";
        cout << "Total      : Rs. " << amount + gst << "\n";
        cout << "------------------------------\n";
    }

    void cancel() {
        active = false;
        room->setAvailable(true);              // free the room again
    }
};

// ---------------------------------------------------------------
// Hotel: manages rooms and reservations
// ---------------------------------------------------------------
class Hotel {
    vector<unique_ptr<Room>> rooms;
    vector<unique_ptr<Reservation>> reservations;
    int nextBookingId = 101;
public:
    void addRoom(Room* r) { rooms.emplace_back(r); }

    void showAvailableRooms() const {
        cout << "Available Rooms:\n";
        cout << left << setw(10) << "Room No" << setw(12) << "Type"
             << "Price/Night\n";
        bool any = false;
        for (const auto& r : rooms) {
            if (r->isAvailable()) {
                any = true;
                cout << left << setw(10) << r->getRoomNo()
                     << setw(12) << r->getType()
                     << "Rs. " << fixed << setprecision(0) << r->getPrice() << "\n";
            }
        }
        if (!any) cout << "(no rooms available)\n";
    }

    Reservation* bookRoom(Guest* g, int roomNo, int nights) {
        if (nights <= 0) {
            cout << "Number of nights must be at least 1.\n";
            return nullptr;
        }
        for (auto& r : rooms) {
            if (r->getRoomNo() == roomNo) {
                if (!r->isAvailable()) {
                    cout << "Room " << roomNo << " is already booked.\n";
                    return nullptr;
                }
                r->setAvailable(false);
                reservations.emplace_back(
                    new Reservation(nextBookingId++, g, r.get(), nights));
                Reservation* res = reservations.back().get();
                cout << "Room " << roomNo << " booked successfully. Booking ID: "
                     << res->getBookingId() << "\n";
                return res;
            }
        }
        cout << "Invalid room number.\n";
        return nullptr;
    }

    bool cancelBooking(int id) {
        for (auto& res : reservations) {
            if (res->getBookingId() == id && res->isActive()) {
                res->cancel();
                cout << "Booking " << id << " cancelled.\n";
                return true;
            }
        }
        cout << "Booking not found.\n";
        return false;
    }

    Reservation* findBooking(int id) const {
        for (const auto& res : reservations)
            if (res->getBookingId() == id && res->isActive()) return res.get();
        return nullptr;
    }
};

// ---------------------------------------------------------------
// Setup helper
// ---------------------------------------------------------------
void setupRooms(Hotel& h) {
    h.addRoom(new StandardRoom(101));
    h.addRoom(new StandardRoom(102));
    h.addRoom(new DeluxeRoom(201));
    h.addRoom(new DeluxeRoom(202));
    h.addRoom(new SuiteRoom(301));
}

// ---------------------------------------------------------------
// Scripted demo (matches the report's output screens)
// ---------------------------------------------------------------
void runDemo() {
    Hotel hotel;
    setupRooms(hotel);

    Receptionist rec(1, "Anita");
    Guest g1(1, "Rahul Sharma", "9876543210");

    cout << "===== HOTEL ROOM BOOKING SYSTEM =====\n";
    rec.displayInfo();
    g1.displayInfo();
    cout << "\n";
    hotel.showAvailableRooms();

    cout << "\n--- Booking ---\n";
    Reservation* b1 = hotel.bookRoom(&g1, 201, 3);   // valid
    hotel.bookRoom(&g1, 201, 2);                     // double booking
    hotel.bookRoom(&g1, 999, 1);                     // invalid room
    hotel.bookRoom(&g1, 301, 2);                     // valid (ID 102)
    cout << "\n";
    hotel.showAvailableRooms();

    cout << "\n";
    if (b1) b1->printBill();

    cout << "\n--- Cancellation ---\n";
    hotel.cancelBooking(102);                        // valid
    hotel.cancelBooking(555);                        // not found
    cout << "\n";
    hotel.showAvailableRooms();
}

// ---------------------------------------------------------------
// Interactive menu (receptionist mode)
// ---------------------------------------------------------------
void runInteractive() {
    Hotel hotel;
    setupRooms(hotel);
    Receptionist rec(1, "Anita");
    vector<unique_ptr<Guest>> guests;
    int choice;

    do {
        cout << "\n===== HOTEL ROOM BOOKING SYSTEM =====\n";
        rec.displayInfo();
        cout << "1. View available rooms\n"
                "2. Book a room\n"
                "3. Print bill\n"
                "4. Cancel booking\n"
                "5. Exit\n"
                "Enter choice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = 0; }

        if (choice == 1) {
            hotel.showAvailableRooms();
        } else if (choice == 2) {
            string name, phone;
            int roomNo, nights;
            cout << "Guest name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, name);
            cout << "Phone: ";
            getline(cin, phone);
            cout << "Room number: ";
            cin >> roomNo;
            cout << "Nights: ";
            cin >> nights;
            guests.emplace_back(new Guest((int)guests.size() + 1, name, phone));
            Reservation* r = hotel.bookRoom(guests.back().get(), roomNo, nights);
            if (r) r->printBill();
        } else if (choice == 3) {
            int id;
            cout << "Booking ID: ";
            cin >> id;
            Reservation* r = hotel.findBooking(id);
            if (r) r->printBill(); else cout << "Booking not found.\n";
        } else if (choice == 4) {
            int id;
            cout << "Booking ID: ";
            cin >> id;
            hotel.cancelBooking(id);
        } else if (choice != 5) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 5);

    cout << "Thank you!\n";
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "-i") runInteractive();
    else runDemo();
    return 0;
}
