// controlDLL.cpp : Defines the entry point for the DLL application.

#include "servo.h"
#include "param.h"
#include "control.h"
// #include "UiAgent.h"
#include "PrVector.h"
#include "PrMatrix.h"
#include "Utils.h" // misc. utility functions, such as toRad, toDeg, etc.
#include <math.h>
#include <algorithm>
using std::min;
using std::max;

struct CubicSpline {
  double t0 , tf ;
  PrVector a0 , a1 , a2 , a3 ;
};
CubicSpline spline ;

// struct to hold circle parameters, task 5
struct Circle  {
  double rad, xc, yc;
};
Circle circle;

// struct for circular motion, task 5.1
struct CirculaMotion {
  double tstart, vel;
};
CirculaMotion circulaMotion;

// struct for parabolic spline, task 5.4
struct ParabolicSpline {
  double tstart, bt0, btf, btb, tf, tb, acc;
};
ParabolicSpline parabolicSpline;

double computeTf(GlobalVariables &gv);

void PrintDebug(GlobalVariables& gv);

// *******************************************************************
// Initialization functions
// *******************************************************************

void InitControl(GlobalVariables& gv) 
{
  // This code runs before the first servo loop
}

void PreprocessControl(GlobalVariables& gv)
{
  // This code runs on every servo loop, just before the control law
  if ((gv.dof == 3) || (gv.dof == 6)) {
    // get the correct joint angles depending on the current mode:
    double q1,q2,q3;
    if (gv.dof == 3) {
      q1 = gv.q[0];
      q2 = gv.q[1];
      q3 = gv.q[2];
    } else if (gv.dof == 6) {
      q1 = gv.q[1];
      q2 = gv.q[2];
      q3 = gv.q[4];
    }

    // Variable that holds the torque exerted by gravity for each joint
    PrVector3 g123 = PrVector3(0,0,0);

    // Compute g123 here!
    const float r1 = R2;
    const float r2 = 0.189738;
    const float r3 = R6;
    const float l1 = L2;
    const float l2 = L3;
    const float l3 = L6;
    const float m1 = M2;
    const float m2 = M3 + M4 + M5;
    const float m3 = M6;
    const float g = -9.81;

    const float c1 = cos(q1);
    const float s12 = sin(q1 + q2);
    const float s123 = sin(q1 + q2 + q3);

    g123 = - PrVector3(
      r1*c1*m1 + (l1*c1 + r2*s12) * m2 + (l1*c1 + l2*s12 + r3*s123) * m3,
      r2*s12*m2 + (l2*s12 + r3*s123) * m3,
      r3*s123*m3)
    * g;

    // maps the torques to the right joint indices depending on the current mode:
    if (gv.dof == 3) {
      gv.G[0] = g123[0];
      gv.G[1] = g123[1];
      gv.G[2] = g123[2];
    } else if (gv.dof == 6) {
      gv.G[1] = g123[0];
      gv.G[2] = g123[1];
      gv.G[4] = g123[2];
    }

  } else {
    gv.G = PrVector(gv.G.size());
  }   
}

void PostprocessControl(GlobalVariables& gv) 
{
  // This code runs on every servo loop, just after the control law
}

void initFloatControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initOpenControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initNjholdControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initJholdControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initNjmoveControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here

}

void initJmoveControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initNjgotoControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
} 

void initJgotoControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initNjtrackControl(GlobalVariables& gv) 
{
  // initialize current time t0 and final time tf
  double t0 = gv.curTime;
  double tf = computeTf(gv);
  spline.t0 = t0;
  spline.tf = tf + t0;

  // initialize cubic spline coefficients
  spline.a0 = gv.q;
  spline.a1 = gv.dq;
  spline.a2 = 3 / pow(tf, 2) * (gv.qd - gv.q);
  spline.a3 = - 2 / pow(tf, 3) * (gv.qd - gv.q);
}

void initJtrackControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initNxtrackControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initXtrackControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
} 

void initNholdControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initHoldControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initNgotoControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
} 

void initGotoControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
} 

void initNtrackControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initTrackControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
} 

void initPfmoveControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
} 

void initLineControl(GlobalVariables& gv) 
{
  // Control Initialization Code Here
}

void initProj1Control(GlobalVariables& gv) 
{
  // initialize desired position
  gv.qd = PrVector3(0.096, 0.967, -1.061);

  // initialize cubic spline
  initNjtrackControl(gv);
}

