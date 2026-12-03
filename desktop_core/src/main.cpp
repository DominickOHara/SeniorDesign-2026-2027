
#include <iostream>
#include <fstream>
#include "cli/cli_parser.hpp"
#include "cli/cli.hpp"
#include "cli/commands/setmode.hpp"
#include "cli/commands/startmode.hpp"
#include "cli/commands/stopmode.hpp"
#include "cli/commands/test.hpp"
#include "cli/commands/addgate.hpp"
#include "cli/commands/adddrone.hpp"
#include "cli/commands/startgate.hpp"
#include "cli/commands/endgate.hpp"
#include <exception>
#include "net/api.hpp"

#include "app.hpp"


int main(int argc, char* argv[]) {

    bool debug = false;
    std::queue<std::string> cmd_queue;

    if (argc >= 2) {
        std::size_t infile_index = 0;
        if (std::string(argv[1]) == "--debug") {
            debug = true;
            if (argc >= 3) {
                infile_index=3;
            }
        } else {
            infile_index=1;
        }
        if (infile_index > 0) {
            std::string file_name = std::string(argv[infile_index]);
                std::ifstream input_file;
                std::cout << file_name << std::endl;
                input_file.open(file_name);
                std::string line;
                while (std::getline(input_file, line)) {
                    cmd_queue.push(line);
                    if (debug) { 
                        std::cout << "inputted cmd " << line << std::endl;
                    }
                }
        }
    }

    const std::string VERSION = "1.0.0_prealpha";
    if (!debug) {
        // text generated from https://www.asciiart.eu/text-to-ascii-art
        std::cout << " ___________ _ _       _     _   " << std::endl;
        std::cout << "/  ___|  ___| (_)     | |   | |  " << std::endl;
        std::cout << "\\ `--.| |_  | |_  __ _| |__ | |_ " << std::endl;
        std::cout << " `--. \\  _| | | |/ _` | '_ \\| __|" << std::endl;
        std::cout << "/\\__/ / |   | | | (_| | | | | |_ " << std::endl;
        std::cout << "\\____/\\_|   |_|_|\\__, |_| |_|\\__|" << std::endl;
        std::cout << "                  __/ |          " << std::endl;
        std::cout << "                 |___/           " << std::endl;
        std::cout << "=======================================" << std::endl;
        std::cout << "ScrappyFlight - " << VERSION << std::endl;
        std::cout << "=======================================" << std::endl;
        std::cout << "type 'exit' to exit program..." << std::endl;
    } else {
        std::cout << "ScrappyFlight - " << VERSION << "; cmd 'exit' to exit..." << std::endl;
    }

    CLI* cli = new CLI;
    API* api = new API;

    DroneGateManager* gate_manager = new DroneGateManager();
    DroneManager* drone_manager = new DroneManager();

    // register api commands
    api->register_command(new APICommandGetTimestamp(gate_manager));
    api->register_command(new APICommandGetGate(gate_manager));
    api->register_command(new APICommandGetDrone(drone_manager));

    // register commands
    cli->register_command(&(new CLICmdTest(api, gate_manager))->init());
    cli->register_command(&(new CLICmdSetMode(gate_manager))->init());
    cli->register_command(&(new CLICmdStartMode(gate_manager))->init());
    cli->register_command(&(new CLICmdStopMode(gate_manager))->init());
    cli->register_command(&(new CLICmdAddGate(gate_manager))->init());
    cli->register_command(&(new CLICmdStartGate(gate_manager))->init());
    cli->register_command(&(new CLICmdEndGate(gate_manager))->init());
    cli->register_command(&(new CLICmdAddDrone(drone_manager))->init());
    
    while (true) {
        std::string input_str;// = "setmode -target_gate 15";
        if (cmd_queue.size() > 0) {
            input_str = cmd_queue.front();
            std::cout << input_str << std::endl;
            cmd_queue.pop();
        } else {
            std::getline(std::cin, input_str);
        }
        if (input_str == "exit") {
            break;
        }
        CLICommandParser* parser = new CLICommandParser();
        parser->parse_command_string(input_str);
        if (debug) { 
            std::cout << "inputted cmd: " << input_str << std::endl;
            parser->__debug_print();
         }
        delete parser;
        try {
            cli->execute_command_string(input_str);
        } catch(std::exception excp) {
            std::cout << "Error: " << excp.what() << std::endl;
        }
    }
    // run command: 

     
    
    
    
    
    
    

    // setstart -gate 0
    // setend -gate 1
    
    // setmode -mode timetrial -runs 10 -trials 10
    // startmode
    // ... ... send in buffer data
    // endmode -> displays all data for gate (current)

    // setmode -mode calibrate -gate 0 
    // startmode

    // ... send data into buffer

    // endmode -> displays calibrated data


    return 0;
}