#ifndef TEST_CMD_HPP
#define TEST_CMD_HPP

#include "cli/cli_command.hpp"
#include "cli/cli_flag.hpp"
#include "app.hpp"
#include "net/api.hpp"

class CLICmdTest : public CLICommand {


private:


    class CLIFlagTestType : public CLIFlagSingleOperand {
    public:
        CLIFlagTestType() : CLIFlagSingleOperand("type", CLIOperandType::STRING, "type") {}
    };


    API* api_inst;
    DroneGateManager* gate_manager_instance;
protected:

    virtual CLICommandSettings* create_settings() override {
        return new CLICommandSettings({
            {"type", {CLIOperand::new_string("none")}}
        });
    }

public:

    CLICmdTest(API* api_inst, DroneGateManager* gate_manager_instance) : CLICommand("test", {
        // new CLIFlagEmptyDefault(), 
        new CLIFlagTestType()
    }) {
        this->api_inst = api_inst;
        this->gate_manager_instance = gate_manager_instance;
    };

    virtual ~CLICmdTest() override {}
    virtual void execute() const override;
};



#endif