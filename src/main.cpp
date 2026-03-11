#include "SimulationEngine.h"
#include <iostream>

int main() {
    std::cout << "🚦 Smart Traffic Control Simulator – starting…";

    SimulationEngine engine(3);  // 3 intersections for demo
    engine.start();

    std::this_thread::sleep_for(std::chrono::seconds(30));  // run for 30 seconds

    engine.stop();
    std::cout << "Simulation ended. Goodbye!";
    return 0;
}