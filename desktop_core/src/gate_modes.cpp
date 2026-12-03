#include "gate_modes.hpp"
#include "app.hpp"

#include <iostream>


DroneGateModeCalibrate::DroneGateModeCalibrate() : DroneGateMode("calibrate") {}

void DroneGateModeCalibrate::on_start() {
    std::cout << " > Calibrating gate::" << (int)parent->get_target_gate_id() << " started" << std::endl;
}

void DroneGateModeCalibrate::on_stop() {
    std::cout << " > Calibrating gate::" << (int)parent->get_target_gate_id() << " stoped" << std::endl;
}




DroneGateModeTimeTrial::DroneGateModeTimeTrial() : DroneGateMode(std::string("timetrial")) {}

void DroneGateModeTimeTrial::on_start() {
    std::cout << " > Time-trial mode started. Trials: " << trials << "; Runs: " << runs << std::endl;
}

void DroneGateModeTimeTrial::on_stop() {
    std::cout << " > Time-trial mode stoped." << std::endl;
}

void DroneGateModeTimeTrial::reset_trials() {
    current_runs = 0;
    current_trials = 0;
}

void DroneGateModeTimeTrial::on_gate_pass(const GateId& gate_id, const GateTimestamp& timestamp) {
    if (gate_id == parent->get_start_gate_id()) {

        if (current_runs == 0) {
            std::cout << " > Trial " << current_trials+1 << " started" << std::endl;
        }
        std::cout << " > Run " << current_runs+1 << " started. Time: " << timestamp.usec - last_timestamp.usec << std::endl;
        last_timestamp = timestamp;
    }

    if (gate_id == parent->get_end_gate_id()) {

        std::cout << " > Run " << current_runs+1 << " ended. Time: " << timestamp.usec - last_timestamp.usec << std::endl;
        current_runs++;
        if (current_runs >= runs) {
            std::cout << " > Trial " << current_trials+1 << " ended" << std::endl;
            current_trials++;
            current_runs = 0;
        }
        if (current_trials >= trials) {
            std::cout << " > Finished trials, resetting." << std::endl;
            reset_trials();
        }
    }
}
