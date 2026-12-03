#ifndef START_MODE_HPP
#define START_MODE_HPP

#include "cli/cli_command.hpp"
#include "app.hpp"


class CLICmdStartMode : public CLICommand {

    DroneGateManager* drone_manager_inst;
public:

    CLICmdStartMode(DroneGateManager* drone_manager_inst) : CLICommand("start_mode", {}) {
        this->drone_manager_inst = drone_manager_inst;
    };

    virtual ~CLICmdStartMode() override {}
    virtual void execute() const override {
        drone_manager_inst->start_mode();
    };
};

#endif