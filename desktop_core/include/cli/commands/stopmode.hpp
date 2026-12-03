#ifndef STOP_MODE_HPP
#define STOP_MODE_HPP

#include "cli/cli_command.hpp"
#include "app.hpp"


class CLICmdStopMode : public CLICommand {

    DroneGateManager* drone_manager_inst;
public:

    CLICmdStopMode(DroneGateManager* drone_manager_inst) : CLICommand("stop_mode", {}) {
        this->drone_manager_inst = drone_manager_inst;
    };

    virtual ~CLICmdStopMode() override {}
    virtual void execute() const override {
        drone_manager_inst->stop_mode();
    };
};

#endif