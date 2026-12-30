#pragma once

#include<string>
#include<vector>
#include<chrono>
#include<string>
#include<memory>
#include<map>
#include<array>
#include<stdexcept>
/*noticed that I can't combine TypeParam T subtype of T2 and then */

using days = std::chrono::duration<int, std::ratio<24 * 3600>>;


//-I want something common that would allow accessing table name field, the filed is not semantically suited on serializable
//-making static for every class would beat the attempt at a generic approach, exact entity type needed to access its static
//table name
//-use an interface that provides table name as instance field and use it later to cast generic type 
 

//using serializable and dbwrapper to prevent polluting entities 

class InvalidArgumentException: public std::runtime_error {
    public:
    InvalidArgumentException(const std::string& msg): runtime_error(msg) {}
};

// struct date {
//     private:
//     int year;
//     uint8_t month;
//     uint8_t day;

//     date(uint16_t year, uint8_t month, uint8_t day) {
//         if (year < 1 || year ) throw InvalidArgumentException("incorrect value for year was supplied"); 
//         if (day < 1) throw InvalidArgumentException("incorrect value for day was supplied");
//         switch (month) {
//         case 1:
//         case 3:
//         case 5:
//         case 7:
//         case 8:
//         case 10:
//         case 12: {
//             if (day > 31) throw InvalidArgumentException("The indicated month may at most have 31 days");
//             break;
//         }
//         case 2: {
//             if (is_leap_year(year)) {
//                 if (day > 29) throw InvalidArgumentException("February on a leap year may at most have 29 days");

//             } else {
//                 if (day > 28) throw InvalidArgumentException("February on a non-leap year may at most have 28 days");
//             }
//             break;
//         } 
//         case 4:
//         case 6:
//         case 9:
//         case 11:
//             if (day > 30) throw InvalidArgumentException("The indicated month may at most have 30 days");
//             break;    
        
//         default:
//             throw InvalidArgumentException("The indicated month value is out of the 1-12 range");
//         }
//         this->month = month;
//         this->day = day;
//         std::get_time()

//         if (month < 1 || month > 12) throw InvalidArgumentException("");
//         std::chrono::time_point<std::chrono::system_clock> date_time{}; 
//     }

//     bool is_leap_year(uint16_t &year) {
//         if (year % 100 == 0) {
//             if (year % 400 == 0) return true;
//             return false;
//         } else {
//             if (year % 4 == 0) return true;
//         }
//     }

    

// };

struct date_utils {
    static std::chrono::time_point<std::chrono::system_clock> parse_tp(const std::string& dt) {
        std::tm tm{};
        auto val = std::get_time(&tm, "%Y-%m-%d");
        std::stringstream ss;
        ss << dt;
        ss >> val;
        //this value is used to init the return object, maybe the function takes a pointer where the result is to be placed
        return std::chrono::system_clock::from_time_t(std::mktime(&tm));
    }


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


class Theme {
    public:
    Theme() = default;
    Theme(long id, std::string&& theme): id(id), theme(theme) {};
    protected:
    int id;
    std::string theme;
};




class Representative {
    protected:
    int id;
    std::string first_name;
    std::string last_name;
    int entity_fk;
    
   
};

class Entity {
    protected:
    long id;
    std::string denomination;
    std::vector<Representative> representatives;
    
    
};


class Type {
    public:
    int id;
    
    std::string type;
   
};

enum Gender {
    Male,
    Female
};


class Attendant {
    protected:
    long id;
    std::string first_name;
    std::string last_name;
    std::chrono::time_point<std::chrono::system_clock> birth_date;
    std::string cin;
    Gender gender;
    std::string phone_number;
    std::string email;
    std::string mac_adr;  
    long activity_fk;
    //Status and Signature
    
};




class Activity {
    public:
    long id{};
    std::chrono::time_point<std::chrono::system_clock> scheduled_for;
    std::string title;
    std::string description;
    days duration_days{0};
    uint16_t expected_attendance{};
    std::vector<uint16_t> entities;
    std::vector<uint16_t> themes;
    uint16_t type_fk{};
    bool cancelled{};

    std::string to_string() {
        std::ostringstream oss;
        oss << "Activity(" << "id: " << this->id << ", title: " << this->title << ",\ndescription: " << this->description 
        << ", duration in days: " << this->duration_days.count() << ", expected_attendance: " << this->expected_attendance
        << ", cancelled: " << this->cancelled << ", type_fk: " << this->type_fk  << ", scheduled_for: " << date_utils::tp_to_string(this->scheduled_for);
        int c = 0;
        std::cout << "date: " << date_utils::tp_to_string(this->scheduled_for) << this->themes.at(0) <<"\n";
        oss << ",\nentities: [";
        for (auto& entity: this->entities) {
            if (c++ == 0) oss << entity;
            else oss << ", " << entity;
        } 
        oss << "]";

        c = 0;
        oss << ",\nthemes: [";
        for (auto& theme: this->themes) {
            if (c++ == 0) oss << theme;
            else oss << ", " << theme;
        } 
        oss << "]\n";
        std::string temp;
        //oss.str(temp);
        
        return oss.rdbuf()->str();//this is used depending on the return type, if object, then constructor
    }
};







