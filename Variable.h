// Variable.h //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef VARIABLE_H
#define VARIABLE_H

#include "Type.h"
#include "Error.cpp"
#include "values.h"

class Variable {
    protected:
        std::string name;
        std::vector<Type*> types;
        Type* currentType = nullptr;
        std::variant<int, float, const char*, long long> value = NULL;

    public:
        Variable();
        Variable(std::string n, std::vector<Type*> t, std::variant<int, float, const char*, long long> v = NULL);

        ~Variable();

        void setName(std::string n);
        void setTypes(std::vector<Type*> t);
        void setValue(std::variant<int, float, const char*, long long> v);
        
        std::string getName();
        std::vector<Type*> getTypes();
        Type* getCurrentType();
        std::variant<int, float, const char*, long long> getValue();

        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes);
        void runAction(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes);
};


Variable* findVariable(std::string word);

#endif