void initProj2Control(GlobalVariables& gv) 
{
  // init radius and center of circle
  circle.rad = 0.2;
  circle.xc = 0.6;
  circle.yc = 0.35;

  // init start time and velocity of motion
  circulaMotion.tstart = gv.curTime;
  circulaMotion.vel = 2 * M_PI / 5;
}

void initProj3Control(GlobalVariables& gv) 
{
  // init radius and center of circle
  circle.rad = 0.2;
  circle.xc = 0.6;
  circle.yc = 0.35;

  // max acceleration
  double acc =  2.0 * M_PI / 25.0;

  // start angular displacement
  double bt0 = 0.0;

  // end angular displacement - 3 full circles
  double btf = 6.0 * M_PI;

  // calculate sufficient duration of motion for known acceleration
  double tf = ceil(sqrt(4 * (btf - bt0) / acc));

  // calculate blend time tb and displacement at tb with known acceleration and duration
  double tb = tf / 2 - sqrt(pow(acc,2) * pow(tf,2) - 4 * acc * (btf - bt0)) / (2 * acc);
  double btb = bt0 + 0.5 * acc * pow(tb,2);

  parabolicSpline.tstart = gv.curTime;
  parabolicSpline.acc = acc;
  parabolicSpline.bt0 = bt0;
  parabolicSpline.btf = btf;
  parabolicSpline.tf = tf;
  parabolicSpline.tb = tb;
  parabolicSpline.btb = btb;

}


// *******************************************************************
// Control laws
// *******************************************************************

void noControl(GlobalVariables& gv)
{
}

void floatControl(GlobalVariables& gv)
{
    gv.tau = -gv.G;
}

void openControl(GlobalVariables& gv)
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void njholdControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void jholdControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void njmoveControl(GlobalVariables& gv)
{
  gv.tau = - gv.kp * (gv.q - gv.qd);
}

void jmoveControl(GlobalVariables& gv)
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void njgotoControl(GlobalVariables& gv) 
{
  gv.tau = - gv.kp * (gv.q - gv.qd) - gv.G;
}

void jgotoControl(GlobalVariables& gv) 
{
  gv.tau = - gv.kp * (gv.q - gv.qd) - gv.G - gv.kv * gv.dq;
}

void njtrackControl(GlobalVariables& gv) 
{
  if (gv.curTime > spline.tf)
  {
    floatControl(gv);
    return;
  }

  // calculate time since start of motion
  double t = gv.curTime - spline.t0;

  // calculate desired position and velocity at time t
  PrVector qt = spline.a0 + spline.a1 * t + spline.a2 * pow(t, 2) + spline.a3 * pow(t, 3);
  PrVector dqt = spline.a1 + 2 * spline.a2 * t + 3 * spline.a3 * pow(t, 2);

  gv.tau = -gv.kp * (gv.q - qt) - gv.kv * (gv.dq - dqt) - gv.G;
}

void jtrackControl(GlobalVariables& gv)
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void nxtrackControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void xtrackControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void nholdControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void holdControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void ngotoControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void gotoControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void ntrackControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void trackControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void pfmoveControl(GlobalVariables& gv) 
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void lineControl(GlobalVariables& gv)
{
  floatControl(gv);  // Remove this line when you implement this controller
}

void proj1Control(GlobalVariables& gv) 
{
  njtrackControl(gv);
}

void proj2Control(GlobalVariables& gv) 
{
  double r = circle.rad;
  double vel = circulaMotion.vel;
  double t = gv.curTime - circulaMotion.tstart;

  // calculate desired position time t
  gv.xd[0] = circle.xc + r * cos(vel * t);
  gv.xd[1] = circle.yc + r * sin(vel * t);
  gv.xd[2] = 0.0;

  // calculate desired velocity at time t
  gv.dxd[0] = r * vel * -sin(vel * t);
  gv.dxd[1] = r * vel * cos(vel * t);
  gv.dxd[2] = 0.0;

  // cacluate force with PD controller in operational space
  PrVector f = -gv.kp * (gv.x - gv.xd) - gv.kv * (gv.dx - gv.dxd);

  // calculate torque in controller space
  gv.tau = gv.Jtranspose * f - gv.G;
}

