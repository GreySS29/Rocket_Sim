#pragma once
#include <iomanip>
#include <fstream>
#include <vector>
#include "GUI/RocketRender.h"
#include "Rocket_components/Stage.h"
#include "Flight_parameters/Flight_parameters.h"
#include "Utility/Vec3_mp.h"

class Rocket  {
    private:
    std::unique_ptr<Stage> booster_;
    std::unique_ptr<Stage> upper_stage_;
    Payload payload_;
    Flight_parameters flight_p_;

    public:
    Rocket (std::unique_ptr<Stage> booster, std::unique_ptr<Stage> upper_stage, Payload payload,const Atmosphere& atm_r ) :
    
         booster_(std::move(booster)),
         upper_stage_(std::move(upper_stage)),
         payload_(payload),
         flight_p_{atm_r}
         {
         };

    Stage* active() const {
    if (booster_) return booster_.get();
    if (upper_stage_) return upper_stage_.get();
    return nullptr;
    }

     //getters
    double get_mass() const {
    if (booster_)
        return booster_->get_mass() + upper_stage_->get_mass() + payload_.get_mass();
    return upper_stage_->get_mass() + payload_.get_mass();
    }

    quantity<m2> get_a_wet() const {
    if(booster_)
        return booster_->get_a_wet() + upper_stage_->get_a_wet() + payload_.get_a_wet();
    return upper_stage_->get_a_wet() + payload_.get_a_wet();
    }

    quantity<m> get_length() const {
        if (booster_)
            return booster_->get_length() + upper_stage_->get_length();
        return upper_stage_->get_length();
    }

    bool booster_tank() {
        if(booster_)
            return booster_->empty_tank();
        return upper_stage_->empty_tank();
    }


    Vector3D get_velocity() const {return active()->get_velocity();};
    Vector3D get_acceleration() const {return  active()->get_acceleration();}
    Vector3D get_position() const {return active()->get_position();}
    Vector3D get_position_above_face() const {return active()->get_position_above_surface();}
    quantity<one> get_C_total() const {return flight_p_.get_sum_drag();}
    ForceVec get_dragForce(const quantity <kg/m3>& density) const;
    
    void run (const Earth& earth, double pace,RocketRender& roc_render);
    void run_new (const Earth& earth, double pace,RocketRender& roc_render);
 

    std::unique_ptr<Stage> separate_booster();

    void set_direction(double angle) { active()->set_direction(angle);};
    Vector3D get_direction() const { return active() ->get_thrust_direction();} 


   static std::unique_ptr<Rocket> create_rocket(std::unique_ptr<Stage> booster, std::unique_ptr<Stage> upper_stage, Payload payload, const Earth& earth);
   void print_status() const;
   void print_status_flight() const;
   void print_status_flight_short() const;
   void print_status_flight_short(std::ofstream& ofs, int time) const;
   void print_status_flight_stand(std::ofstream& ofs, int time) const;
};

