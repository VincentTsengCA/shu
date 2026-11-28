// Variable.cpp //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef VARIABLE
#define VARIABLE

#include "Variable.h"

// class Variable //
Variable::Variable() {}
Variable::Variable(std::string n, std::vector<Type*> t) : name(n), types(t) {}
Variable::Variable(std::string n, std::vector<Type*> t, int v) : Variable(n, t) { setValue(v); }
Variable::Variable(std::string n, std::vector<Type*> t, float v) : Variable(n, t) { setValue(v); }
Variable::Variable(std::string n, std::vector<Type*> t, const char* v) : Variable(n, t) { setValue(v); }
Variable::Variable(std::string n, std::vector<Type*> t, long long v) : Variable(n, t) { setValue(v); }

Variable::~Variable() { setValue(NULL); }

void Variable::setName(std::string n) { name = n; }
void Variable::setTypes(std::vector<Type*> t) { types = t; }
void Variable::setValue() {
    if (currentType -> getDefaultType() == CONSTANT_VALUES::defaultStringType) {
        delete value.stringValue;
    }
}

void Variable::setValue(int v) { setValue(); value.intValue = v; setNull(false); }
void Variable::setValue(float v) { setValue(); value.floatValue = v; setNull(false); }
void Variable::setValue(const char* v) { setValue(); value.stringValue = v; setNull(false); }
void Variable::setValue(long long v) { setValue(); value.nullValue = v; setNull(true); }

void Variable::setNull(bool b) { isNullValue = b; }

std::string Variable::getName() { return name; }
std::vector<Type*> Variable::getTypes() { return types; }
Type* Variable::getCurrentType() { return currentType; }

int Variable::getIntValue() { return value.intValue; }
float Variable::getFloatValue() { return value.floatValue; }
const char* Variable::getStringValue() { return value.stringValue; }
long long Variable::getNullValue() { return value.nullValue; }

bool Variable::isTemp() { return name.empty(); }
bool Variable::isNull() { return isNullValue; }

void Variable::run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    name = line.at(indexFound - 1);
    int typesEndBracketIndex = -1;

    invalidWordIndexes.at(indexFound) = CONSTANT_VALUES::VALID;
    invalidWordIndexes.at(indexFound - 1) = CONSTANT_VALUES::VALID;

    for (int i = indexFound + 1; i < line.size(); i++) {
        std::string currentType = line.at(i);
        invalidWordIndexes.at(i) = CONSTANT_VALUES::VALID;

        if (currentType == "}") {
            typesEndBracketIndex = i;
            break;
        }

        else if (currentType == ",") {
            continue;
        }

        else if (findType(currentType) != nullptr) {
            types.push_back(findType(currentType));
        }

        else {
            invalidWordIndexes.at(i) = CONSTANT_VALUES::INVALID;
        }
    }

    if (typesEndBracketIndex != -1 && typesEndBracketIndex + 1 < line.size()) {
        if (line.at(typesEndBracketIndex + 1) == "=") {
            std::vector<std::string> valueLine = {};
            invalidWordIndexes.at(typesEndBracketIndex + 1) = CONSTANT_VALUES::VALID;

            for (int i = typesEndBracketIndex + 2; i < line.size(); i++) {
                valueLine.push_back(line.at(i));
                invalidWordIndexes.at(i) = CONSTANT_VALUES::VALID;
            }
            
            for (int i = types.size() - 1; i > -1; i--) {
                Type* type = types.at(i);
                std::pair<std::variant<int, float, const char*, long long>, int> validValue = type -> getValidValue(valueLine);

                if (validValue.second == CONSTANT_VALUES::VALID) {
                    value = validValue.first;
                    currentType = type;
                    break;
                }

                else if (validValue.second == CONSTANT_VALUES::UNKNOWN) {
                    value = validValue.first;
                    currentType = type;
                }
            }

            if (currentType == nullptr) {
                invalidWordIndexes.at(typesEndBracketIndex + 1) = CONSTANT_VALUES::INVALID;
            }
        }
    }
}


void Variable::runAction(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) {
    invalidWordIndexes.at(indexFound) = CONSTANT_VALUES::VALID;
    
    if (indexFound + 1 < line.size()) {
        invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::VALID;
        
        if (line.at(indexFound + 1) == "++") {
            if (currentType -> getDefaultType() == CONSTANT_VALUES::defaultIntegerType) {
                value = std::get<int>(value) + 1;
            }

            else if (currentType -> getDefaultType() == CONSTANT_VALUES::defaultBooleanType) {
                value = Boolean::TRUE;
            }

            else {
                invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::INVALID;
            }
        }

        else if (line.at(indexFound + 1) == "--") {
            if (currentType -> getDefaultType() == CONSTANT_VALUES::defaultIntegerType) {
                value = std::get<int>(value) - 1;
            }

            else if (currentType -> getDefaultType() == CONSTANT_VALUES::defaultBooleanType) {
                value = Boolean::FALSE;
            }

            else {
                invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::INVALID;
            }
        }

        else if (line.at(indexFound + 1) == "+") {
            for (int i = indexFound + 2; i < line.size(); i++) {
                invalidWordIndexes.at(i) = CONSTANT_VALUES::VALID;



            }
        }

        else {
            invalidWordIndexes.at(indexFound + 1) = CONSTANT_VALUES::INVALID;
        }
    }
}


// Global Methods //
Variable* findVariable(std::string word) {
    for (Variable* variable : RUNTIME_VALUES::globalVariables) {
        if (variable -> getName() == word) {
            return variable;
        }
    }

    return nullptr;
}

#endif
