#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <fstream>
using namespace std;

class Driver {
public:
    string name;
    double rating;
    bool available;
    int ratingCount;

    Driver(string n, double r, bool a) {
        name = n;
        rating = r;
        available = a;
        ratingCount = 1;
    }

    void displayInfo() {
        cout << "Driver Name: " << name << ", Rating: " << rating
             << ", Status: " << (available ? "Available" : "Unavailable") << endl;
    }

    void updateRating(double newRating) {
        rating = ((rating * ratingCount) + newRating) / (ratingCount + 1);
        ratingCount++;
    }
};

class Taxi {
public:
    string type;
    double ratePerKm;

    Taxi(string t, double r) {
        type = t;
        ratePerKm = r;
    }

    void displayInfo() {
        cout << "Vehicle Type: " << type << ", Rate per km: " << ratePerKm << " PKR" << endl;
    }
};

class Booking {
public:
    string userName;
    string pickup;
    string drop;
    Driver driver;
    Taxi taxi;
    double distance;
    double fare;

    Booking(string user, string from, string to, Driver d, Taxi t, double dist)
        : driver(d), taxi(t) {
        userName = user;
        pickup = from;
        drop = to;
        distance = dist;
        fare = distance * taxi.ratePerKm;
    }

    void displaySummary() {
        cout << "\n=== Booking Summary ===\n";
        cout << "User: " << userName << endl;
        cout << "Pickup Location: " << pickup << endl;
        cout << "Drop Location: " << drop << endl;
        driver.displayInfo();
        taxi.displayInfo();
        cout << "Distance: " << distance << " km" << endl;
        cout << "Total Fare: " << fare << " PKR\n";
    }

    void saveToFile() {
        ofstream outFile("ride_history.txt", ios::app);
        if (outFile.is_open()) {
            outFile << "User: " << userName << endl;
            outFile << "Pickup: " << pickup << ", Drop: " << drop << endl;
            outFile << "Driver: " << driver.name << ", Rating: " << driver.rating << endl;
            outFile << "Vehicle: " << taxi.type << ", Rate: " << taxi.ratePerKm << " PKR/km\n";
            outFile << "Distance: " << distance << " km, Fare: " << fare << " PKR\n";
            outFile << "-------------------------\n";
            outFile.close();
        }
    }
};

int getRandomDriverIndex(Driver drivers[], int size) {
    int start = rand() % size;
    for (int i = 0; i < size; i++) {
        int index = (start + i) % size;
        if (drivers[index].available) {
            return index;
        }
    }
    return -1;
}

