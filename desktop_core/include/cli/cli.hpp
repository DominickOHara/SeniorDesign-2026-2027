#ifndef CLI_HPP
#define CLI_HPP


#include "cli_command.hpp"
#include "cli_parser.hpp"


class CLI {

private:
    std::unordered_map<std::string, CLICommand*> commands;


public:
    void register_command(CLICommand* command) {
        commands.insert(std::make_pair(command->get_name(), command));
    }

    void execute_command_string(std::string command_string) {
        CLICommandParser* parser = new CLICommandParser;
        parser->parse_command_string(command_string);

        CLICommand* command = nullptr;
        // get command
        auto command_itt = commands.find(parser->get_command_name());
        if (command_itt != commands.cend()) {
            command = command_itt->second;
        }

        if (command == nullptr) {
            std::cout << "Invalid command, command '" << parser->get_command_name() << "' is not a command." << std::endl;
            return;
        }

        if (!command->handle_flags(parser->get_flags(), parser->get_flag_operand_strings())) {
            std::cout << "Invalid flags present or invalid operands" << std::endl;
        }

        delete parser;
        command->execute();

    }
};

#endif