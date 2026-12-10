#pragma once

#include<string>
#include<vector>
#include<chrono>
#include<string>
#include<memory>
#include<map>
/*noticed that I can't combine TypeParam T subtype of T2 and then */

using days = std::chrono::duration<int, std::ratio<24 * 3600>>;

class Serializable {
    protected:
    std::map<std::string, std::string> fields;
    public:
    virtual const std::map<std::string, std::string>& get_fields() = 0;
    Serializable() {
        get_fields();
    }

};

 
class Theme: public Serializable {

    long id;
    std::string theme;

    public:
    const std::map<std::string, std::string>& get_fields() {//can't modify + same object as owned by class t avoid creation of another
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}, {"theme", theme}});
        return this->fields;
    }
};




class Representative: Serializable {

    int id;
    std::string first_name;
    std::string last_name;
    int entity_fk;
    public:
    const std::map<std::string, std::string>& get_fields() {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"first_name", first_name}
        , {"last_name", last_name}
        , {"entity_fk", std::to_string(entity_fk)}    
        });
        return this->fields;
    }
   
};

class Entity: Serializable {
    long id;
    std::string denomination;
    std::vector<Representative> representatives;
    public:
    const std::map<std::string, std::string>& get_fields() {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"denomination", denomination}
        });
        return this->fields;
    }
    
};


class Type: Serializable {
    int id;
    std::string type;
    public:
    const std::map<std::string, std::string>& get_fields() {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"type", type}
        });
        return this->fields;
    }
};

enum Gender {
    Male,
    Female
};


class Attendant: Serializable {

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
    const std::map<std::string, std::string>& get_fields() {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"first_name", first_name}
        , {"last_name", last_name}
        , {"birth_date", birth_date}
        , {"cin", cin}
        , {"gender", std::to_string(gender)}
        , {"phone_number", phone_number}
        , {"email", email}
        , {"mac_adr", mac_adr}
        , {"activity_fk", std::to_string(activity_fk)}
        });
        
        return this->fields;
    }
};




class Activity: Serializable {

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


    const std::map<std::string, std::string>& get_fields() {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"title", title}
        , {"description", description}
        , {"scheduled_for", scheduled_for}
        , {"duration_days", std::to_string(duration_days)}
        , {"expected_attendance", std::to_string(expected_attendance)}
        , {"cancelled", std::to_string(cancelled)}
        , {"entity_fk", std::to_string(entity_fk)}
        , {"theme_fk", std::to_string(theme_fk)}
        , {"type_fk", std::to_string(type_fk)}
        });
        
        return this->fields;
    }
    
};




