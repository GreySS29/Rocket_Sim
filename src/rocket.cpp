#include "../include/Rocket.h"

using std::cout;


std::unique_ptr<Rocket> Rocket::create_rocket(std::unique_ptr<Stage> booster, std::unique_ptr<Stage> upper_stage, Payload payload, const Earth& earth)
{
    std::unique_ptr<Rocket> rocket = std::make_unique<Rocket> (
        std::move(booster),
        std::move(upper_stage),
        payload,
        earth.get_Atmo_parameters()
    );
    
    return rocket;
}



void Rocket::run(const Earth& earth , double pace, RocketRender& roc_render)
{

    Vector3D G_force = gravity_vec(earth, *this);
    Vector3D A_force = earth.get_dragForce_vec(active());
    Vector3D F_total = active()->run_engine(true, pace)+ // vector thrust_vorce (reduce tank fluel_mass and mass_stage)
        G_force+A_force;
        
    active()->set_acceleration(F_total, get_mass());
    active()->set_velocity(pace);
    Vector3D vel = active()->get_velocity();
    active()->update_position(vel, pace);

    flight_p_.update_flight_par(vel, get_length(), earth.get_air_density(), get_a_wet(),active(), active()->get_position_above_surface().y);

    //fill vector RocketRender
    roc_render.add_G_force(G_force);
    roc_render.add_A_force(A_force);
    roc_render.add_F_force(F_total);
    roc_render.add_trajectory(this->get_position_above_face().x, this->get_position_above_face().y);
    roc_render.add_mass(get_mass());
    roc_render.add_velocity(this->get_velocity().magnitude());
    roc_render.push_telemetry(pace);

    //fill atmoshpereRender
    
  
}

void Rocket::run_new(const Earth& earth , double pace, RocketRender& roc_render)
{

    Vector3D G_force = gravity_vec(earth, *this);
    ForceVec a_force = get_dragForce(earth.get_air_density());
    // to make a temporary convertion from forceVec to Vector3D 
    Vec3 A_forceV3 = a_force.numerical_value_in(N);
    Vector3D A_force {A_forceV3[0],A_forceV3[1],A_forceV3[2]};
    
    Vector3D F_total = active()->run_engine(true, pace)+ // vector thrust_vorce (reduce tank fluel_mass and mass_stage)
        G_force+A_force;
        
    active()->set_acceleration(F_total, get_mass());
    active()->set_velocity(pace);
    Vector3D vel = active()->get_velocity();
    active()->update_position(vel, pace);

    flight_p_.update_flight_par(vel, get_length(), earth.get_air_density(), get_a_wet(),active(), active()->get_position_above_surface().y);

    //fill vector RocketRender
    roc_render.add_G_force(G_force);
    roc_render.add_A_force(A_force);
    roc_render.add_F_force(F_total);
    roc_render.add_trajectory(this->get_position_above_face().x, this->get_position_above_face().y);
    roc_render.add_mass(get_mass());
    roc_render.add_velocity(this->get_velocity().magnitude());
    roc_render.push_telemetry(pace);

    //fill atmoshpereRender
    
  
}

ForceVec Rocket::get_dragForce(const quantity <kg/m3>& density) const{

    const auto zero = make_vec<isq::force, N>(0, 0, 0);
    if (density <=0 * kg/m3) return zero;

    Vector3D v_vec3 = get_velocity();
    Vec3 v_raw {v_vec3.x, v_vec3.y, v_vec3.z};
    const double v = v_raw.magnitude();

    if(v==0) {
        //std::cout<<"v=0";
        return zero;
    }

    const double k = (0.5 * density * active()->get_sRef() * get_C_total()).numerical_value_in(kg / m);
    const double s = -k * v;

    return make_vec<isq::force, N>(s * v_raw[0], s * v_raw[1], s * v_raw[2]);
};


