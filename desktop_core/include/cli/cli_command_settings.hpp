#ifndef CLI_COMMAND_SETTINGS_HPP
#define CLI_COMMAND_SETTINGS_HPP

#include <unordered_map>
#include <algorithm>
#include <iostream>
#include "cli_operand.hpp"


class CLICommandSettings {


private:
    std::unordered_map<std::string, CLIOperand> settings;
    const std::unordered_map<std::string, CLIOperand> default_settings;

public:

    void reset_settings() {
        for (auto pair : default_settings) {
            settings.insert_or_assign(pair.first, pair.second);
        }
    }

    inline bool is_valid_setting(const std::string& setting) {
        return settings.find(setting) != settings.cend();
    };

    CLIOperand read(std::string setting) {
        auto itt = settings.find(setting);
        return (itt != settings.cend()) ? itt->second : CLIOperand();
    }

    bool write(std::string setting, CLIOperand operand) {
        auto itt = settings.find(setting);
        if (itt == settings.cend()) {
            return false;
        }   
        return itt->second.emplace_value(operand);

    }

    CLICommandSettings(
        std::unordered_map<std::string, CLIOperand> default_settings
    ) : default_settings(default_settings)  {
        //reset_settings();
    }
    
    void __debug_print() {
        std::cout << "Settings" << std::endl;
        for (auto pair : default_settings) {
            std::cout << "    > '" << pair.first << "'; Value: "  << pair.second.tostring() << std::endl;
        }
    }
};


#endif 