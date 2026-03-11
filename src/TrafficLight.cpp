#include "TrafficLight.h"
#include <chrono>

TrafficLight::TrafficLight()
    : currentState(LightState::RED),
      lastChange(std::chrono::steady_clock::now()),
      greenDuration(5000), yellowDuration(2000), redDuration(5000) {}

void TrafficLight::update() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastChange).count();

    switch (currentState) {
        case LightState::GREEN:
            if (elapsed >= greenDuration) switchToNext();
            break;
        case LightState::YELLOW:
            if (elapsed >= yellowDuration) switchToNext();
            break;
        case LightState::RED:
            if (elapsed >= redDuration) switchToNext();
            break;
    }
}

void TrafficLight::switchToNext() {
    switch (currentState) {
        case LightState::RED:
            currentState = LightState::GREEN;
            break;
        case LightState::GREEN:
            currentState = LightState::YELLOW;
            break;
        case LightState::YELLOW:
            currentState = LightState::RED;
            break;
    }
    lastChange = std::chrono::steady_clock::now();
}

LightState TrafficLight::getState() const {
    return currentState;
}

std::string TrafficLight::getStateAsString() const {
    switch (currentState) {
        case LightState::GREEN: return "GREEN";
        case LightState::YELLOW: return "YELLOW";
        case LightState::RED: return "RED";
    }
    return "UNKNOWN";
}

void TrafficLight::setGreenDuration(int ms) { greenDuration = ms; }
void TrafficLight::setYellowDuration(int ms) { yellowDuration = ms; }
void TrafficLight::setRedDuration(int ms) { redDuration = ms; }