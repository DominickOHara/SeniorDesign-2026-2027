#include "cli/cli_command.hpp"
#include "cli/cli_command_settings.hpp"
#include "cli/cli_flag.hpp"



CLICommandSettings* CLICommand::create_settings() {
    return new CLICommandSettings({});
}


CLICommand::CLICommand(const std::string& name, const std::vector<CLIFlag*>& flags) : command_name(name) {
    for (auto flag : flags) {
        this->flags.insert({flag->get_flag_string(), flag});
    }
}

CLICommand& CLICommand::init() {
    settings = this->create_settings();
    settings->reset_settings();
    return *this;
}

bool CLICommand::handle_flags(const std::vector<std::string>& flag_strings, const std::vector<std::vector<std::string>>& flag_operand_strings) {
    settings->reset_settings();
    for (std::size_t i = 0; i < flag_strings.size(); i++) {
        if (i == 0) {
            if (flag_strings[i] != "") {
                return false;
            }
        } else {
            auto flag_itt = flags.find(flag_strings[i]);
            if (flag_itt == flags.cend()) {
                return false;
            }
            if(!flag_itt->second->handle_flag(settings, flag_operand_strings[i])) {
                return false;
            }
        }
    }
    return true;
}

