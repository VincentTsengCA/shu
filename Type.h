// Type.h //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef TYPE_H
#define TYPE_H

#include "Keyword.h"
#include "Error.cpp"
#include "values.h"

class Type {
    protected:
        std::string type;

    public:
        Type();
        Type(std::string t);

        void setType(std::string t);
        std::string getType();
        
        virtual std::string getDefaultType() = 0;
        virtual std::pair<std::variant<int, float, const char*, long long>, int> getValidValue(std::vector<std::string> value) = 0;
};

class Integer : public Type {
    public:
        Integer();

        std::string getDefaultType() override;
        std::pair<std::variant<int, float, const char*, long long>, int> getValidValue(std::vector<std::string> value) override;
};

class Boolean : public Type {
    public:
        Boolean();

        std::string getDefaultType() override;
        std::pair<std::variant<int, float, const char*, long long>, int> getValidValue(std::vector<std::string> value) override;

        enum MODE {
            FALSE = 0,
            TRUE = 1
        };
};

class String : public Type {
    public:
        String();

        std::string getDefaultType() override;
        std::pair<std::variant<int, float, const char*, long long>, int> getValidValue(std::vector<std::string> value) override;
};


const std::vector<Type*> TYPES {
    new Integer(),
    new Boolean(),
    new String()
};

Type* findType(std::string word);

#endif
