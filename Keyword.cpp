// Keyword.cpp //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef KEYWORD
#define KEYWORD

#include "Keyword.h"
#include "Variable.h"

// class Keyword //
void Keyword::setType(std::string t) { *type = t; }
void Keyword::setTypePtr(std::string* t) { type = t; }

std::string Keyword::getType() { return *type; }
std::string* Keyword::getTypePtr() { return type; }


// class If //
If::If(std::string* t) { setTypePtr(t); }

Keyword* If::init() { return new If(type); }

void If::run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    bool ifKeywordFound = false;
    
    for (std::string word : line) {
        if (word == *type) {
            if (!ifKeywordFound) {
                ifKeywordFound = true;
            }

            else {
                SyntaxError error = SyntaxError(RUNTIME_VALUES::currentFilename, RUNTIME_VALUES::currentLineNumber, getLineString(line));
                error.throwError();
                break;
            }
        }
    }
}


// class Loop //
Loop::Loop(std::string* t) { setTypePtr(t); }

Keyword* Loop::init() { return new Loop(type); }

void Loop::run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    bool loopKeywordFound = false;
    
    for (std::string word : line) {
        if (word == *type) {
            if (!loopKeywordFound) {
                loopKeywordFound = true;
            }

            else {
                SyntaxError error = SyntaxError(RUNTIME_VALUES::currentFilename, RUNTIME_VALUES::currentLineNumber, getLineString(line));
                error.throwError();
                break;
            }
        }
    }
}


// class Rename //
Rename::Rename(std::string* t) { setTypePtr(t); }

Keyword* Rename::init() { return new Rename(type); }

void Rename::run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    if (indexFound + 3 < line.size()) {
        Keyword* keywordToRename = findKeyword(line.at(indexFound + 1));
        Type* typeToRename = findType(line.at(indexFound + 1));
        
        bool renameNotAlreadyTaken = findKeyword(line.at(indexFound + 3)) == nullptr && findType(line.at(indexFound + 3)) == nullptr && keywordToRename -> getType() != "$";
        
        if (line.at(indexFound + 2) == "as" && renameNotAlreadyTaken) {
            invalidWordIndexes.at(indexFound + 2) = CONSTANT_VALUES::VALID;
            invalidWordIndexes.at(indexFound + 3) = CONSTANT_VALUES::VALID;

            if (keywordToRename != nullptr) {
                invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::VALID;
                keywordToRename -> setType(line.at(indexFound + 3));
            }

            else if (typeToRename != nullptr) {
                invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::VALID;
                typeToRename -> setType(line.at(indexFound + 3));
            }

            else {
                /////////RenameError
            }
        }

        else {
            invalidWordIndexes.at(indexFound) = CONSTANT_VALUES::INVALID;
        }
    }

    else {
        SyntaxError error = SyntaxError(RUNTIME_VALUES::currentFilename, RUNTIME_VALUES::currentLineNumber, getLineString(line));
        error.throwError();
    }
}


// class Import //
Import::Import(std::string* t) { setTypePtr(t); }

Keyword* Import::init() { return new Import(type); }

void Import::run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    if (indexFound + 3 < line.size()) {
        
    }
    
    else if (indexFound + 1 < line.size()) {

    }
}


// class Include //
Include::Include(std::string* t) { setTypePtr(t); }

Keyword* Include::init() { return new Include(type); }

void Include::run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    
}


// class SpecialKeyword //
SpecialKeyword::SpecialKeyword(std::string* t) { setTypePtr(t); }

Keyword* SpecialKeyword::init() { return new SpecialKeyword(type); }

