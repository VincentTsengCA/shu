// shu.cpp //
// Shu Programming Lanaguage By Vincent Tseng //

#include "syntax/Keyword.cpp"
#include "core/Type.cpp"
#include "runtime/Variable.cpp"
#include "core/globals.cpp"

class Compiler {
    private:
        std::vector<std::vector<std::string>> lines = {};
        std::vector<std::string> actualLines = {};
        std::filesystem::path binPath = std::filesystem::canonical("/proc/self/exe");
        std::filesystem::path libPath = binPath.parent_path().parent_path() / "lib" / "shu";
    
    public:
        Compiler() {
            std::ifstream configFile(".shuconfig");

            if (!configFile.fail()) {
                std::string line = "";

                while (std::getline(configFile, line)) {
                    std::vector<std::string> settingLine = {""};
                    int inStringMode = false;
                    
                    for (int i = 0; i < line.size(); i++) {
                        char character = line[i];

                        if (inStringMode) {
                            if (character == inStringMode) {
                                settingLine.push_back("");
                                inStringMode = false;
                            }

                            else {
                                settingLine.back() += character;
                            }
                            
                            continue;
                        }

                        if (character == ' ') {
                            if (settingLine.back() != "") {
                                settingLine.push_back("");
                            }
                        }

                        else if (character == '\'' || character == '\"') {
                            inStringMode = character;
                        }

                        // comment token
                        else if (character == '#') {
                            break;
                        }

                        else {
                            settingLine.back() += character;
                        }
                    }

                    if (settingLine.size() == 3) {
                        if (settingLine.at(0) == "LIB_PATH" && settingLine.at(1) == "=") {
                            libPath = settingLine.at(2);
                        }
                    }
                }

                configFile.close();
            }
        }

        Compiler(std::vector<std::vector<std::string>> l) : lines(l) { Compiler(); }

        void compile(std::string filename) {
            RUNTIME_VALUES::currentFilename = filename;
            parse(filename);
            interpret();
        }

        void parse(std::string filename) {
            lines.clear();
            actualLines = {""};

            std::ifstream file(filename);
            std::string line = "";
            
            int inStringMode = false;
            //int inBracketMode = false;

            while (std::getline(file, line)) {
                actualLines.push_back(line);

                std::vector<std::string> words = {""};
                
                for (int i = 0; i < line.size(); i++) {
                    char character = line[i];

                    if (inStringMode) {
                        words.back() += character;
                        
                        if (character == inStringMode) {
                            words.push_back("");
                            inStringMode = false;
                        }
                        
                        continue;
                    }
                    
                    // empty space
                    if (character == ' ') {
                        if (words.back() != "") {
                            words.push_back("");
                        }
                    }
                    
                    // equals token
                    else if (character == '=') {
                        if (words.back() == "=" || character == '+' || character == '-' || character == '*' || character == '/') {
                            words.back() += character;
                            words.push_back("");
                        }

                        else {
                            if (words.back() != "") {
                                words.push_back("");
                            }
                            
                            words.back() += character;
                        }
                    }

                    // tokens that are usually separate but can possibly have other characters attached
                    else if (character == '<' || character == '>' || character == ':' || character == '+' || character == '-' || character == '&' || character == '|') {
                        if (words.back() == std::string(1, character)) {
                            words.back() += character;
                            words.push_back("");
                        }

                        else {
                            if (words.back() != "") {
                                words.push_back("");
                            }
                            
                            words.back() += character;
                        }
                    }

                    // tokens that are completely separate
                    else if (character == '(' || character == ')' || character == '[' || character == ']' || character == '{' || character == '}'
                    || character == ',' || character == '$' || character == '?') {
                        if (words.back() != "") {
                            words.push_back("");
                        }

                        words.back() += character;
                        words.push_back("");
                    }

                    // string token
                    else if (character == '\"' || character == '\'') {
                        if (words.back() != "") {
                            words.push_back("");
                        }

                        words.back() += character;
                        inStringMode = character;
                    }

                    // comment token
                    else if (character == '#') {
                        break;
                    }

                    // other
                    else {
                        words.back() += character;
                    }
                }

                if (words.back() == "") {
                    words.pop_back();
                }

                lines.push_back(words);
            }

            file.close();
        }

