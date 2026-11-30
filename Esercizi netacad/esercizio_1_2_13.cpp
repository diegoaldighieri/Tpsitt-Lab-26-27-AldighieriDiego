#include <iostream>
#include <sstream>
#include <string>
#include <limits>

class FlightBooking {
public:
    FlightBooking(int id, int capacity, int reserved);
    void printStatus();
    bool reserveSeats(int number_ob_seats);
    bool canceReservations(int number_ob_seats);
private:
    int maxReservations();
    int id;
    int capacity;
    int reserved;
};

FlightBooking::FlightBooking(int id, int capacity, int reserved)
{
    this->id = id;
    this->capacity = capacity;
    int max = capacity * 105 / 100;
    if (reserved < 0) reserved = 0;
    if (reserved > max) reserved = max;
    this->reserved = reserved;
}

bool FlightBooking::reserveSeats(int number_ob_seats)
{
    // try to add reservations and return 'true' on success
    // keep the limits in mind
    return false;
}

bool FlightBooking::canceReservations(int number_ob_seats)
{
    // try to cancel reservations and return 'true' on success
    // keep the limits in mind
    return false;
}

int main() {
    int reserved = 0,
        capacity = 0;
    std::cout << "Provide flight capacity: ";
    std::cin >> capacity;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Provide number of reserved seats: ";
    std::cin >> reserved;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    FlightBooking booking(1, capacity, reserved);

    std::string command = "";
    while (command != "quit")
    {
        booking.printStatus();
        std::cout << "What would you like to do?: ";
        std::getline(std::cin, command);

        // handle the command
    }

    return 0;
}