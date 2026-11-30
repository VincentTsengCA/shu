// globals.h //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef GLOBALS_H
#define GLOBALS_H

#include <iostream>
#include <vector>
#include <ctime>
#include <fstream>
#include <filesystem>
#include <string>
#include <algorithm>
#include <cstring>

class Variable;

namespace RUNTIME_VALUES {
    std::string currentFilename = "";
    int currentLineNumber = 0;
    std::string currentActualLine = "";

    std::vector<Variable*> globalVariables = {};
    std::vector<Variable*> globalFunctions = {};

    void RESET_VALUES();
}

namespace CONSTANT_VALUES {
    const std::string fileExtension = ".shu";

    const std::string defaultIntegerType = "int";
    const std::string defaultBooleanType = "bool";
    const std::string defaultFloatType = "float";
    const std::string defaultStringType = "string";
    
    const std::string falseString = "false";
    const std::string trueString = "true";
    const std::string nullString = "null";
    
    enum invalidWordCodes {
        VALID = 0,
        INVALID = 1,
        UNKNOWN = 2
    };
}

std::string getLineString(std::vector<std::string> line);

std::string getStringWithSpecialCharacters(std::string string);

#endif
