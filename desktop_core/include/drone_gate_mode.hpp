#ifndef DRONE_GATE_MODE_HPP
#define DRONE_GATE_MODE_HPP

#include <string>
#include "drone_gate.hpp"


class DroneGateManager;

class DroneGateMode {

protected:

    DroneGateManager* parent;
    friend DroneGateManager;

public:
    const std::string mode_name;

    DroneGateMode() {}
    DroneGateMode(const std::string mode_name) : mode_name(mode_name) {}
    inline const std::string& get_mode_name() { return this->mode_name; };

    virtual ~DroneGateMode() {}

    virtual void on_gate_pass(const GateId& gate_id, const GateTimestamp& timestamp) {}
    virtual void on_start() {}
    virtual void on_stop() {}
};


#endif