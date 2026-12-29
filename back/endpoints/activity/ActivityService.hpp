#pragma once
#include"Models.hpp"
#include"json.hpp"
#include<iostream>
#include"Models.hpp"


using nlohmann::json;


void to_json(json& j, const Activity& activity) {
    j = json{
        {"id", (activity.id == 0 ? (long)nullptr : activity.id)},
        {"description", activity.description},
        {"duration_days", activity.duration_days.count() == 0 ? ()},
        {"expected_attendance", activity.expected_attendance == 0 ? (uint16_t)nullptr : activity.expected_attendance},
        {"entities", activity.entities},
        {"themes", activity.themes},
        {"type_fk", activity.type_fk},
        {"cancelled", activity.cancelled},
        {"scheduled_for", date_utils::tp_to_string(activity.scheduled_for)},


    };
}

void validate_activity(Activity &activity) {
        
}


void create_activity(Activity activity) {
    validate_activity(activity);


}



void parse_activity(const std::string& data) {
    auto parsed = json::parse(data);
    std::cout << parsed["id"] << "\n";
    std::cout << "Result: " << (parsed.at("id") == "null");
    // Activity activity;
    // activity.

}

    



