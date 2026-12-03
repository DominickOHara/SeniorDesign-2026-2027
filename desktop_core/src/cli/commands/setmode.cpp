#include "cli/commands/setmode.hpp"
#include "gate_modes.hpp"
#include "drone_gate.hpp"


CLICommandSettings* CLICmdSetMode::create_settings() {
    return new CLICommandSettings({
        {"mode", CLIOperand::new_string("none")},
        {"target_gate", CLIOperand::new_number(0)},
        {"runs", CLIOperand::new_number(0)},
        {"trials", CLIOperand::new_number(0)}
    });
}


void CLICmdSetMode::execute() const {

    
    std::string mode;
    long target_gate;
    long runs;
    long trials;

    if (
        settings->read("mode").queryString(&mode) && 
        settings->read("target_gate").queryNumber(&target_gate) &&
        settings->read("runs").queryNumber(&runs) &&
        settings->read("trials").queryNumber(&trials)
    ) {
        if (mode == "timetrial") {
            DroneGateModeTimeTrial* mode_obj = new DroneGateModeTimeTrial();
            mode_obj->set_runs(runs);
            mode_obj->set_trials(trials);
            drone_manager_inst->set_mode(mode_obj);
        } else if (mode == "calibrate") {
            drone_manager_inst->set_target_gate_id((GateId)target_gate);
            DroneGateModeCalibrate* mode_obj= new DroneGateModeCalibrate;
            drone_manager_inst->set_mode(mode_obj);
        }
    }
    
}
