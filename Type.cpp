// Type.cpp //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef TYPE
#define TYPE

#include "Type.h"

// class Type //
Type::Type() {}
Type::Type(std::string t) : type(t) {}

void Type::setType(std::string t) { type = t; }
std::string Type::getType() { return type; }


// class Integer //
Integer::Integer() : Type(CONSTANT_VALUES::defaultIntegerType) {}

std::string Integer::getDefaultType() { return CONSTANT_VALUES::defaultIntegerType; }

std::pair<std::variant<int, float, const char*, long long>, int> Integer::getValidValue(std::vector<std::string> value) {
    if (value.size() == 1) {
        std::string valueToCheck = value.at(0);
        bool isValidInteger = true;

        for (char character : valueToCheck) {
            if (character < 48 || character > 57) {
                isValidInteger = false;
            }
        }

        if (isValidInteger) {
            return {std::stoi(valueToCheck), CONSTANT_VALUES::VALID};
        }

        else if (valueToCheck == "false") {
            return {0, CONSTANT_VALUES::UNKNOWN};
        }
        
        else if (valueToCheck == "true") {
            return {1, CONSTANT_VALUES::UNKNOWN};
        }

        else if ((valueToCheck.front() == '\"' || valueToCheck.front() == '\'') && (valueToCheck.back() == '\"' || valueToCheck.back() == '\'')) {
            return {std::stoi(valueToCheck.substr(1, valueToCheck.size() - 2)), CONSTANT_VALUES::UNKNOWN};
        }
    }

    return {NULL, CONSTANT_VALUES::INVALID};
}


// class Boolean //
Boolean::Boolean() : Type(CONSTANT_VALUES::defaultBooleanType) {}

std::string Boolean::getDefaultType() { return CONSTANT_VALUES::defaultBooleanType; }

std::pair<std::variant<int, float, const char*, long long>, int> Boolean::getValidValue(std::vector<std::string> value) {
    if (value.size() == 1) {
        std::string valueToCheck = value.at(0);
        bool isValidInteger = true;

        for (char character : valueToCheck) {
            if (character < 48 || character > 57) {
                isValidInteger = false;
            }
        }

        if (valueToCheck == "false") {
            return {MODE::FALSE, CONSTANT_VALUES::VALID};
        }
        
        else if (valueToCheck == "true") {
            return {MODE::TRUE, CONSTANT_VALUES::VALID};
        }

        else if (isValidInteger) {
            if (std::stoi(valueToCheck) == MODE::FALSE) {
                return {MODE::FALSE, CONSTANT_VALUES::UNKNOWN};
            }

            else {
                return {MODE::TRUE, CONSTANT_VALUES::UNKNOWN};
            }
        }

        else if ((valueToCheck.front() == '\"' || valueToCheck.front() == '\'') && (valueToCheck.back() == '\"' || valueToCheck.back() == '\'')) {
            return {MODE::TRUE, CONSTANT_VALUES::UNKNOWN};
        }
    }

    return {NULL, CONSTANT_VALUES::INVALID};
}


// class String //
String::String() : Type(CONSTANT_VALUES::defaultStringType) {}

std::string String::getDefaultType() { return CONSTANT_VALUES::defaultStringType; }

std::pair<std::variant<int, float, const char*, long long>, int> String::getValidValue(std::vector<std::string> value) {
    if (value.size() == 1) {
        std::string valueToCheck = value.at(0);
        
        if ((valueToCheck.front() == '\"' || valueToCheck.front() == '\'') && (valueToCheck.back() == '\"' || valueToCheck.back() == '\'')) {
            char* stringValue = new char[valueToCheck.size() - 2];
            std::strcpy(stringValue, valueToCheck.substr(1, valueToCheck.size() - 2).c_str());
            return {stringValue, CONSTANT_VALUES::VALID};
        }
    }

    return {NULL, CONSTANT_VALUES::INVALID};
}


// Global Methods //
Type* findType(std::string word) {
    for (Type* type : TYPES) {
        if (type -> getType() == word || type -> getDefaultType() == word) {
            return type;
        }
    }

    return nullptr;
}

#endif
