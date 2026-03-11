#ifndef SIMULATIONENGINE_H
#define SIMULATIONENGINE_H

#include <vector>
#include <thread>
#include <atomic>
#include <memory>
#include "Intersection.h"

class SimulationEngine {
public:
    SimulationEngine(int numIntersections);
    ~SimulationEngine();

    void start();
    void stop();

private:
    std::vector<std::shared_ptr<Intersection>> intersections;
    std::vector<std::thread> threads;
    std::atomic<bool> running;
    int vehicleCounter;

    void runIntersection(std::shared_ptr<Intersection> intersection);
    std::shared_ptr<Vehicle> generateVehicle();
};

#endif // SIMULATIONENGINE_H