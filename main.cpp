#include <iostream>
#include "rental_system.h"
#include <memory>
using namespace std;

int main() {

    RentalManager manager;

    // Adding vehicles
    manager.addVehicle(make_unique<Car>("CAR1", 2018, 25000, 4));
    manager.addVehicle(make_unique<Car>("CAR2", 2019, 30000, 2));
    manager.addVehicle(make_unique<Truck>("TRUCK1", 2020, 15000, 5.0));
    manager.addVehicle(make_unique<Motorcycle>("MOTO1", 2019, 8000, true));

    cout << "All Vehicles:\n";
    manager.printAll();

    int rentalDays = 7;
    cout << "Total Rental Cost for " << rentalDays << " days: " 
              << manager.totalRentalCost(rentalDays) << "\n";

    Vehicle* expensiveVehicle = manager.mostExpensive(rentalDays);
    if (expensiveVehicle) 
    {
        cout << "Most Expensive Vehicle for " << rentalDays << " days:\n";
        expensiveVehicle->print();
    } 
    else 
        cout << "No vehicles available.\n";
    
    return 0;
}