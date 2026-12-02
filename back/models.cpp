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
    std::chrono::year_month_day birth_date;
    std::string cin;
    Gender gender;
    std::string phone_number;
    std::string email;  
    //Status and Signature
};




class Activity {

    long id;
    std::chrono::year_month_day scheduledFor;
    std::string title;
    std::string description;
    std::chrono::day duration;
    short expected_attendance;
    Entity entity;
    Theme theme;
    std::vector<Attendant> attendants;
    bool cancelled;
};




