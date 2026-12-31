
#pragma once
#include<SQLiteCpp.h>
#include<type_traits>
#include<sstream>

#include"Models.hpp"
#include"date_utils.hpp"

class Serializable {
    protected:
    mutable std::map<std::string, std::string> fields;
    public:
    virtual const std::map<std::string, std::string>& get_fields() const = 0;
    virtual ~Serializable() {};

};


class DBEntityWrapper: public Serializable {//inheritance is private, it affected indirect derived classes: class derivaltion list different for direct and indirect it seems
    public:
    const std::string table_name;
    DBEntityWrapper(std::string&& tbnm): table_name(std::move(tbnm)) {} 
    virtual ~DBEntityWrapper() {};
};


class DBTheme: Theme, public DBEntityWrapper {
    public:
    DBTheme(): DBEntityWrapper("activity_themes") {}//the default constructor of base is simplicitly called
    DBTheme(int id, std::string &&theme): DBEntityWrapper("activity_themes"), Theme(id, std::move(theme)) {
        
    }

    const std::map<std::string, std::string>& get_fields() const {//can't modify + same object as owned by class t avoid creation of another
        if (!this->fields.empty()) return this->fields;  
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}, {"theme", theme}});
        return this->fields;
    }


};



class DBRepresentative: Representative, DBEntityWrapper {
    public:
    DBRepresentative(): DBEntityWrapper("entity_representatives") {}
    const std::map<std::string, std::string>& get_fields() const {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"first_name", first_name}
        , {"last_name", last_name}
        , {"entity_fk", std::to_string(entity_fk)}    
        });
        return this->fields;
    }

};




class DBEntity: Entity, DBEntityWrapper {

    public:
    DBEntity(): DBEntityWrapper("entities") {

    }

    const std::map<std::string, std::string>& get_fields() const {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"denomination", denomination}
        });
        return this->fields;
    }
};




class DBType: Type, DBEntityWrapper {

    public:
    DBType(): DBEntityWrapper("activity_types") {}
    const std::map<std::string, std::string>& get_fields() const {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"type", type}
        });
        return this->fields;
    }
};



class DBAttendant: Attendant, DBEntityWrapper {

    public:
    DBAttendant(): DBEntityWrapper("attendants") {}
    const std::map<std::string, std::string>& get_fields() const {
            if (!this->fields.empty()) return this->fields;
            fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
            , {"first_name", first_name}
            , {"last_name", last_name}
            , {"birth_date", date_utils::tp_to_string(birth_date)}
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


class DBActivity: Activity, DBEntityWrapper {

    public:
    DBActivity(): DBEntityWrapper("activities") {

    }
    const std::map<std::string, std::string>& get_fields() const {
        if (!this->fields.empty()) return this->fields;
        fields = std::move(std::map<std::string, std::string>{{"id", std::to_string(id)}
        , {"title", title}
        , {"description", description}
        , {"scheduled_for", date_utils::tp_to_string(scheduled_for)}
        //, {"duration_days", std::to_string(duration_days)}
        , {"expected_attendance", std::to_string(expected_attendance)}
        , {"cancelled", std::to_string(cancelled)}
        //, {"entity_fk", std::to_string(entity_fk)}
        //, {"theme_fk", std::to_string(theme_fk)}
        , {"type_fk", std::to_string(type_fk)}
        });
        
        return this->fields;
    }
};





template<typename T>
class DataAccess {
private:
    
public:
    DataAccess(/* args */) {
        static_assert(std::is_base_of<DBEntityWrapper, T>::value, "type must be serializable");
    };

    bool save(const T &data, SQLite::Database& db) {
        DBEntityWrapper const *obj = dynamic_cast<DBEntityWrapper const *>(&data);//may throw
        auto& pairs = obj->get_fields();
        std::ostringstream query;
        std::ostringstream cols;
        std::ostringstream values;
        //validate if field names map to column names
        //also prevent sql injection risks
        size_t count = 1;
        for (auto &pair: pairs) {
            cols << ((count == 1) ? "(" : "," ) << pair.first << ((count == pairs.size()) ? ")" : "");
            values << ((count == 1) ? "(" : ",") << "'" << pair.second << "'" << ((count == pairs.size()) ? ")" : "");
            count++;
        }
        //table name 
        query << "insert into " << obj->table_name << cols.str() << " values" << values.str();
        std::cout << query.str() << "\n";
        return db.exec(query.str());//may throw
        //error was telling me there isn't an overload Database::exec(...) CONST because the db object is const evaluated
       
    }

};

