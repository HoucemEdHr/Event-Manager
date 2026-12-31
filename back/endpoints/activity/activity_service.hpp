#pragma once


#include<iostream>
#include<regex>


#include"json.hpp"


#include"Models.hpp"
#include"date_utils.hpp"
#include"exceptions.hpp"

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


Activity parse_activity(std::string& request_body) {
    try {
        json parsed = json::parse(request_body);
        Activity activity;
        parsed.get_to(activity);//here we could find out that keys are missing or values are null
        return activity;
    } catch(const json::out_of_range& e) {//other exceptions for wrong values need to be handled, like boolean or number isneatd of text...
        std::cerr << e.what() << '\n';
        //throw 
    }
}


void validate_activity(Activity &activity) {
    auto now = std::chrono::system_clock::now();
    auto dur = activity.scheduled_for - now;
    if (activity.scheduled_for < now) {
        if ((now - activity.scheduled_for) > days(1)) throw validation_exception("The scheduled activity date cannot be a past date");
    }

    //I have uinsigned ints, what happens if nagetives are sent, handle that case

    //if (id < 0) throw validation_exception("Invalid value fora key");
    if (activity.title == "") throw validation_exception("The activity date must have a title");
    if (activity.duration_days < 1) throw validation_exception("The activity may at least last one day");
    //if (activity.expected_attendance < 0) throw validation_exception("The expected attendance cannot have a negative value"); 
    if (activity.themes.empty()) throw validation_exception("The activity must at least have a single theme");
    //if (activity.type_fk < 0) throw validation_exception("Invalid value fora key");

    if (activity == 0 && activity.cancelled) throw validation_exception("a new activity cannot be cancelled");
    //could be scheduled for today, but not past, 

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
    



