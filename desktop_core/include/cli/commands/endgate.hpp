#ifndef END_GATE_HPP
#define END_GATE_HPP

#include "cli/cli_command.hpp"
#include "app.hpp"


class CLICmdEndGate : public CLICommand {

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

    CLICmdEndGate(DroneGateManager* drone_manager_inst) : CLICommand("endgate", {
        new CLIFlagGate()
    }) {
        this->drone_manager_inst = drone_manager_inst;
    };

    virtual ~CLICmdEndGate() override {}
    virtual void execute() const override {
        long gate_id;
        if (settings->read("gate").queryNumber(&gate_id)) {
            if (gate_id >= 0) {
                GateId gate_id_real = gate_id;
                drone_manager_inst->set_end_gate_id(gate_id);
            }
        }
        
    };
};

#endif