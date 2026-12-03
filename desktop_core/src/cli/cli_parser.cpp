#include "cli/cli_parser.hpp"


    // based off of https://www.geeksforgeeks.org/cpp/stringstream-c-applications/
std::vector<std::string> CLICommandParser::tokenize_string(std::string command_string) {
    std::stringstream ss(command_string);
    std::vector<std::string> command_tokens;
    std::string token;
    while (ss >> token) {
        command_tokens.emplace_back(token);
    }
    return command_tokens;
}


void CLICommandParser::organize_tokens(std::vector<std::string> tokens) {
    
    if (tokens.size() == 0) {
        //todo handle empty command
        return;
    }

    std::size_t i = 0;
    std::size_t flag_index = 0;
    std::string current_token = "";

    // first position is the default flag
    flag_strings.emplace_back("");
    flag_operand_strings.emplace_back(std::vector<std::string>());

    while (tokens.size() > 0) {
        std::string token = tokens.front();
        if (i == 0) {
            command_name = token;
        } else {
            // check if flag
            if (token[0] == '-') {
                //extract flag string
                token = token.substr(1, token.length()-1);
                flag_strings.emplace_back(token);
                flag_operand_strings.emplace_back(std::vector<std::string>());
                flag_index = flag_operand_strings.size()-1;
            } else {
                flag_operand_strings[flag_index].emplace_back(token);
            }

        }
        tokens.erase(tokens.cbegin());
        i++;
    }
}



void CLICommandParser::parse_command_string(std::string command_string) {
    std::vector<std::string> tokens = tokenize_string(command_string);
    organize_tokens(tokens);
}

/**
 * @return a vector of strings of each parameter for the given flag. 
 * If flag no present, returns empty vector
 */
const std::vector<std::string> CLICommandParser::get_flag_operand_strings_for_flag(std::string flag) const {
    std::size_t i = 0;
    for (std::string current_flag : flag_strings) {
        if (flag == current_flag) {
            return flag_operand_strings[i];
        }
        i++;
    }
    return std::vector<std::string>();
}


void CLICommandParser::__debug_print() {
    std::cout << "Command Name: '" << command_name << "'" << std::endl;
    for (auto flag : flag_strings) {
        std::cout << "  - Flag: '" << flag << "' " << std::endl;
        std::cout << "     > ";
        for (auto param_str : get_flag_operand_strings_for_flag(flag)) {
            std::cout << "'" << param_str << "' ";
        }
        std::cout << std::endl;
    }
}


/**
 * Converts a series of strings to individual operands
 */
bool CLIOperandParser::read_string(CLIOperand* ret_operand, const std::string& operand_string) {
    *ret_operand = CLIOperand::new_string(operand_string);
    return true;
}

bool CLIOperandParser::read_number(CLIOperand* ret_operand, const std::string& operand_string) {
    // verify if only numeric
    long number;
    for (auto ch : operand_string) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    number = std::stol(operand_string);
    *ret_operand = CLIOperand::new_number(number);
    return true;
}


bool CLIOperandParser::read_directory(CLIOperand* ret_operand, const std::string& operand_string) {
    // TODO, read directory
    *ret_operand = CLIOperand::new_string(operand_string);
    return true;
}



bool CLIOperandParser::next_operand(CLIOperand* ret_operand, const std::string& operand_string) {
    
    if (operand_types.size() == 0) {
        return false;
    }
    
    CLIOperandType operand_type = operand_types.front();
    operand_types.pop();


    switch (operand_type) {
        case CLIOperandType::NUMBER:
            return read_number(ret_operand, operand_string);
            break;

        case CLIOperandType::STRING:
            return read_string(ret_operand, operand_string);
            break;

        case CLIOperandType::DIRECTORY:
            return read_directory(ret_operand, operand_string);
            break;  
    }

    return false;
}

bool CLIOperandParser::match(std::vector<CLIOperand>* ret_operands, const std::vector<std::string>& operand_strings) {
    for (auto itt : operand_strings) {
        CLIOperand new_operand;
        if (!next_operand(&new_operand, itt)) {
            return false;
        }
        ret_operands->emplace_back(new_operand);
    }

    return operand_types.size() == 0;
}

bool OperandPatternSet::match(std::vector<CLIOperand>* ret_operands, std::string* ret_identifier, std::vector<std::string> operand_strings) const {
    
    std::unordered_map<std::string, CLIOperandParser> parsers;
    
    for (auto itt : operand_patterns) {
        ret_operands->clear();
        CLIOperandParser parser = CLIOperandParser(itt.second);
        if (parser.match(ret_operands, operand_strings)) {
            *ret_identifier = itt.first;
            return true;
        }
    }

    *ret_identifier = "";
    return false;
}