void SpecialKeyword::run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    if (indexFound + 1 < line.size()) {
        std::string specialKeywordMode = line.at(indexFound + 1);

        invalidWordIndexes.at(indexFound) = CONSTANT_VALUES::VALID;
        invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::VALID;

        // standard output
        if (specialKeywordMode == ">") {
            bool nextWordMustBeSeparator = false;

            for (int i = indexFound + 2; i < line.size(); i++) {
                invalidWordIndexes.at(i) = CONSTANT_VALUES::VALID;

                if (nextWordMustBeSeparator) {
                    if (line.at(i) != "," && line.at(i) != "+") {
                        invalidWordIndexes.at(i) = CONSTANT_VALUES::INVALID;
                    }

                    nextWordMustBeSeparator = false;
                    continue;
                }

                if (findVariable(line.at(i)) != nullptr) {
                    Variable* variable = findVariable(line.at(i));

                    switch (variable -> getValue().index()) {
                        case CONSTANT_VALUES::VARIANT_INT:
                            if (variable -> getCurrentType() -> getDefaultType() == CONSTANT_VALUES::defaultIntegerType) {
                                std::cout << std::get<int>(variable -> getValue());
                            }

                            else if (variable -> getCurrentType() -> getDefaultType() == CONSTANT_VALUES::defaultBooleanType) {
                                bool variableValue = std::get<int>(variable -> getValue());

                                if (variableValue == Boolean::FALSE) {
                                    std::cout << CONSTANT_VALUES::falseString;
                                }

                                else {
                                    std::cout << CONSTANT_VALUES::trueString;
                                }
                            }

                            break;
                        
                        case CONSTANT_VALUES::VARIANT_FLOAT:
                            
                            break;
                        
                        case CONSTANT_VALUES::VARIANT_CHAR_PTR:
                            std::cout << std::get<const char*>(variable -> getValue());
                            break;
                        
                        case CONSTANT_VALUES::VARIANT_NULL:
                            std::cout << CONSTANT_VALUES::nullString;
                            break;
                        
                        default:
                            break;
                    }

                    nextWordMustBeSeparator = true;
                }

                else if ((line.at(i).front() == '\"' || line.at(i).front() == '\'') && (line.at(i).back() == '\"' || line.at(i).back() == '\'')) {
                    std::cout << getStringWithSpecialCharacters(line.at(i).substr(1, line.at(i).size() - 2));
                }
            }
        }

        // randomization
        else if (specialKeywordMode == "?") {
            bool nextWordMustBeSeparator = false;
            
            std::variant<int, float, long long> from = NULL;
            std::variant<int, float, long long> to = NULL;
            
            for (int i = indexFound + 2; i < line.size(); i++) {
                invalidWordIndexes.at(i) = CONSTANT_VALUES::VALID;

                if (nextWordMustBeSeparator) {
                    if (line.at(i) != ",") {
                        invalidWordIndexes.at(i) = CONSTANT_VALUES::INVALID;
                    }

                    nextWordMustBeSeparator = false;
                    continue;
                }

                if (findVariable(line.at(i)) != nullptr) {
                    Variable* variable = findVariable(line.at(i));

                    switch (variable -> getValue().index()) {
                        case CONSTANT_VALUES::VARIANT_INT:
                            if (from.index() == 2) {
                                from = std::get<int>(variable -> getValue());
                            }

                            else {
                                to = std::get<int>(variable -> getValue());
                            }

                            break;
                        
                        case CONSTANT_VALUES::VARIANT_FLOAT:

                            break;
                        
                        default:
                            invalidWordIndexes.at(i) = CONSTANT_VALUES::INVALID;
                            break;
                    }

                    nextWordMustBeSeparator = true;
                }

                else {
                    ///////////else if (isValidNumber)
                }
            }

            rand() % std::get<int>(from) + std::get<int>(to); ////////returns this
        }

        else {
            invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::INVALID;
        }
    }
}


// Global Methods //
Keyword* findKeyword(std::string word) {
    for (Keyword* keyword : KEY_WORDS) {
        if (keyword -> getType() == word) {
            return keyword;
            break;
        }
    }

    return nullptr;
}

#endif
