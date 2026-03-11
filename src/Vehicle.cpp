#include "Vehicle.h"

Vehicle::Vehicle(VehicleType type, int id)
    : type(type), id(id), arrivalTime(std::chrono::steady_clock::now()) {}

VehicleType Vehicle::getType() const {
    return type;
}

bool Vehicle::isEmergency() const {
    return type == VehicleType::Emergency;
}

int Vehicle::getId() const {
    return id;
}

std::chrono::steady_clock::time_point Vehicle::getArrivalTime() const {
    return arrivalTime;
}