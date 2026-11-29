// Value.h //
// Shu Programming Lanaguage By Vincent Tseng //

#ifndef VALUE_H
#define VALUE_H

#include <iostream>

union Value {
    int intValue;
    float floatValue;
    const char* stringValue;
    std::nullptr_t nullValue;

    Value() : nullValue(nullptr) {}
    Value(int i) : intValue(i) {}
    Value(float f) : floatValue(f) {}
    Value(char* s) : stringValue(s) {}
    Value(std::nullptr_t) : Value() {}

    ~Value() {}
};

using ReturnPairValueInt = std::pair<Value, int>;

#endif
