#ifndef CLI_COMMAND_HPP
#define CLI_COMMAND_HPP

#include <unordered_map>
#include "cli_command_settings.hpp"
#include "cli_flag.hpp"


class CLICommand {

protected:

    CLICommandSettings* settings;
    std::unordered_map<std::string, CLIFlag*> flags;

    virtual CLICommandSettings* create_settings();

    const std::string command_name;

public:

    CLICommand(const std::string& name, const std::vector<CLIFlag*>& flags);

    virtual ~CLICommand() {}
    
    virtual CLICommand& init();

    bool handle_flags(
        const std::vector<std::string>& flag_strings, 
        const std::vector<std::vector<std::string>>& flag_operand_strings
    );
    

    virtual void execute() const {
        std::cout << "Base cmd exec" << std::endl;
    }

    inline const std::string get_name() { return this->command_name; }
};  

#endif