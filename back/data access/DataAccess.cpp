
#pragma once
#include<SQLiteCpp.h>
#include<type_traits>
#include "Models.hpp"
#include<sstream>


template<typename T>
class DataAccess {
private:
    
public:
    DataAccess(/* args */) {
        static_assert(std::is_base_of<Serializable, T>, "type must be serializable");
    };
    ~DataAccess();


    bool save(const T &data, SQLite::Database db) {
        Serializable *obj = dynamic_cast<Serializable*>(&data);//may throw
        auto& pairs = obj->get_fields();
        std::istringstream query;
        std::istringstream cols;
        std::istringstream values;
        //validate if field names map to column names
        //also prevent sql injection risks
        size_t count = 1;
        for (auto &pair: pairs) {
            cols << count == 1 ? "(" : "," << pair.first << count == pairs.size() ? ")" : "";
            values << count == 1 ? "(" : "," << "'" << pair.second << "'" << count == pairs.size() ? ")" : "";
            count++;
        }
        //table name 
        query << "insert into table" << "tablename" << cols.str() << " values" << values.str();


        return db.exec(query.str());//may throw
       
    }

};

