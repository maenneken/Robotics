#include "SpringDamperMass.hpp"
#include <iostream>
#include <list>
using namespace std;


double damping_coeff = 1;


SpringDamperMass::SpringDamperMass(double pos_init, double vel_init, double pos_eqm, double vel_eqm, double _damping_coeff):SpringMass(pos_init,vel_init,pos_eqm,vel_eqm) {
    damping_coeff = _damping_coeff;
}

int SpringDamperMass::step() {
    current.y = current.y -(damping_coeff / MASS)* current.y - (SPRING_CONST / MASS) * (current.x - equilibrium.x);
    current.x = current.x + current.y;
    states.push_back(current);
    timeStep++;
    return timeStep;
}



