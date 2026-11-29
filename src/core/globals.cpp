// globals.cpp //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef GLOBALS
#define GLOBALS

#include "core/globals.h"

void RUNTIME_VALUES::RESET_VALUES() {
    currentFilename = "";
    currentLineNumber = 0;
    currentActualLine = "";
    globalVariables = {};
    globalFunctions = {};
}

std::string getLineString(std::vector<std::string> line) {
    std::string syntax = "";
    
    for (std::string word : line) {
        syntax += word + " ";
    }

    if (syntax.back() == ' ') {
        syntax.erase(syntax.size() - 1);
    }

    return syntax;
}

std::string getStringWithSpecialCharacters(std::string string) {
    std::string newString = "";
    bool nextCharacterIsSpecial = false;

    for (char character : string) {
        if (nextCharacterIsSpecial) {
            if (character == 'n') {
                newString += '\n';
            }

            else if (character == 't') {
                newString += '\t';
            }

            nextCharacterIsSpecial = false;
            continue;
        }

        if (character == '\\') {
            nextCharacterIsSpecial = true;
        }

        else {
            newString += character;
        }
    }

    return newString;
}

#endif
