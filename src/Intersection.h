#ifndef INTERSECTION_H
#define INTERSECTION_H

#include <queue>
#include <mutex>
#include <memory>
#include "TrafficLight.h"
#include "Vehicle.h"

class Intersection {
public:
    Intersection(int id);

    void addVehicle(std::shared_ptr<Vehicle> vehicle);
    void updateTrafficLight();
    void processVehicles();

    int getId() const;
    size_t getQueueLength() const;
    bool isEmergencyWaiting() const;

private:
    int id;
    std::queue<std::shared_ptr<Vehicle>> vehicleQueue;
    mutable std::mutex queueMutex;

    TrafficLight trafficLight;
};

#endif // INTERSECTION_H