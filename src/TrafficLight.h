#ifndef TRAFFICLIGHT_H
#define TRAFFICLIGHT_H

#include <chrono>
#include <string>

enum class LightState {
    RED,
    GREEN,
    YELLOW
};

class TrafficLight {
public:
    TrafficLight();

    void update();
    LightState getState() const;
    std::string getStateAsString() const;

    void setGreenDuration(int ms);
    void setYellowDuration(int ms);
    void setRedDuration(int ms);

private:
    LightState currentState;
    std::chrono::steady_clock::time_point lastChange;

    int greenDuration;  // milliseconds
    int yellowDuration;
    int redDuration;

    void switchToNext();
};

#endif // TRAFFICLIGHT_H