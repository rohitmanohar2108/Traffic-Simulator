#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <chrono>

enum class VehicleType {
    Car,
    Truck,
    Bus,
    Emergency
};

class Vehicle {
public:
    Vehicle(VehicleType type, int id);

    VehicleType getType() const;
    bool isEmergency() const;
    int getId() const;
    std::chrono::steady_clock::time_point getArrivalTime() const;

private:
    VehicleType type;
    int id;
    std::chrono::steady_clock::time_point arrivalTime;
};

#endif // VEHICLE_H