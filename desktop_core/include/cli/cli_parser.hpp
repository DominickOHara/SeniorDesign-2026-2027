#ifndef CLI_PARSER_HPP
#define CLI_PARSER_HPP

#include <queue>
#include <string>
#include <iostream>
#include <sstream>
#include <cstdint>
#include <unordered_map>

#include "cli_operand.hpp"


// tokenizes a string and fetches parameters for flags
class CLICommandParser {

private:

    std::string command_name;
    std::vector<std::string> flag_strings;
    std::vector<std::vector<std::string>> flag_operand_strings;

    // based off of https://www.geeksforgeeks.org/cpp/stringstream-c-applications/
    static std::vector<std::string> tokenize_string(std::string command_string);

    void organize_tokens(std::vector<std::string> tokens);


public:

    void parse_command_string(std::string command_string);
    /**
     * @return a vector of strings of each parameter for the given flag. 
     * If flag no present, returns empty vector
     */
    const std::vector<std::string> get_flag_operand_strings_for_flag(std::string flag) const;
    
    inline const std::vector<std::vector<std::string>>& get_flag_operand_strings() const {
        return flag_operand_strings;
    }

    inline const std::vector<std::string> get_flags() const { return this->flag_strings; }

    inline const std::string get_command_name() const { return this->command_name; }

    void __debug_print();

};


/**
 * Converts a series of strings to individual operands
 */
class CLIOperandParser {

    std::queue<CLIOperandType> operand_types;

public:

    CLIOperandParser() {}

    CLIOperandParser(const std::vector<CLIOperandType> operand_types) {
        for (auto itt : operand_types) { this->operand_types.push(itt); }
    }

    static bool read_string(CLIOperand* ret_operand, const std::string& operand_string);

    static bool read_number(CLIOperand* ret_operand, const std::string& operand_string);

    static bool read_directory(CLIOperand* ret_operand, const std::string& operand_string);

    void add_next_type(const CLIOperandType& type) {
        operand_types.push(type);
    }

    bool next_operand(CLIOperand* ret_operand, const std::string& operand_string);

    bool match(std::vector<CLIOperand>* ret_operands, const std::vector<std::string>& operand_strings);
};



// used to make multiple matches for several different type orderings
class OperandPatternSet {

private:
    std::string name;
    std::unordered_map<std::string, std::vector<CLIOperandType>> operand_patterns;


public:

    OperandPatternSet(const std::unordered_map<std::string, std::vector<CLIOperandType>>& patterns)
     : operand_patterns(patterns) {}


    inline void add_pattern(const std::string& identifier, const std::vector<CLIOperandType>& pattern_types) {
        operand_patterns.insert({identifier, pattern_types});
    }

    bool match(std::vector<CLIOperand>* ret_operands, std::string* ret_identifier, std::vector<std::string> operand_strings) const;
};

#endif