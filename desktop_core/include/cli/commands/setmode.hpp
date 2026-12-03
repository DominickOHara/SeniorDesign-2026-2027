#ifndef SETMODE_HPP
#define SETMODE_HPP

#include "cli/cli_command.hpp"
#include "cli/cli_flag.hpp"
#include "app.hpp"

class CLICmdSetMode : public CLICommand {

private:

    class CLIFlagTrials : public CLIFlagSingleOperand {
    public:
        CLIFlagTrials() : CLIFlagSingleOperand("trials", CLIOperandType::NUMBER, "trials") {}
    };

    class CLIFlagRuns : public CLIFlagSingleOperand {
    public:
        CLIFlagRuns() : CLIFlagSingleOperand("runs", CLIOperandType::NUMBER, "runs") {}
    };

    class CLIFlagTargetGate : public CLIFlagSingleOperand {
    public:
        CLIFlagTargetGate() : CLIFlagSingleOperand("target_gate", CLIOperandType::NUMBER, "target_gate") {}
    };

    class CLIFlagMode : public CLIFlagSingleOperand {
    public:
        CLIFlagMode() : CLIFlagSingleOperand("mode", CLIOperandType::STRING, "mode") {}
    };

    DroneGateManager* drone_manager_inst;

protected:

    virtual CLICommandSettings* create_settings() override;

public:

    CLICmdSetMode(DroneGateManager* drone_manager_inst) : CLICommand("setmode", {
        // new CLIFlagEmptyDefault(), 
        new CLIFlagMode(), 
        new CLIFlagTargetGate(), 
        new CLIFlagTrials(), 
        new CLIFlagRuns()
    }) {
        this->drone_manager_inst = drone_manager_inst;
    };

    virtual ~CLICmdSetMode() override {}
    virtual void execute() const override;
};



#endif