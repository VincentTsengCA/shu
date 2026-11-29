// Keyword.h //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef KEYWORD_H
#define KEYWORD_H

#include "core/Type.h"
#include "core/Error.cpp"
#include "core/globals.h"

class Keyword {
    protected:
        std::string* type;
    
    public:
        void setType(std::string n);
        void setTypePtr(std::string* n);

        std::string getType();
        std::string* getTypePtr();


        virtual Keyword* init() = 0;
        virtual void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) = 0;
};

class If : public Keyword {
    public:
        If(std::string* t);

        Keyword* init() override;
        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) override;
};

class Loop : public Keyword {
    public:
        Loop(std::string* t);
        
        Keyword* init() override;
        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) override;
};

class Rename : public Keyword {
    public:
        Rename(std::string* t);

        Keyword* init() override;
        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) override;
};

class Import : public Keyword {
    public:
        Import(std::string* t);

        Keyword* init() override;
        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) override;
};

class Include : public Keyword {
    public:
        Include(std::string* t);

        Keyword* init() override;
        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) override;
};

class SpecialKeyword : public Keyword {
    public:
        SpecialKeyword(std::string* t);

        Keyword* init() override;
        void run(std::vector<std::string> line, int indexFound, std::vector<int>& invalidWordIndexes) override;
};


const std::vector<Keyword*> KEY_WORDS {
    new If(new std::string("if")),
    new Loop(new std::string("loop")),
    new Rename(new std::string("rename")),
    new Import(new std::string("import")),
    new Include(new std::string("include")),

    new SpecialKeyword(new std::string("$"))
};

Keyword* findKeyword(std::string word);

#endif
