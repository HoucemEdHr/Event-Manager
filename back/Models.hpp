#pragma once

#include<string>
#include<vector>
#include<chrono>
#include<string>
#include<memory>
#include<map>
/*noticed that I can't combine TypeParam T subtype of T2 and then */

using days = std::chrono::duration<int, std::ratio<24 * 3600>>;


//-I want something common that would allow accessing table name field, the filed is not semantically suited on serializable
//-making static for every class would beat the attempt at a generic approach, exact entity type needed to access its static
//table name
//-use an interface that provides table name as instance field and use it later to cast generic type 
 

//using serializable and dbwrapper to prevent polluting entities 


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
    protected:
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
    std::string birth_date;
    std::string cin;
    Gender gender;
    std::string phone_number;
    std::string email;
    std::string mac_adr;  
    long activity_fk;
    //Status and Signature
    
};




class Activity {
    protected:
    long id;
    std::string scheduled_for;
    std::string title;
    std::string description;
    int duration_days;
    short expected_attendance;
    long entity_fk;
    long theme_fk;
    long type_fk;
    bool cancelled;

};







