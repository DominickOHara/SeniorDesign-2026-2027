#ifndef APP_HPP
#define APP_HPP

#include <vector>
#include <unordered_map>
#include <cstdint>
#include <iostream>
#include <string>
#include "drone_gate.hpp"
#include "drone_gate_mode.hpp"

typedef std::uint8_t DroneId;


class Drone {

private:
    long raceband_frequency;

public:

    const DroneId drone_id; 

    Drone(const DroneId& drone_id) : drone_id(drone_id) {}

    inline void set_raceband_frequency(const long& raceband_frequency) { this->raceband_frequency = raceband_frequency; }
    
    void display() {
        std::cout << "drone::" << (int)drone_id << "(" << raceband_frequency << ")" << std::endl;
    }
};


class DroneManager {

private:

    std::unordered_map<DroneId, Drone*> drones;

public:

    inline void add_drone(Drone* drone) {
        drones.insert({drone->drone_id, drone});
    }

    void display_drones() {
        std::cout << " > Current Drones: " << std::endl;
        for (auto g : drones) {
            std::cout << "   > ";
            g.second->display();
        }
    }
};


class DroneGateManager {

    
    enum class ModeState {
        RUNNING,
        NONE
    };

    std::unordered_map<GateId, DroneGate*> gates;
    GateId start_gate_id;
    GateId end_gate_id;
    GateId target_gate_id; 

    DroneGateMode* current_mode;

    ModeState current_state;

public:


    void add_gate(DroneGate* gate);

    inline void set_start_gate_id(const GateId& gate_id) { this->start_gate_id = gate_id; }
    inline void set_end_gate_id(const GateId& gate_id) { this->end_gate_id = gate_id; }
    inline void set_target_gate_id(const GateId& gate_id) { this->target_gate_id = gate_id; }
    inline const GateId& get_start_gate_id() { return this->start_gate_id; }
    inline const GateId& get_end_gate_id() { return this->end_gate_id; }
    inline const GateId& get_target_gate_id() { return this->target_gate_id; }

    DroneGate* get_gate(const GateId& gate_id) {
        return gates[gate_id];
    }
    
    const std::string get_current_mode();

    void set_mode(DroneGateMode* mode);
    void start_mode();
    void stop_mode();
    void on_gate_pass(const GateId& gate_id, const GateTimestamp& timestamp);

    void display_gates() {
        std::cout << " > Current Gates: " << std::endl;
        for (auto g : gates) {
            std::cout << "   > ";
            g.second->display();
        }
    }
};


#endif 