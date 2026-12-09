#pragma once

#include<string>
#include<vector>
#include<chrono>


class Theme {
    long id;
    std::string theme;
};

class Representative {
    int id;
    std::string first_name;
    std::string last_name;

};

class Entity {
    long id;
    std::string name;
    std::vector<Representative> representatives;
};


class Type {
    std::string type;
};

enum Gender {
    Male,
    Female
};

class Attendant {

    long id;
    std::string first_name;
    std::string last_name;
    std::chrono::system_clock::time_point birth_date;
    std::string cin;
    Gender gender;
    std::string phone_number;
    std::string email;  
    //Status and Signature
};




class Activity {

    long id;
    std::chrono::system_clock::time_point scheduledFor;
    std::string title;
    std::string description;
    uint32_t duration_days;
    short expected_attendance;
    Entity entity;
    Theme theme;
    Type type;
    std::vector<Attendant> attendants;
    bool cancelled;
    
};




