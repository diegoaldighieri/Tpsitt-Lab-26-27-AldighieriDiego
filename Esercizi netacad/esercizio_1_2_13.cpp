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
    int id;
    int capacity;
    int reserved;
};

void FlightBooking::printStatus()
{
    std::cout << "Flight " << id << " : " << reserved << "/" << capacity
              << " (" << reserved * 100 / capacity << "%) seats reserved"
              << std::endl;
}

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
    if (number_ob_seats <= 0) return false;
    if (reserved + number_ob_seats > capacity * 105 / 100) return false;
    reserved += number_ob_seats;
    return true;
}

bool FlightBooking::canceReservations(int number_ob_seats)
{
    if (number_ob_seats <= 0 || number_ob_seats > reserved) return false;
    reserved -= number_ob_seats;
    return true;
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

        if (command == "quit") break;

        std::istringstream iss(command);
        std::string action;
        int n;
        iss >> action;

        bool ok = false;
        if (action == "add" && iss >> n) ok = booking.reserveSeats(n);
        else if (action == "cancel" && iss >> n) ok = booking.canceReservations(n);

        if (!ok) std::cout << "Cannot perform this operation" << std::endl;
    }

    return 0;
}