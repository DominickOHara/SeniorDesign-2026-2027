#ifndef START_GATE_HPP
#define START_GATE_HPP

#include "cli/cli_command.hpp"
#include "app.hpp"


class CLICmdStartGate : public CLICommand {

private:
    DroneGateManager* drone_manager_inst;

    class CLIFlagGate : public CLIFlagSingleOperand {
    public:
        CLIFlagGate() : CLIFlagSingleOperand("gate", CLIOperandType::NUMBER, "gate") {}
    };

protected:

    virtual CLICommandSettings* create_settings() override {
        return new CLICommandSettings({
            {"gate", {CLIOperand::new_number(-1)}}
        });
    }


public:

    CLICmdStartGate(DroneGateManager* drone_manager_inst) : CLICommand("startgate", {
        new CLIFlagGate()
    }) {
        this->drone_manager_inst = drone_manager_inst;
    };

    virtual ~CLICmdStartGate() override {}
    virtual void execute() const override {
        long gate_id;
        if (settings->read("gate").queryNumber(&gate_id)) {
            if (gate_id >= 0) {
                GateId gate_id_real = gate_id;
                drone_manager_inst->set_start_gate_id(gate_id);
            }
        }
        
    };
};

#endif