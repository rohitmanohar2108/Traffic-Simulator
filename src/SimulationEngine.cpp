#include "SimulationEngine.h"
#include <random>
#include <chrono>
#include <thread>
#include <iostream>

SimulationEngine::SimulationEngine(int numIntersections)
    : running(false), vehicleCounter(0) {
    for (int i = 0; i < numIntersections; ++i) {
        intersections.push_back(std::make_shared<Intersection>(i));
    }
}

SimulationEngine::~SimulationEngine() {
    stop();
}

void SimulationEngine::start() {
    running = true;
    for (auto& intersection : intersections) {
        threads.emplace_back(&SimulationEngine::runIntersection, this, intersection);
    }
}

void SimulationEngine::stop() {
    running = false;
    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }
}

void SimulationEngine::runIntersection(std::shared_ptr<Intersection> intersection) {
    while (running) {
        // Generate a new vehicle with random type
        auto vehicle = generateVehicle();
        intersection->addVehicle(vehicle);

        // Update traffic light and process vehicles
        intersection->updateTrafficLight();
        intersection->processVehicles();

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}

std::shared_ptr<Vehicle> SimulationEngine::generateVehicle() {
    static std::default_random_engine engine(std::random_device{}());
    static std::uniform_int_distribution<int> dist(0, 99);

    int chance = dist(engine);
    VehicleType type = VehicleType::Car;

    if (chance < 5) type = VehicleType::Emergency;       // 5% emergency
    else if (chance < 25) type = VehicleType::Bus;       // 20% bus
    else if (chance < 50) type = VehicleType::Truck;     // 25% truck
    else type = VehicleType::Car;                        // 50% car

    return std::make_shared<Vehicle>(type, ++vehicleCounter);
}