int main() {
    srand(time(0));

    Driver drivers[] = {
        Driver("Ali Khan", 4.5, true),
        Driver("Sara Ahmed", 4.8, true),
        Driver("Bilal Shah", 4.2, true),
        Driver("Asad Raza", 4.0, true),
        Driver("Zara Sheikh", 4.6, true)
    };

    Taxi bike("Bike", 50.0);
    Taxi economy("Economy", 100.0);
    Taxi comfort("Comfort", 150.0);
    Taxi business("Business", 250.0);

    Booking lastBooking = Booking("", "", "", drivers[0], economy, 0);
    bool hasBooking = false;

    const string areas[] = {
        "Shadman", "North Karachi", "Nagan", "Anda More", "Surjani Town",
        "Hamdard University", "Iqra University", "5 Star", "Gulshan-e-Iqbal", "Gulistan-e-Johar",
        "DHA", "Clifton", "Teen Talwaar", "Sadar", "Sorab Ghoth",
        "Bufferzone", "Ayesha Manzil", "Nazimabad", "Naya Nazimabad", "Gulshan-e-Maymar"
    };

    const double distanceGrid[20][20] = {
        {0, 5, 7, 8, 15, 14, 13, 6, 9, 10, 20, 21, 22, 23, 24, 6, 4, 5, 11, 12},
        {5, 0, 3, 4, 11, 15, 17, 3, 8, 10, 19, 20, 21, 22, 25, 5, 3, 4, 10, 11},
        {7, 3, 0, 2, 12, 13, 15, 2, 9, 11, 18, 19, 20, 21, 22, 4, 3, 2, 9, 10},
        {8, 4, 2, 0, 13, 12, 14, 3, 10, 12, 17, 18, 19, 20, 21, 5, 4, 3, 8, 9},
        {15, 11, 12, 13, 0, 10, 12, 13, 17, 18, 14, 13, 12, 11, 10, 13, 12, 11, 7, 6},
        {14, 15, 13, 12, 10, 0, 4, 14, 19, 20, 9, 10, 11, 12, 13, 14, 13, 12, 8, 7},
        {13, 17, 15, 14, 12, 4, 0, 15, 20, 21, 8, 9, 10, 11, 12, 15, 14, 13, 9, 8},
        {6, 3, 2, 3, 13, 14, 15, 0, 8, 10, 19, 20, 21, 22, 23, 4, 3, 2, 8, 9},
        {9, 8, 9, 10, 17, 19, 20, 8, 0, 3, 12, 13, 14, 15, 16, 8, 7, 6, 2, 3},
        {10, 10, 11, 12, 18, 20, 21, 10, 3, 0, 11, 12, 13, 14, 15, 9, 8, 7, 3, 4},
        {20, 19, 18, 17, 14, 9, 8, 19, 12, 11, 0, 1, 2, 3, 4, 17, 16, 15, 10, 9},
        {21, 20, 19, 18, 13, 10, 9, 20, 13, 12, 1, 0, 1, 2, 3, 18, 17, 16, 11, 10},
        {22, 21, 20, 19, 12, 11, 10, 21, 14, 13, 2, 1, 0, 1, 2, 19, 18, 17, 12, 11},
        {23, 22, 21, 20, 11, 12, 11, 22, 15, 14, 3, 2, 1, 0, 1, 20, 19, 18, 13, 12},
        {24, 25, 22, 21, 10, 13, 12, 23, 16, 15, 4, 3, 2, 1, 0, 21, 20, 19, 14, 13},
        {6, 5, 4, 5, 13, 14, 15, 4, 8, 9, 17, 18, 19, 20, 21, 0, 2, 3, 9, 10},
        {4, 3, 3, 4, 12, 13, 14, 3, 7, 8, 16, 17, 18, 19, 20, 2, 0, 1, 8, 9},
        {5, 4, 2, 3, 11, 12, 13, 2, 6, 7, 15, 16, 17, 18, 19, 3, 1, 0, 7, 8},
        {11, 10, 9, 8, 7, 8, 9, 8, 2, 3, 10, 11, 12, 13, 14, 9, 8, 7, 0, 1},
        {12, 11, 10, 9, 6, 7, 8, 9, 3, 4, 9, 10, 11, 12, 13, 10, 9, 8, 1, 0}
    };

    int choice;

    do {
        cout << "\n=== TAXI MANAGEMENT SYSTEM ===\n";
        cout << "1. View Available Drivers\n";
        cout << "2. Book a Ride\n";
        cout << "3. Ride History\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            cout << "\nAvailable Drivers:\n";
            for (int i = 0; i < 5; i++) {
                if (drivers[i].available) {
                    cout << i + 1 << ". ";
                    drivers[i].displayInfo();
                }
            }

        } else if (choice == 2) {
            string userName, pickup, drop;
            int taxiChoice, pickupIndex, dropIndex;

            cout << "Enter your name: ";
            getline(cin, userName);

            cout << "\nSelect Pickup Location:\n";
            for (int i = 0; i < 20; i++) {
                cout << i + 1 << ". " << areas[i] << endl;
            }
            cout << "Enter choice (1-20): ";
            cin >> pickupIndex;
            pickup = areas[pickupIndex - 1];

            cout << "\nSelect Drop Location:\n";
            for (int i = 0; i < 20; i++) {
                cout << i + 1 << ". " << areas[i] << endl;
            }
            cout << "Enter choice (1-20): ";
            cin >> dropIndex;
            drop = areas[dropIndex - 1];

            double distance = distanceGrid[pickupIndex - 1][dropIndex - 1];

            cout << "\nSelect Vehicle Type:\n";
            cout << "1. Bike (50 PKR/km)\n";
            cout << "2. Economy (100 PKR/km)\n";
            cout << "3. Comfort (150 PKR/km)\n";
            cout << "4. Business (250 PKR/km)\n";
            cout << "Enter choice: ";
            cin >> taxiChoice;

            Taxi selectedTaxi = (taxiChoice == 2) ? economy :
                                (taxiChoice == 3) ? comfort :
                                (taxiChoice == 4) ? business : bike;

            int driverIndex = getRandomDriverIndex(drivers, 5);
            if (driverIndex == -1) {
                cout << "No drivers available.\n";
                continue;
            }

            Driver& selectedDriver = drivers[driverIndex];
            double proposedFare = distance * selectedTaxi.ratePerKm;

            cout << "\nDriver Assigned: " << selectedDriver.name << endl;
            cout << "Driver's Offer: " << proposedFare << " PKR\n";
            cout << "Do you want to bargain? (y/n): ";
            char bargain;
            cin >> bargain;

            if (bargain == 'y' || bargain == 'Y') {
                double counterOffer;
                cout << "Enter your offer: ";
                cin >> counterOffer;

                bool accept;
                if (counterOffer >= proposedFare) {
                    accept = true;
                } else {
                    accept = (rand() % 100 < 70);
                }

                if (accept) {
                    proposedFare = counterOffer;
                    cout << "Driver accepted your offer!\n";
                } else {
                    cout << "Driver rejected your offer. Booking cancelled.\n";
                    continue;
                }
            }

            cout << "Confirm booking at " << proposedFare << " PKR? (y/n): ";
            char confirm;
            cin >> confirm;

            if (confirm == 'n' || confirm == 'N') {
                cout << "Booking cancelled.\n";
                continue;
            }

            selectedDriver.available = false;
            lastBooking = Booking(userName, pickup, drop, selectedDriver, selectedTaxi, distance);
            lastBooking.fare = proposedFare;
            lastBooking.saveToFile();
            hasBooking = true;

            cout << "Booking successful!\nFinal Fare: " << proposedFare << " PKR\n";

            double userRating;
            cout << "Rate your driver (1.0 to 5.0): ";
            cin >> userRating;
            if (userRating >= 1.0 && userRating <= 5.0) {
                selectedDriver.updateRating(userRating);
                cout << "New Driver Rating: " << selectedDriver.rating << endl;
            }

        } else if (choice == 3) {
            ifstream inFile("ride_history.txt");
            if (inFile.is_open()) {
                string line;
                cout << "\n=== Ride History ===\n";
                while (getline(inFile, line)) {
                    cout << line << endl;
                }
                inFile.close();
            } else {
                cout << "No history available.\n";
            }

        } else if (choice == 4) {
            cout << "Thank you for using our amazing service!\n";

        } else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 4);

    return 0;
}

