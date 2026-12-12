#pragma once
#include "../Rocket_components/Stage.h"
//#include <GL/gl.h>       //
#include <GL/glu.h>
#include <vector>
#include <fstream>
#include "AtmosphereRender.h"


struct Telemetry {
    double time = 0.0;
    double velocity = 0.0;
    double angle = 0.0;
    double mass = 0.0;
    bool   separating = false;
    quantity<K>       temperature;
    quantity<Pa>      pressure;
    quantity<kg / m3> density;
};

using std::vector;
class RocketRender {

    public:

    vector<std::pair<double,double>> trajectory;
    double angle {};
    bool separating {};
    double velocity {};
    double mass{};
    vector<Vector3D> g_force;
    vector<Vector3D> a_force;
    vector<Vector3D> f_force;
    AtmosphereRender atmorender;


    vector<Telemetry> history;  
    double sim_time = 0.0;

    //constr
    RocketRender(){};

    //set
    void add_trajectory (double x, double y){trajectory.push_back(std::make_pair(x, y));}
    void add_G_force (Vector3D& vec){g_force.push_back(vec);}
    void add_A_force (Vector3D& vec){ a_force.push_back(vec);}
    void add_F_force (Vector3D& vec){f_force.push_back(vec);}
    void add_angle (double ang) {angle = ang;}
    void set_separating (bool tank) {separating = tank;}
    void add_velocity (double vel) {velocity = vel;}
    void add_mass (double mas) {mass = mas;}

    void add_atmo_parameters(const quantity<K>& temp,const quantity<Pa>& pres,const quantity<kg/m3>& dens){
        atmorender.set_temperature(temp);
        atmorender.set_pressure(pres);
        atmorender.set_density(dens);
    }

    void push_telemetry(double dt) {
        sim_time += dt;
        history.push_back({
            sim_time, velocity, angle, mass, separating,
            atmorender.temperature, atmorender.pressure, atmorender.density
        });
    }

    vector<std::pair<double,double>> get_max_min_traj () const ; // will be not nessessary 


    void put_force_buffer(std::ofstream& ofs) const;
   

    void drawHeightOverTime(double dt) const;
    void drawRocket() const;
    void drawRocket(float x, float y) const;
    void drawTrajectory() const;


    void print_trajectory () const;



    



    

    

    
};

   






    
    
    
  




