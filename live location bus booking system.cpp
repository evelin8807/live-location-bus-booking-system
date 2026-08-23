#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const double PI = 3.14159265358979323846;

struct Bus
{
    int id;
    string name;
    double farePerKm;
    int availableSeats;
};

struct Booking
{
    string bookingID;
    string passengerName;
    string busName;
    int seatNumber;
    double distance;
    double fare;
    double sourceLat;
    double sourceLon;
    double destLat;
    double destLon;
};

// Convert degrees to radians
double toRadians(double degree)
{
    return degree * PI / 180.0;
}

// Calculate distance between two GPS coordinates
double calculateDistance(double lat1, double lon1,
                         double lat2, double lon2)
{
    const double earthRadius = 6371.0;

    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(toRadians(lat1)) *
               cos(toRadians(lat2)) *
               sin(dLon / 2) * sin(dLon / 2);

    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return earthRadius * c;
}

// Generate OpenStreetMap route URL
string generateMapURL(double sourceLat, double sourceLon,
                      double destLat, double destLon)
{
    return "https://www.openstreetmap.org/directions?"
           "engine=fossgis_osrm_car&route=" +
           to_string(sourceLat) + "%2C" +
           to_string(sourceLon) + "%3B" +
           to_string(destLat) + "%2C" +
           to_string(destLon);
}

// Save booking to file
void saveBooking(const Booking& booking)
{
    ofstream file("bookings.txt", ios::app);

    if (file.is_open())
    {
        file << "Booking ID: " << booking.bookingID << endl;
        file << "Passenger: " << booking.passengerName << endl;
        file << "Bus: " << booking.busName << endl;
        file << "Seat: " << booking.seatNumber << endl;
        file << "Distance: " << fixed << setprecision(2)
             << booking.distance << " km" << endl;
        file << "Fare: Rs." << booking.fare << endl;
        file << "Source: " << booking.sourceLat
             << ", " << booking.sourceLon << endl;
        file << "Destination: " << booking.destLat
             << ", " << booking.destLon << endl;
        file << "--------------------------------------" << endl;

        file.close();
    }
}

// Display booking
void displayBooking(const Booking& booking)
{
    cout << "\n========================================\n";
    cout << "          BOOKING CONFIRMED\n";
    cout << "========================================\n";

    cout << "Booking ID : " << booking.bookingID << endl;
    cout << "Passenger  : " << booking.passengerName << endl;
    cout << "Bus        : " << booking.busName << endl;
    cout << "Seat       : " << booking.seatNumber << endl;

    cout << fixed << setprecision(2);
    cout << "Distance   : " << booking.distance << " km" << endl;
    cout << "Fare       : Rs." << booking.fare << endl;

    cout << "========================================\n";
}

int main()
{
    string passengerName;

    double sourceLat, sourceLon;
    double destLat, destLon;

    cout << "========================================\n";
    cout << "   LIVE LOCATION BUS BOOKING SYSTEM\n";
    cout << "========================================\n";

    cout << "\nEnter passenger name: ";
    getline(cin, passengerName);

    // Current location
    cout << "\nEnter CURRENT LOCATION coordinates\n";
    cout << "Latitude  : ";
    cin >> sourceLat;

    cout << "Longitude : ";
    cin >> sourceLon;

    // Destination
    cout << "\nEnter DESTINATION coordinates\n";
    cout << "Latitude  : ";
    cin >> destLat;

    cout << "Longitude : ";
    cin >> destLon;

    // Calculate distance
    double distance = calculateDistance(
        sourceLat, sourceLon,
        destLat, destLon
    );

    cout << "\n----------------------------------------\n";
    cout << "LOCATION INFORMATION\n";
    cout << "----------------------------------------\n";

    cout << fixed << setprecision(2);
    cout << "Current Location : "
         << sourceLat << ", " << sourceLon << endl;

    cout << "Destination      : "
         << destLat << ", " << destLon << endl;

    cout << "Distance         : "
         << distance << " km" << endl;

    // Bus data
    vector<Bus> buses =
    {
        {1, "City Express", 2.5, 30},
        {2, "Fast Passenger", 3.0, 25},
        {3, "Green Line", 2.0, 40}
    };

    cout << "\n----------------------------------------\n";
    cout << "AVAILABLE BUSES\n";
    cout << "----------------------------------------\n";

    for (const Bus& bus : buses)
    {
        double fare = distance * bus.farePerKm;

        cout << "\n[" << bus.id << "] "
             << bus.name << endl;

        cout << "Fare       : Rs."
             << fare << endl;

        cout << "Seats      : "
             << bus.availableSeats << endl;
    }

    int busChoice;

    cout << "\nSelect Bus: ";
    cin >> busChoice;

    if (busChoice < 1 || busChoice > buses.size())
    {
        cout << "Invalid bus selection.\n";
        return 0;
    }

    Bus selectedBus = buses[busChoice - 1];

    // Seat map
    cout << "\n----------------------------------------\n";
    cout << "              SEAT MAP\n";
    cout << "----------------------------------------\n";

    cout << "\n";

    for (int i = 1; i <= 20; i++)
    {
        cout << "[" << setw(2) << setfill('0')
             << i << "] ";

        if (i % 4 == 0)
            cout << endl;
    }

    cout << setfill(' ');

    int seat;

    cout << "\nSelect Seat Number: ";
    cin >> seat;

    if (seat < 1 || seat > 20)
    {
        cout << "Invalid seat number.\n";
        return 0;
    }

    // Calculate fare
    double fare = distance * selectedBus.farePerKm;

    // Generate booking ID
    string bookingID =
        "BUS" + to_string(10000 + seat);

    Booking booking;

    booking.bookingID = bookingID;
    booking.passengerName = passengerName;
    booking.busName = selectedBus.name;
    booking.seatNumber = seat;
    booking.distance = distance;
    booking.fare = fare;

    booking.sourceLat = sourceLat;
    booking.sourceLon = sourceLon;

    booking.destLat = destLat;
    booking.destLon = destLon;

    // Save booking
    saveBooking(booking);

    // Display booking
    displayBooking(booking);

    // Generate map
    string mapURL = generateMapURL(
        sourceLat,
        sourceLon,
        destLat,
        destLon
    );

    cout << "\nMAP ROUTE:\n";
    cout << mapURL << endl;

    cout << "\nBooking saved successfully!\n";
    cout << "Thank you for using the system.\n";

    return 0;
}