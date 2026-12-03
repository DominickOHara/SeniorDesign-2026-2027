#ifndef API_HPP
#define API_HPP

#include <cstdint>
#include <string>
#include <unordered_map>

struct Serializable {

    static bool read8(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint8_t* ret_data) {
        *ret_data = buffer[ptr];
        return true;
    }

    static bool read16(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint16_t* ret_data) {
        std::uint8_t* data_ptr = (uint8_t*)(ret_data);
        for (size_t i = 0; i < 2; i++) {
            data_ptr[i] = buffer[ptr+i];
        }
        return true;
    }

    static bool read32(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint32_t* ret_data) {
        std::uint8_t* data_ptr = (uint8_t*)(ret_data);
        for (size_t i = 0; i < 4; i++) {
            data_ptr[i] = buffer[ptr+i];
        }
        return true;
    }

    static bool read64(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint64_t* ret_data) {
        std::uint8_t* data_ptr = (uint8_t*)(ret_data);
        for (size_t i = 0; i < 8; i++) {
            data_ptr[i] = buffer[ptr+i];
        }
        return true;
    }



    static bool write8(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint8_t* data) {
        buffer[ptr] = data[0];
        return true;
    }

    static bool write16(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint16_t* data) {
        std::uint8_t* mem = (std::uint8_t*)data;
        for (size_t i = 0; i < 2; i++) {
            buffer[ptr+i] = mem[i];
        }
        return true;
    }

    static bool write32(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint32_t* data) {
        std::uint8_t* mem = (std::uint8_t*)data;
        for (size_t i = 0; i < 4; i++) {
            buffer[ptr+i] = mem[i];
        }
        return true;
    }

    static bool write64(std::uint8_t* buffer, std::size_t buffer_size, std::size_t ptr, std::uint64_t* data) {
        std::uint8_t* mem = (std::uint8_t*)data;
        for (size_t i = 0; i < 8; i++) {
            buffer[ptr+i] = mem[i];
        }
        return true;
    }

};



class APICommand {

public:

    const uint8_t command_code;

    APICommand(const uint8_t& command_code) : command_code(command_code) {}
    virtual ~APICommand() {}

    virtual bool serialize(std::uint8_t* buffer, const std::size_t& buffer_size, Serializable** ret_data) { return true; }   
    virtual void deserialize(Serializable* data, std::uint8_t** buffer, const std::size_t& buffer_size) {}   
    virtual void execute(Serializable* data) {}

};


class APICommandGetTimestamp : public APICommand {

private:

    struct __data : public Serializable {        
        uint64_t timestamp;
        uint32_t drone;
        uint8_t gate_id;
    };

    DroneGateManager* gate_manager_instance;

public:

    static const std::uint8_t COMMAND_CODE = 0x01;

    APICommandGetTimestamp(DroneGateManager* gate_manager_instance) : APICommand(0x01) {
        this->gate_manager_instance = gate_manager_instance;
    }

    virtual bool serialize(std::uint8_t* buffer, const std::size_t& buffer_size, Serializable** ret_data) override {
        __data* data = new __data;
        data->read8(buffer, buffer_size, 0, &data->gate_id);
        data->read64(buffer, buffer_size, 1, &data->timestamp);
        data->read32(buffer, buffer_size, 9, &data->drone);
        *ret_data = data;
        return true;
    }

    virtual void execute(Serializable* data) override {
        __data* data_converted = (__data*)(data);
        long timestamp = data_converted->timestamp;
        DroneId drone_id = data_converted->drone;
        DroneGate* gate = gate_manager_instance->get_gate(data_converted->gate_id);
        if (gate == nullptr) {
            std::cout << " (!) Invalid gate; gate::" << (int)data_converted->gate_id << " does not exist" << std::endl;
            return;
        }
        gate->add_timestamp({data_converted->drone, timestamp});
        gate_manager_instance->on_gate_pass(drone_id, {data_converted->drone, timestamp});
    }
};  


class APICommandGetGate : public APICommand {

private:

    struct __data : public Serializable {        
        uint8_t gate_id;
    };

    DroneGateManager* gate_manager_instance;

public:

    static const std::uint8_t COMMAND_CODE = 0x02;

    APICommandGetGate(DroneGateManager* gate_manager_instance) : APICommand(0x02) {
        this->gate_manager_instance = gate_manager_instance;
    }

    virtual bool serialize(std::uint8_t* buffer, const std::size_t& buffer_size, Serializable** ret_data) override {
        __data* data = new __data;
        data->read8(buffer, buffer_size, 0, &data->gate_id);
        *ret_data = data;
        return true;
    }

    virtual void execute(Serializable* data) override {
        __data* data_converted = (__data*)(data);
        uint8_t gate_id = data_converted->gate_id;
        GateId gate_id_real = gate_id;
        gate_manager_instance->add_gate(new DroneGate(gate_id_real));
        gate_manager_instance->display_gates();
    }
};  



class APICommandGetDrone : public APICommand {

private:

    struct __data : public Serializable {        
        uint32_t drone_id;
        uint64_t rfreq;
    };

    DroneManager* drone_manager_instance;

public:

    static const std::uint8_t COMMAND_CODE = 0x03;

    APICommandGetDrone(DroneManager* drone_manager_instance) : APICommand(0x03) {
        this->drone_manager_instance = drone_manager_instance;
    }

    virtual bool serialize(std::uint8_t* buffer, const std::size_t& buffer_size, Serializable** ret_data) override {
        __data* data = new __data;
        data->read32(buffer, buffer_size, 0, &data->drone_id);
        data->read64(buffer, buffer_size, 4, &data->rfreq);
        *ret_data = data;
        return true;
    }

    virtual void execute(Serializable* data) override {
        __data* data_converted = (__data*)(data);
        uint32_t drone_id = data_converted->drone_id;
        long rfreq = long(data_converted->rfreq);
        DroneId drone_id_real = drone_id;
        Drone* drone_inst = new Drone(drone_id_real);
        drone_inst->set_raceband_frequency(rfreq);
        drone_manager_instance->add_drone(drone_inst);
        drone_manager_instance->display_drones();
    }
};  


class API {


private:

    std::unordered_map<std::uint8_t, APICommand*> commands;
    std::uint8_t buffer[512];

public:

    void register_command(APICommand* cmd) {
        commands.insert({cmd->command_code, cmd});
    }
    

    void set_buffer(std::uint8_t* buffer, std::size_t buffer_size) {
        for (std::size_t i = 0; i < 512; i++) {
            this->buffer[i] = 0;
        }
        for (std::size_t i = 0; i < buffer_size; i++) {
            this->buffer[i] = buffer[i];
        }
    }

    void execute_command() {
        // read command
        std::uint8_t command_id = buffer[0];

        // fetch command
        APICommand* cmd;
        auto cmd_itt = commands.find(command_id);
        if (cmd_itt != commands.cend()) {
            cmd = cmd_itt->second;
        }

        std::uint8_t* data_buffer = buffer+1;
        std::size_t data_buffer_size = 511;

        Serializable* data;
        cmd->serialize(data_buffer, data_buffer_size, &data);
        cmd->execute(data);
    }
};



#endif