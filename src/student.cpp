#include "student.hpp"

Student Student::from_json(const nlohmann::json& j) {
    // Extract and validate fields
    int id = j.at("id").get<int>();
    std::string name = j.at("name").get<std::string>();
    std::string email = j.at("email").get<std::string>();
    int grad_year = j.at("grad_year").get<int>();

    std::vector<std::string> courses;
    if (j.contains("courses")) {
        courses = j.at("courses").get<std::vector<std::string>>();
    }

    // Constructor already validates id, name, email, grad_year
    return Student(id, name, email, grad_year, courses);
}