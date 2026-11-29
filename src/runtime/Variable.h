// Variable.h //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef VARIABLE_H
#define VARIABLE_H

#include "core/Type.h"
#include "core/Error.cpp"
#include "runtime/Value.h"
#include "core/globals.h"

class Variable {
    protected:
        std::string name;
        std::vector<Type*> types;
        Type* currentType = nullptr;
        
        Value value;

        bool isNullValue = true;

    public:
        Variable();
        Variable(std::string n, std::vector<Type*> t);
        Variable(std::string n, std::vector<Type*> t, int v);
        Variable(std::string n, std::vector<Type*> t, float v);
        Variable(std::string n, std::vector<Type*> t, const char* v);
        Variable(std::string n, std::vector<Type*> t, std::nullptr_t v);

        ~Variable();

        void setName(std::string n);
        void setTypes(std::vector<Type*> t);
        void setValue();
        void setValue(int v);
        void setValue(float v);
        void setValue(const char* v);
        void setValue(std::nullptr_t v);
        void setNull(bool b);
        
        std::string getName();
        std::vector<Type*> getTypes();
        Type* getCurrentType();
        int getIntValue();
        float getFloatValue();
        const char* getStringValue();
        std::nullptr_t getNullValue();

        bool isTemp();
        bool isNull();

        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes);
        void runAction(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes);
};


Variable* findVariable(std::string word);

#endif
