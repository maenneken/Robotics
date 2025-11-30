#include "SpringMass.hpp"
#include <iostream>
#include <vector>
using namespace std;
// define gravity constant
const double SpringMass::GRAVITY = 10;
const double SpringMass::SPRING_CONST = 7;
const double SpringMass::MASS = 30;

Vec2d current; //current position and velocity
Vec2d equilibrium; //velocity and position in equilibrium
vector<Vec2d> states; // list of all states
int timeStep = 0;

SpringMass::SpringMass(double pos_init, double vel_init, double pos_eqm, double vel_eqm) {
    current = Vec2d(pos_init,vel_init);
    equilibrium = Vec2d(pos_eqm, vel_eqm);
    states.push_back(current);
}
SpringMass::~SpringMass(){
    return;
}
// TODO SpringMass simulation step
int SpringMass::step() {
    current.y = current.y - (SPRING_CONST/MASS) * (current.x-equilibrium.x);
    current.x = current.x + current.y;
    states.push_back(current);
    timeStep++;

    return timeStep;
}

// TODO SpringMass configuration getter
bool SpringMass::getConfiguration(int t, Vec2d& state) const {
    if (t<=timeStep){
        state = states[t];
        return true;
    }
    return 0;
}

// TODO SpringMass current simulation time getter
int SpringMass::getCurrentSimulationTime() const {
    return timeStep;
}
