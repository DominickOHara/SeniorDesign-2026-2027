#include "cli/commands/test.hpp"


#include <time.h>



inline void write_gate_timestamp(API* api_inst, std::uint8_t* buffer, DroneId drone_id, GateId gate_id, long timestamp_usec) {
    std::uint8_t cmd_code = APICommandGetTimestamp::COMMAND_CODE;
    Serializable::write8(buffer, 512, 0, &cmd_code);
    Serializable::write8(buffer, 512, 1, &gate_id);
    Serializable::write64(buffer, 512, 2, (std::uint64_t*)&timestamp_usec);
    Serializable::write32(buffer, 512, 10, (std::uint32_t*)&drone_id);
    api_inst->set_buffer(buffer, 512);
    api_inst->execute_command();
}


static int _last_gate = 0;
static int _last_drone = 0;
static int _last_rfreq = 5000;

void CLICmdTest::execute() const {

    std::string type_str;

    if (
        settings->read("type").queryString(&type_str)
    ) {

        std::uint8_t buffer[512];

        if (type_str == "api_add_gate") {
            std::cout << " > Writing to API buffer to add gate" << std::endl;
            std::uint8_t cmd_code = APICommandGetGate::COMMAND_CODE;
            std::uint8_t gate_id = _last_gate;
            _last_gate++;
            Serializable::write8(buffer, 512, 0, &cmd_code);
            Serializable::write8(buffer, 512, 1, &gate_id);
            api_inst->set_buffer(buffer, 512);
            api_inst->execute_command();

        } else if (type_str == "api_add_drone") {
            std::cout << " > Writing to API buffer to add drone" << std::endl;

            std::uint8_t cmd_code = APICommandGetDrone::COMMAND_CODE;
            std::uint32_t drone_id = _last_drone;
            long rfreq = _last_rfreq;
            _last_rfreq += 5000;
            _last_drone++;
            Serializable::write8(buffer, 512, 0, &cmd_code);
            Serializable::write32(buffer, 512, 1, (std::uint32_t*)&drone_id);
            Serializable::write64(buffer, 512, 5, (std::uint64_t*)&rfreq);
            api_inst->set_buffer(buffer, 512);
            api_inst->execute_command();


        } else if (type_str == "api_gate_pass_start") {
            std::cout << " > Writing to API for drone pass starting gate." << std::endl;
            GateId start_id = gate_manager_instance->get_start_gate_id();
            long timestamp_usec = time(NULL);
            std::uint32_t drone_id = 0;            
            write_gate_timestamp(api_inst, buffer, drone_id, start_id, timestamp_usec);

        } else if (type_str == "api_gate_pass_end") {
            std::cout << " > Writing to API for drone pass ending gate." << std::endl;
            GateId end_id = gate_manager_instance->get_end_gate_id();
            long timestamp_usec = time(NULL);
            std::uint32_t drone_id = 0;            
            write_gate_timestamp(api_inst, buffer, drone_id, end_id, timestamp_usec);

        }


    }
}