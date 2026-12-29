#pragma once

#include"Models.hpp"
#include<string>
#include "json.hpp"


using nlohmann::json;


//template <typename E>
Type parse_activity_type(const std::string& entity) {

    auto parsed = json::parse(entity);
    std::string field = parsed.at("name");
    Type type;
    type.type = std::move(field);//calling the string's move constrcutor
    return type;
}