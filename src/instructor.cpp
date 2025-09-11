#include "instructor.hpp"

Instructor Instructor::from_json(const nlohmann::json& j) {
    int id = j.at("id").get<int>();
    std::string name = j.at("name").get<std::string>();
    std::string email = j.at("email").get<std::string>();
    std::string office = j.at("office").get<std::string>();

    std::vector<std::string> teaches;
    if (j.contains("teaches")) {
        teaches = j.at("teaches").get<std::vector<std::string>>();
    }

    return Instructor(id, name, email, office, teaches);
}