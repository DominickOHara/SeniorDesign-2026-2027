#ifndef ADD_DRONE_HPP
#define ADD_DRONE_HPP

#include "cli/cli_command.hpp"
#include "app.hpp"


class CLICmdAddDrone : public CLICommand {

private:
    DroneManager* drone_manager_inst;

    class CLIFlagDrone : public CLIFlagSingleOperand {
    public:
        CLIFlagDrone() : CLIFlagSingleOperand("drone", CLIOperandType::NUMBER, "drone") {}
    };

    class CLIFlagRFreq: public CLIFlagSingleOperand {
    public:
        CLIFlagRFreq() : CLIFlagSingleOperand("rfreq", CLIOperandType::NUMBER, "rfreq") {}
    };
protected:

    virtual CLICommandSettings* create_settings() override {
        return new CLICommandSettings({
            {"drone", {CLIOperand::new_number(-1)}},
            {"rfreq", {CLIOperand::new_number(-1)}}
        });
    }


public:

    CLICmdAddDrone(DroneManager* drone_manager_inst) : CLICommand("adddrone", {
        new CLIFlagDrone(),
        new CLIFlagRFreq()
    }) {
        this->drone_manager_inst = drone_manager_inst;
    };

    virtual ~CLICmdAddDrone() override {}
    virtual void execute() const override {
        long drone_id;
        long rfreq;
        if (
            settings->read("drone").queryNumber(&drone_id) &&
            settings->read("rfreq").queryNumber(&rfreq)
        ) {
            if (drone_id >= 0 && rfreq >= 0) {
                DroneId drone_id_real = drone_id;
                Drone* drone_inst = new Drone(drone_id_real);
                drone_inst->set_raceband_frequency(rfreq);
                drone_manager_inst->add_drone(drone_inst);
            }
        }
        
    };
};

#endif