        void interpret() {
            RUNTIME_VALUES::currentLineNumber = 1;
            RUNTIME_VALUES::currentActualLine = actualLines.at(1);
            
            for (std::vector<std::string> line : lines) {
                bool lineEmpty = line.size() == 0;
                
                if (!lineEmpty) {
                    std::vector<int> invalidWordIndexes = {};
                    invalidWordIndexes.resize(line.size(), CONSTANT_VALUES::UNKNOWN);

                    std::vector<Keyword*> keywordsToDelete = {};

                    for (int i = 0; i < line.size(); i++) {
                        if (invalidWordIndexes.at(i) == CONSTANT_VALUES::VALID) {
                            continue;
                        }

                        std::string word = line.at(i);

                        // keyword found
                        if (findKeyword(word) != nullptr) {
                            Keyword* keyword = findKeyword(word) -> init();
                            keyword -> run(line, i, invalidWordIndexes);
                            keywordsToDelete.push_back(keyword);
                        }

                        // variable declaration found
                        else if (word == "{" && i > 0) {
                            std::string variableName = line.at(i - 1);

                            if (!isReservedWord(variableName)) {
                                Variable* variable = new Variable();
                                variable -> run(line, i, invalidWordIndexes);
                                RUNTIME_VALUES::globalVariables.push_back(variable);
                            }
                        }

                        // existing variable found
                        else if (findVariable(word) != nullptr) {
                            findVariable(word) -> runAction(line, i, invalidWordIndexes);
                        }

                        // invalid syntax
                        if (invalidWordIndexes.at(i) == CONSTANT_VALUES::UNKNOWN) {
                            invalidWordIndexes.at(i) = CONSTANT_VALUES::INVALID;
                        }
                    }

                    for (Keyword* keyword : keywordsToDelete) {
                        delete keyword;
                    }

                    for (int index : invalidWordIndexes) {
                        if (index == CONSTANT_VALUES::INVALID) {
                            SyntaxError error = SyntaxError(RUNTIME_VALUES::currentFilename, RUNTIME_VALUES::currentLineNumber, getLineString(line));//RUNTIME_VALUES::currentActualLine
                            error.throwError();
                            break;
                        }
                    }
                }
                
                if (RUNTIME_VALUES::currentLineNumber < actualLines.size() - 1) {
                    RUNTIME_VALUES::currentLineNumber++;
                    RUNTIME_VALUES::currentActualLine = actualLines.at(RUNTIME_VALUES::currentLineNumber);
                }
            }

            /*for (Variable* variable : RUNTIME_VALUES::globalVariables) {
                std::cout << variable->getName() << " { ";

                for (Type* type : variable->getTypes()) {
                    std::cout << type->getType() << ", ";
                }

                std::cout << " (" << variable->getCurrentType()->getType() << ") ";
                
                if (variable->getCurrentType() == nullptr) {
                    std::cout << " } = null";
                }

                else if (variable->getCurrentType()->getType() == "int" || variable->getCurrentType()->getType() == "bool") {
                    std::cout << " } = " << std::get<int>(variable->getValue());
                }

                else if (variable->getCurrentType()->getType() == "String") {
                    std::cout << " } = " << std::get<const char*>(variable->getValue());
                }

                std::cout << std::endl;
            }*/
        }

        bool isReservedWord(std::string word) {
            return findKeyword(word) != nullptr || findType(word) != nullptr || findVariable(word) != nullptr;
        }
};

int main(int argc, char* argv[]) {
    if (argc >= 2) {
        srand(time(NULL));
        
        for (int i = 1; i < argc; i++) {
            std::string file = argv[i];

            if (file.find(CONSTANT_VALUES::fileExtension) != -1 && file.find(CONSTANT_VALUES::fileExtension) == file.length() - 4) {
                Compiler compiler = Compiler();
                compiler.compile(file);
            }

            else {
                std::cout << "\"" << file << "\" is an invalid <" << CONSTANT_VALUES::fileExtension << "> file." << std::endl;
                return 1;
            }
        }
    }

    else {
        std::cout << "No " << CONSTANT_VALUES::fileExtension << " file provided. Format: \"./shu <" << CONSTANT_VALUES::fileExtension << " file(s) here>\"" << std::endl;
        return 1;
    }

    return 0;
}