void proj3Control(GlobalVariables& gv) 
{
  double r = circle.rad;
  double t = gv.curTime - parabolicSpline.tstart;
  double acc = parabolicSpline.acc;
  double bt = 0.0;
  double dbt = 0.0;

  // calculate desired angle and angular velocity at time t
  if (t >= 0 && t < parabolicSpline.tb) 
  {
    bt = parabolicSpline.bt0 + 0.5 * acc * pow(t,2);
    dbt = acc * t;
  } 
  else if (t >= parabolicSpline.tb && t < (parabolicSpline.tf - parabolicSpline.tb)) 
  {
    bt = parabolicSpline.btb + acc * parabolicSpline.tb * (t - parabolicSpline.tb);
    dbt = acc * parabolicSpline.tb;
  } 
  else if (t >= (parabolicSpline.tf - parabolicSpline.tb) && t <= parabolicSpline.tf) 
  {
    bt = parabolicSpline.btf - 0.5 * acc * pow(t - parabolicSpline.tf,2);
    dbt = -acc * (t - parabolicSpline.tf);
  } 
  else 
  {
    floatControl(gv);
    return;
  }

  // calculate desired position at time t
  gv.xd[0] = circle.xc + r * cos(bt);
  gv.xd[1] = circle.yc + r * sin(bt);
  gv.xd[2] = 0.0;

  // calculate desired velocity at time t
  gv.dxd[0] = r * dbt * -sin(bt);
  gv.dxd[1] = r * dbt * cos(bt);
  gv.dxd[2] = 0.0;

  // calculate force with PD controller in operational space
  PrVector f = -gv.kp * (gv.x - gv.xd) - gv.kv * (gv.dx - gv.dxd);

  // calculate torque in controller space
  gv.tau = gv.Jtranspose * f - gv.G;

}

// *******************************************************************
// Debug function
// *******************************************************************

void PrintDebug(GlobalVariables& gv)
{
  // Replace this code with any debug information you'd like to get
  // when you type "pdebug" at the prompt.
  printf( "This sample code prints the torque and mass\n" );
  gv.tau.display( "tau" );
  gv.A.display( "A" );
  gv.taumax.display("taumax");
}

#ifdef WIN32
// *******************************************************************
// XPrintf(): Replacement for printf() which calls ui->VDisplay()
// whenever the ui object is available.  See utility/XPrintf.h.
// *******************************************************************

int XPrintf( const char* fmt, ... )
{
  int returnValue;
  va_list argptr;
  va_start( argptr, fmt );

  returnValue = vprintf( fmt, argptr );

  va_end( argptr );
  return returnValue;
}
#endif //#ifdef WIN32

/********************************************************

END OF DEFAULT STUDENT FILE 

ADD HERE ALL STUDENT DEFINED AND AUX FUNCTIONS 

*******************************************************/

// *******************************************************************
// Helper functions
// *******************************************************************

double computeTf (GlobalVariables & gv)
{
  /**
   * Determine the duration of the motion based on the maximum velocity and acceleration of each joint.
   * 
   * Maximum |dq| at tf/2 (quadratic function):
   *  dq(tf/2)  = 2 * a2 * (tf/2) + 3 * a3 * (tf/2)**2
   *            = 6 / (tf**2) * (qf - q0) * (tf/2) - 6/(tf**3) * (qf - q0) * (tf/2)**2
   *            = 3/(2*tf) * (qf - q0)
   *
   *  => tf      >= |3/(2*dqmax) * (qf - q0)|
   * 
   * Maximum |ddq| at t=0 or t=tf (linear function):
   *  ddq(t)    = 2*a2 + 6*a3*t
   *            = 2*3/(tf**2) * (qf - q0) + 6*(-2/(tf**3))*(qf - q0)*T
   *            = 6/(tf**2) * (qf - q0) - 12/(tf**3)*(qf - q0)*t
   *
   *  for t=0:
   *    ddq(0)    = 6/(tf**2) * (qf - q0)
   *  for t=tf:
   *    ddq(0)   = -6/(tf**2) * (qf - q0)
   *
   *  => tf      >= |(6/ddqmax * (qf - q0))**0.5|
   * 
   * tf = max(|3/(2*dqmax) * (qf - q0)|, |(6/ddqmax * (qf - q0))**0.5)|=
   * **/

  PrVector distance = gv.qd - gv.q;

  double vel = 0.0;
  double acc = 0.0;
  for (int i = 0; i < gv.dof; ++i) {
    double jointDist = abs(distance[i]);

    double jointVel = 3 /(2 * gv.dqmax[i]) * jointDist;
    double jointAcc = sqrt(6 / gv.ddqmax[i] * jointDist);

    vel = max(vel, jointVel);
    acc = max(acc, jointAcc);
  }

  return max(vel, acc);
}