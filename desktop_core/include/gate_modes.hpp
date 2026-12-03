#ifndef GATE_MODES_HPP
#define GATE_MODES_HPP

#include "drone_gate_mode.hpp"



class DroneGateModeCalibrate : public DroneGateMode {
public:
    DroneGateModeCalibrate();
    virtual ~DroneGateModeCalibrate() {};
    
    virtual void on_start() override;
    virtual void on_stop() override;
};

class DroneGateModeTimeTrial : public DroneGateMode {

private:

    int trials = 0;
    int runs = 0;

    int current_runs = 0;
    int current_trials = 0;

    GateTimestamp last_timestamp = {0, 0};

public:

    DroneGateModeTimeTrial();
    virtual ~DroneGateModeTimeTrial() {};

    virtual void on_start() override;
    virtual void on_stop() override ;
    virtual void on_gate_pass(const GateId& gate_id, const GateTimestamp& timestamp) override;

    inline void set_trials(int trials) {this->trials = trials;}
    inline void set_runs(int runs) {this->runs = runs;}
    inline const int get_trials() { return this->trials; }
    inline const int get_runs() { return this->runs; }

    void reset_trials();

};

#endif