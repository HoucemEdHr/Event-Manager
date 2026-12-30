#pragma once
#include"Models.hpp"
#include"json.hpp"
#include<iostream>
#include"Models.hpp"
#include<regex>


using nlohmann::json;


void to_json(json& j, const Activity& activity) {
    j = json{
        {"id", (activity.id == 0 ? 0 : activity.id)},
        {"title", activity.title},
        {"description", activity.description},
        {"duration_days", activity.duration_days.count() == 0 ? 0 : activity.duration_days.count()},
        {"expected_attendance", activity.expected_attendance == 0 ? 0 : activity.expected_attendance},
        {"entities", activity.entities},
        {"themes", activity.themes},
        {"type_fk", activity.type_fk},
        {"cancelled", activity.cancelled ? "true" : "false"},
        {"scheduled_for", date_utils::tp_to_string(activity.scheduled_for)},
    };
}


void from_json(const json& j, Activity& activity) {
    j.at("id").get_to(activity.id);
    j.at("title").get_to(activity.title);
    j.at("description").get_to(activity.description);
    j.at("expected_attendance").get_to(activity.expected_attendance);
    j.at("entities").get_to(activity.entities);
    j.at("themes").get_to(activity.themes);
    j.at("type_fk").get_to(activity.type_fk);
    j.at("cancelled").get_to(activity.cancelled);
    std::string temp = j.at("scheduled_for");
    if (!date_utils::is_correct_date_string(temp)) throw InvalidArgumentException("could not construct a valid date from this text");
    activity.scheduled_for = date_utils::parse_tp(temp);
    activity.duration_days = days(j.at("duration_days").get<int>());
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


bool save_activity(const Activity& activity) {

}
    



