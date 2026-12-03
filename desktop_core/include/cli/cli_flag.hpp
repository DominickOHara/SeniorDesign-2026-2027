#ifndef CLI_FLAG_HPP
#define CLI_FLAG_HPP

#include <string>
#include <vector>
#include <unordered_map>

#include "cli_operand.hpp"
#include "cli_parser.hpp"
#include "cli_command.hpp"

class CLIFlag {

private:
    std::string flag_string;
    OperandPatternSet operand_pattern_set;


public:
    CLIFlag(const std::string& flag_string, const OperandPatternSet& pattern_set) 
     : flag_string(flag_string), operand_pattern_set(pattern_set) {}
    
    inline const std::string& get_flag_string() const noexcept { return this->flag_string; }

    bool handle_flag(CLICommandSettings* settings, std::vector<std::string> flag_operand_strings) {
        std::vector<CLIOperand> operands;
        std::string pattern_identifier;
        if (operand_pattern_set.match(&operands, &pattern_identifier, flag_operand_strings)) {
            return this->write_settings(settings, operands, pattern_identifier);
        }
        return false;
    }

    virtual bool write_settings(CLICommandSettings* settings, const std::vector<CLIOperand>& operands, const std::string& pattern_identifier) {
        std::cout << "Base class :(" << std::endl;
        return true;
    }

};


class CLIFlagSingleOperand : public CLIFlag {

protected:

    const std::string target_setting;
    
public:
    CLIFlagSingleOperand(
        const std::string& flag_string, 
        const CLIOperandType& type, 
        const std::string& target_setting
    ) : CLIFlag(flag_string, OperandPatternSet({
        {"pattern0", std::vector<CLIOperandType>({type})}
    })), target_setting(target_setting) {}

    virtual bool write_settings(
        CLICommandSettings* settings, 
        const std::vector<CLIOperand>& operands, 
        const std::string& pattern_identifier
    ) override {
        if (pattern_identifier == "pattern0") {
            if (!settings->write(target_setting, operands[0])) {
                return false;
            }
        }
        return true;
    }
};

#define CLI_FLAG_SINGLE(class_name, flag_str, setting_str) class class_name : public CLIFlagSingleOperand{\
    public:\
    class_name() : CLIFlagSingleOperand(flag_str, CLIOperandType::NUMBER, setting_str) {}\
    };\

#endif