std::unique_ptr<Stage> Rocket::separate_booster(){
    upper_stage_->move_parameters(*booster_);
    std::unique_ptr<Stage> booster = std::move(booster_);
    booster_ = nullptr;
    return booster;
}



void Rocket::print_status() const{
    cout << "Rocket" << '\n' <<
    "Rocket_mass: " << get_mass() << '\n' <<
    "Position: " << active()->get_position_above_surface()<<'\n'<<
    "Acceleration: " << active()->get_acceleration().magnitude() << " m/sec2 \n" <<
    "Velocity: " << active()->get_velocity().magnitude() << " m/sec (" 
    << active()->get_velocity().magnitude()*3.6 << " km/h)\n"
    << "Lenght :" << get_length() << '\n';

    if(booster_!=nullptr) {
        cout << "Booster" << '\n';
        booster_->print_status();
    }
    
 
    cout << "Upper_stage" << '\n';
    upper_stage_->print_status();
    
    cout << "Payload" << '\n' <<
    payload_.get_mass() << '\n';
   
    
}
// void Rocket::print_status_flight() const{
//     cout << std::fixed << std::setprecision(2);
//         cout << "H: " << this->get_position_above_surface().y << " m( " << this->get_position_above_surface().y/1000.0 << " km)" << '\t' <<
//         "V: " << this->get_velocity().magnitude() << " m/s (" <<  this->get_velocity().magnitude()*3.6 << " km/h)" << "||" <<
//         "A: " << this->get_acceleration().magnitude() << " m/s2 "<< '\t' <<
//         "M: " <<this->get_mass() << " kg" << "||" <<
//         "F: " << booster_->get_fuel_mass() << " kg\n";
//         //cout << "Направление : "<<get_thrust_direction() << '\n';
//         cout << "=========================\n";
// }

void Rocket::print_status_flight_short() const{
     std::cout << std::fixed << std::setprecision(2);
        std::cout << "A: " << active()->get_position_above_surface().y << " m "  << '\t' <<
        "D" << active() ->get_position_above_surface().x << " m" << '\t' <<
        "V: " << active()->get_velocity() << " m/s " <<  "||" <<
        // "A: " << active()->get_acceleration() << " m/s2 "<< "||" <<
        "M: " <<get_mass() << " kg" << "||" <<
        "A: "<< active()->get_thrust_direction() << '\n';
        //"F: " << booster_ ->get_fuel_mass() << " kg\n";
        std::cout << "=========================\n";
}

void Rocket::print_status_flight_short(std::ofstream& ofs , int time) const{
        ofs << std::fixed << std::setprecision(4);
        ofs << "Time : " << time <<  "  |" <<
        "H: " << active()->get_position_above_surface().y << " m "  << '\t' <<
        "S:" << active() ->get_position_above_surface().x << " m"   << '\t' <<
        "V: " << active()->get_velocity().magnitude() << " m/s " <<  "/" <<
        active()->get_velocity()<< "||"
        "A: " << active()->get_acceleration().magnitude() << " m/s2 "<< "/" <<
        active()->get_acceleration() << "||" <<
        "D: "<< active()->get_thrust_direction() << '\n'<<
        "M: " <<get_mass() << " kg" << "||"  <<
        "F: " << active() ->get_fuel_mass() << " kg\t";

        flight_p_.print_parameters(ofs); 

        ofs << "=========================\n";
}

void Rocket::print_status_flight_stand(std::ofstream& ofs , int time) const{
        ofs << std::fixed << std::setprecision(2);
        ofs << "Time : " << time <<  "  |" <<
        "H: " << active()->get_position_above_surface().y << " m "  << '\t' <<
        "V: " << active()->get_velocity().magnitude() << " m/s " <<  '\t' <<
        "D: "<< active()->get_thrust_direction() << '\t'<<
        "F: " << active() ->get_fuel_mass() << " kg\n";
        
}

// std::ofstream& operator<<(std::ofstream& ofs, const Rocket& rocket){
//     ofs << rocket.print_status_flight_short();

// }
