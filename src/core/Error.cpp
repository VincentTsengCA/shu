// Error.cpp //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef ERROR
#define ERROR

#include "core/globals.h"

class Error {
    protected:
        std::string message;
        int errorCode = -1;
        std::string file;
        int line = -1;
    
    public:
        Error() {}
        Error(int e, std::string f, int l) : errorCode(e), file(f), line(l) {}
        Error(std::string m, int e, std::string f, int l) : message(m), errorCode(e), file(f), line(l) {}

        void setMessage() {
            message = "Error in \"" + file + "\" at <line " + std::to_string(line) + "> (ERROR_CODE_" + std::to_string(errorCode) + ")";
        }
        void setMessage(std::string m) { message = m; }

        void throwError() {
            std::cout << message << std::endl;
            std::exit(1);
        }
};

class SyntaxError : public Error {
    private:
        std::string syntax;
    
    public:
        SyntaxError() : Error() {}
        SyntaxError(std::string f, int l, std::string s) : Error(0, f, l), syntax(s) { setMessage(); }
        SyntaxError(std::string m, int e, std::string f, int l, std::string s) : Error(m, e, f, l), syntax(s) {}

        void setMessage() {
            message = "SyntaxError in \"" + file + "\" at <line " + std::to_string(line) + "> (ERROR_CODE_" + std::to_string(errorCode) + ")\n\t" 
                        + std::to_string(line) + " | " + syntax;
        }
};

class ConversionError : public Error {
    private:
        std::string from;
        std::string to;
    
    public:
        ConversionError() : Error() {}
        ConversionError(std::string f, int l, std::string fr, std::string t) : Error(1, f, l), from(fr), to(t) { setMessage(); }
        ConversionError(std::string m, int e, std::string f, int l, std::string fr, std::string t) : Error(m, e, f, l), from(fr), to(t) {}

        void setMessage() {
            message = "ConversionError in \"" + file + "\" at <line " + std::to_string(line) + "> (ERROR_CODE_" + std::to_string(errorCode) + ")\n\t"
                        + std::to_string(line) + " | (From: " + from + ", To: " + to + ")";
        }
};

#endif
