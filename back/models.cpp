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


class Activity {

    class Type;

    long id;
    std::chrono::year_month_day scheduledFor;
    std::string title;
    std::string Description;
    std::chrono::day duration;
    short expected_attendance;
    Entity entity;
    Theme theme;
    bool cancelled;


    class Type {
        std::string type;
    };

    
};




