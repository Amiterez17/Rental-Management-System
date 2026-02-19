#include "rental_system.h"
#include <cstdlib>   /* for std::exit */
#include <iostream>
using namespace std;

Vehicle::Vehicle (const string& license, int year, double miles)
    : licensePlate(license), year(year), mileage(miles) {}

Vehicle::~Vehicle(){} 

// Getters
const string& Vehicle::get_licensePlate() const 
{ 
    return licensePlate; 
}
int Vehicle::get_year() const 
{ 
    return year; 
}
double Vehicle::get_mileage() const 
{ 
    return mileage; 
}

// Car class implementations
Car::Car (const string& license, int year, double miles, int doors)
    : Vehicle(license, year, miles), doors(doors) {}

double Car::rentalCost(int days) const 
{
    if (doors > 3)
        return (170 * days);
    return 150 * days;
}

string Car::type() const 
{
    return "Car";
}

void Car::print() const 
{
    cout << "License Plate: " << licensePlate << "\nYear: " << year 
        << "\nMileage: " << mileage << "\nDoors: " << doors << endl;
}
Car::~Car(){} 

// Truck class implementations
Truck::Truck (const string& license, int year, double miles, double maxLoad)
    : Vehicle(license, year, miles), maxLoad(maxLoad) {}

double Truck::rentalCost(int days) const 
{
    return (300 * days + 50 * maxLoad);
}

string Truck::type() const 
{
    return "Truck";
}

void Truck::print() const 
{
    cout << "License Plate: " << licensePlate << "\nYear: " << year 
        << "\nMileage: " << mileage << "\nMax Load: " << maxLoad << endl;
}

Truck::~Truck(){} 
// Motorcycle class implementations
Motorcycle::Motorcycle (const string& license, int year, double miles, bool hasSidecar)
    : Vehicle(license, year, miles), hasSidecar(hasSidecar) {}

double Motorcycle::rentalCost(int days) const 
{
    if (hasSidecar)
        return (140 * days);
    return 100 * days;
}

string Motorcycle::type() const 
{
    return "Motorcycle";
}

void Motorcycle::print() const 
{
    cout << "License Plate: " << licensePlate << "\nYear: " << year 
        << "\nMileage: " << mileage << "\nHas Sidecar: " << (hasSidecar ? "Yes" : "No") << endl;
}
Motorcycle::~Motorcycle(){}

void RentalManager::addVehicle(unique_ptr<Vehicle> vehicle) 
{   
    // Add the vehicle to the vector by moveing the unique_ptr, cause unique_ptr is non-copyable
    vehicles.push_back(move(vehicle));
}

void RentalManager::printAll() 
{
    if (vehicles.empty()) 
        return;
    vector<unique_ptr<Vehicle>> ::const_iterator itr = vehicles.begin();

    for (itr = vehicles.begin() ; itr != vehicles.end(); ++itr) 
    {
        (*itr)->print();
        cout << "------------------------" << endl;
    }
}
// Calculate total rental cost for all vehicles for given days
double RentalManager::totalRentalCost(int days) const 
{
    if (vehicles.empty()) 
        return 0;
    
    vector<unique_ptr<Vehicle>> ::const_iterator itr;
    double totalCost = 0.0;
    for (itr = vehicles.begin() ; itr != vehicles.end(); ++itr)
    {
        totalCost += (*itr)->rentalCost(days);
    }
    return totalCost;
}
// Find the most expensive vehicle for given days
Vehicle* RentalManager::mostExpensive(int days) const 
{
    if (vehicles.empty()) 
        return nullptr;

    vector<unique_ptr<Vehicle>> ::const_iterator itr;
    itr = vehicles.begin();
    double maxCost = (*itr)->rentalCost(days);
    Vehicle* mostExpensiveVehicle = (*itr).get();
    for (itr ; itr != vehicles.end(); ++itr) 
    {
        double cost = (*itr)->rentalCost(days);
        if (cost > maxCost) 
        {
            maxCost = cost;
            // Update the pointer to the most expensive vehicle
            mostExpensiveVehicle = (*itr).get();
        }
    }
    return mostExpensiveVehicle;
}