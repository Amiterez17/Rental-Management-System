#ifndef RENTAL_SYSTEM_H
#define RENTAL_SYSTEM_H

#include <string>
#include <vector>
#include <memory>
#include <ostream>
using namespace std;
/* =========================
           Vehicle
   ========================= */
class Vehicle 
{
protected:
    std::string licensePlate;
    int year;
    double mileage;

public:
    Vehicle (const string& license, int year, double miles);
    const string& get_licensePlate() const; 
    int get_year() const;    
    double get_mileage() const;
    virtual double rentalCost(int days) const = 0; 
    virtual string type() const = 0; 
    virtual void print() const = 0; 
    virtual ~Vehicle();
};

/* =========================
             Car
   ========================= */
class Car : public Vehicle 
{
private:
    int doors;

public:
    Car (const string& license, int year, double miles, int doors);
    double rentalCost(int days) const override;
    string type() const override;
    void print() const override;

};
/* =========================
            Truck
   ========================= */
class Truck : public Vehicle 
{
private:
    double maxLoad;   //in tons

public:
    Truck (const string& license, int year, double miles, double maxLoad);
    double rentalCost(int days) const override;
    string type() const override;
    void print() const override;


};

/* =========================
          Motorcycle
   ========================= */
class Motorcycle : public Vehicle 
{
private:
    bool hasSidecar;

public:
    Motorcycle (const string& license, int year, double miles, bool hasSidecar);
    double rentalCost(int days) const override;
    string type() const override;
    void print() const override;

};

/* =========================
        Rental Manager
   ========================= */
class RentalManager 
{
private:
    std::vector<std::unique_ptr<Vehicle>> vehicles;

public:
    void addVehicle(unique_ptr<Vehicle>);
    void printAll();
    double totalRentalCost(int days) const;
    Vehicle* mostExpensive(int days) const;
};

#endif // RENTAL_SYSTEM_H