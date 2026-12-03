#ifndef DRONE_GATE_HPP
#define DRONE_GATE_HPP

#include <cstdint>
#include <vector>
#include <iostream>

typedef std::uint8_t GateId;




struct GateTimestamp {
    uint32_t drone_id;
    long usec;
};



class DroneGate {

private:

    std::vector<GateTimestamp> timestamps;

public:
    const GateId gate_id;
    DroneGate(GateId gate_id) : gate_id(gate_id) {}

    void add_timestamp(const GateTimestamp& timestamp) {
        timestamps.emplace_back(timestamp);
    }

    void display() {
        std::cout << "gate::" << (int)gate_id << std::endl;
    }
};



#endif