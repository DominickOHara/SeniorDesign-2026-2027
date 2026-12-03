#ifndef ADD_GATE_HPP
#define ADD_GATE_HPP

#include "cli/cli_command.hpp"
#include "app.hpp"


class CLICmdAddGate : public CLICommand {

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

    CLICmdAddGate(DroneGateManager* drone_manager_inst) : CLICommand("addgate", {
        new CLIFlagGate()
    }) {
        this->drone_manager_inst = drone_manager_inst;
    };

    virtual ~CLICmdAddGate() override {}
    virtual void execute() const override {
        long gate_id;
        if (settings->read("gate").queryNumber(&gate_id)) {
            if (gate_id >= 0) {
                GateId gate_id_real = gate_id;
                drone_manager_inst->add_gate(new DroneGate(gate_id_real));
            }
        }
        
    };
};

#endif