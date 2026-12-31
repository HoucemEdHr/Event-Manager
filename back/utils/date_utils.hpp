#pragma once

#include<regex>
#include<chrono>
#include<iostream>
#include<iomanip>





struct date_utils {

    static bool is_leap_year(uint16_t &year) {
        if (year % 100 == 0) {
            if (year % 400 == 0) return true;
            return false;
        } else {
            if (year % 4 == 0) return true;
            return false;
        }
    }


    static bool is_valid_date(uint16_t year, uint8_t month, uint8_t day) {
        if (year < 1) return false; 
        if (day < 1) return false;
        switch (month) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12: {
            if (day > 31) return false;
            break;
        }
        case 2: {
            if (is_leap_year(year)) {
                if (day > 29) return false;

            } else {
                if (day > 28) return false;
            }
            break;
        } 
        case 4:
        case 6:
        case 9:
        case 11:
            if (day > 30) return false;
            break;    
        
        default:
            return false;
        }

        return true;
     
    }


    static std::chrono::time_point<std::chrono::system_clock> parse_tp(const std::string& dt) {
        std::tm tm{};
        auto val = std::get_time(&tm, "%Y-%m-%d");
        std::stringstream ss;
        ss << dt;
        ss >> val;
        //this value is used to init the return object, maybe the function takes a pointer where the result is to be placed
        return std::chrono::system_clock::from_time_t(std::mktime(&tm));
    }

    static bool is_correct_date_string(std::string& date) {
        
        std::cout << "got value " << date << "\n";
        std::regex pattern("^(2[0-9]{3})-(0[1-9]|10|11|12)-(0[1-9]|[12][0-9]|3[01])$");
        std::smatch m;     
        //std::regex_match(temp.c_str(), m, pattern);
        std::regex_search(date, m, pattern);
        if (m.size() < 1) return false;
        if (m.size() < 4) throw std::runtime_error("unexpected error when inspecting supplied value for date, less segments from regrex search than should be");
        uint16_t year = std::stoi(m[1].str());
        uint16_t month = std::stoi(m[2].str());
        uint16_t day = std::stoi(m[3].str());
    
        return is_valid_date(year, month, day);

    }

    //There is a difference between veing a valid date vs a valid activity date

    static std::string tp_to_string(const std::chrono::time_point<std::chrono::system_clock>& tp) {
        std::stringstream ss;
        std::string temp;
        time_t t = std::chrono::system_clock::to_time_t(tp);
        auto *tm = std::localtime(&t);
        char buffer[50];
        std::strftime(buffer, 50, "%Y-%m-%d", tm);
        std::string res(buffer);
        //ss.str(temp);
        std::cout << "size: " << res.size() << "\n";
        return res;
    } 
};