#include "app.hpp"

#include <vector>
#include <unordered_map>
#include <cstdint>
#include <string>
#include <iostream>

void DroneGateManager::add_gate(DroneGate* gate) { 
    this->gates.insert({gate->gate_id, gate}); 
}

const std::string DroneGateManager::get_current_mode() {
    if (current_mode = nullptr) {
        return "none";
    } else {
        return current_mode->get_mode_name();
    }
}

void DroneGateManager::set_mode(DroneGateMode* mode) {
    if (current_state == ModeState::RUNNING) {
        stop_mode();
    }
    current_mode = mode;
    current_mode->parent = this;
}

void DroneGateManager::start_mode() {
    current_state = ModeState::RUNNING;
        if (current_mode != nullptr) {
        current_mode->on_start();
    }
}

void DroneGateManager::stop_mode() {
    current_state = ModeState::NONE;
    if (current_mode != nullptr) {
        current_mode->on_stop();
    }
}

void DroneGateManager::on_gate_pass(const GateId& gate_id, const GateTimestamp& timestamp) {
    if (current_mode != nullptr) {
        current_mode->on_gate_pass(gate_id, timestamp);
    }
}






