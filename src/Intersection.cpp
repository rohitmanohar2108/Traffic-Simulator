#include "Intersection.h"
#include <iostream>

Intersection::Intersection(int id) : id(id) {}

void Intersection::addVehicle(std::shared_ptr<Vehicle> vehicle) {
    std::lock_guard<std::mutex> lock(queueMutex);
    vehicleQueue.push(vehicle);
}

void Intersection::updateTrafficLight() {
    trafficLight.update();
}

void Intersection::processVehicles() {
    std::lock_guard<std::mutex> lock(queueMutex);

    if (vehicleQueue.empty()) return;

    if (trafficLight.getState() == LightState::GREEN) {
        auto vehicle = vehicleQueue.front();

        if (vehicle->isEmergency()) {
            std::cout << "[Intersection " << id << "] 🚨 Emergency Vehicle passed: ID = " << vehicle->getId() << "\n";
        } else {
            std::cout << "[Intersection " << id << "] 🚗 Vehicle passed: ID = " << vehicle->getId() << "\n";
        }

        vehicleQueue.pop();
    }
}

int Intersection::getId() const {
    return id;
}

size_t Intersection::getQueueLength() const {
    std::lock_guard<std::mutex> lock(queueMutex);
    return vehicleQueue.size();
}

bool Intersection::isEmergencyWaiting() const {
    std::lock_guard<std::mutex> lock(queueMutex);

    std::queue<std::shared_ptr<Vehicle>> temp = vehicleQueue;
    while (!temp.empty()) {
        if (temp.front()->isEmergency()) return true;
        temp.pop();
    }
    return false; 
}