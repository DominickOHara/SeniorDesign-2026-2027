#ifndef CLI_OPERAND_HPP
#define CLI_OPERAND_HPP

#include <string>
#include <sstream>
#include <variant>

enum class CLIOperandType {
    TYPE_NULL = 0,
    NUMBER,
    STRING,
    DIRECTORY,
};


class CLIOperand {
    
private:

    CLIOperandType value_type;
    std::variant<std::string, long> value;

    // private as these have no error checking
    CLIOperand(const std::string& value, const CLIOperandType& value_type) : value_type(value_type) {
        this->value = value;    
    }

    CLIOperand(const long& value, const CLIOperandType& value_type) : value_type(value_type) {
        this->value = value;
    }

public:

    /**
     * Constructors
     */

    ~CLIOperand() {}

    CLIOperand() : value_type(CLIOperandType::TYPE_NULL) {
        this->value = 0;
    }

    CLIOperand(const long& value) : CLIOperand(value, CLIOperandType::NUMBER) {}
    CLIOperand(const std::string& value) : CLIOperand(value, CLIOperandType::STRING) {}


    CLIOperand(const CLIOperand& other) : value_type(other.value_type) {
        switch(value_type) {
            case CLIOperandType::TYPE_NULL:
                this->value = std::get<long>(other.value);
                break;

            case CLIOperandType::NUMBER:
                this->value = std::get<long>(other.value);
                break;

            case CLIOperandType::STRING:
                this->value = std::get<std::string>(other.value);
                break;

            case CLIOperandType::DIRECTORY:
                this->value = std::get<std::string>(other.value);
                break;
        }
    }

    CLIOperand& operator= (const CLIOperand& other) {
        value_type = other.value_type;
        switch(other.value_type) {
            case CLIOperandType::TYPE_NULL:
                this->value = std::get<long>(other.value);
                break;

            case CLIOperandType::NUMBER:
                this->value = std::get<long>(other.value);
                break;

            case CLIOperandType::STRING:
                this->value = std::get<std::string>(other.value);
                break;

            case CLIOperandType::DIRECTORY:
                this->value = std::get<std::string>(other.value);
                break;
        }
        return *this;
    }


    inline static CLIOperand new_string(const std::string& value) {
        return CLIOperand(value, CLIOperandType::STRING);
    }


    inline static CLIOperand new_number(const long& value) {
        return CLIOperand(value, CLIOperandType::NUMBER);
    }

    
    inline static CLIOperand new_directory(const std::string& value) {
        return CLIOperand(value, CLIOperandType::DIRECTORY);
    }

    inline static const CLIOperand new_string_const(const std::string& value) {
        return CLIOperand(value, CLIOperandType::STRING);
    }


    inline static const CLIOperand new_number_const(const long& value) {
        return CLIOperand(value, CLIOperandType::NUMBER);
    }

    
    inline static const CLIOperand new_directory_const(const std::string& value) {
        return CLIOperand(value, CLIOperandType::DIRECTORY);
    }

    bool emplace_value(const CLIOperand& other) {
        if (value_type != other.value_type) {
            return false;
        }
        value = other.value;
        return true;
    }
    
    /**
     * type
     */

    inline const CLIOperandType& get_type() const noexcept { return this->value_type; }

    
    const std::string tostring() const {
        std::stringstream ss;
        ss << "CLIOperand(";
        switch(value_type) {
            case CLIOperandType::TYPE_NULL:
                ss << "NULL:<NULL>";
                break;

            case CLIOperandType::NUMBER:
                ss << "NUMBER:" << std::get<long>(value);
                break;

            case CLIOperandType::STRING:
                ss << "STRING:\"" << std::get<std::string>(value) << "\"";
                break;

            case CLIOperandType::DIRECTORY:
                ss << "DIRECTORY:\"" << std::get<std::string>(value) << "\"";
                break;
        }
        ss << ")";
        return ss.str();
    } 
    /**
     * Query functions
     * sets value and returns true if it is of a valid type, otherwise, returns false.
     * 
     */

    inline bool queryNumber(long* ret_number) const {
        if (value_type == CLIOperandType::NUMBER) {
            *ret_number = std::get<long>(value);
            return true;
        }
        return false;
    };

    inline bool queryString(std::string* ret_string) const {
        if (value_type == CLIOperandType::STRING) {
            *ret_string = std::get<std::string>(value);
            return true;
        }
        return false;
    };

    inline bool queryDirectory(std::string* ret_directory) const {
        if (value_type == CLIOperandType::DIRECTORY) {
            *ret_directory = std::get<std::string>(value);
            return true;
        }
        return false;
    };

};





#endif 