#pragma once

#include<stdexcept>




class validation_exception: public std::runtime_error {
    public:
    validation_exception(std::string& msg): runtime_error(msg) {}
};