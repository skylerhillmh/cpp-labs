#pragma once
#include "person.hpp"
#include "csv.hpp"
#include <vector>
#include <nlohmann/json.hpp>

class Student : public Person {
    
    public:
    static Student from_json(const nlohmann::json& j);
  
    int grad_year_;
  std::vector<std::string> courses_;
public:
  Student(int id, std::string name, std::string email, int grad_year,
          std::vector<std::string> courses = {})
    : Person(id, std::move(name), std::move(email)),
      grad_year_(grad_year), courses_(std::move(courses)) {
    if (grad_year_ < 2000) throw ValidationError("grad_year too small");
  }

  std::string role() const override { return "Student"; }

  nlohmann::json to_json() const override {
    return {
      {"role", role()},
      {"id", id_},
      {"name", name_},
      {"email", email_},
      {"grad_year", grad_year_},
      {"courses", courses_}
    };
  }

  YAML::Node to_yaml() const override {
    YAML::Node n;
    n["role"] = role();
    n["id"] = id_;
    n["name"] = name_;
    n["email"] = email_;
    n["grad_year"] = grad_year_;
    for (const auto& c : courses_) n["courses"].push_back(c);
    return n;
  }

  std::string csv_header() const override {
    return "role,id,name,email,grad_year,courses";
  }

  std::string csv_row() const override {
    std::string joined;
    for (size_t i=0;i<courses_.size();++i) {
      if (i) joined+=';';
      joined += courses_[i];
    }
    return csv_escape(role()) + "," + std::to_string(id_) + "," +
           csv_escape(name_) + "," + csv_escape(email_) + "," +
           std::to_string(grad_year_) + "," + csv_escape(joined);
  }
static Student from_json(const nlohmann::json& j) {
    if (!j.contains("id") || !j["id"].is_number_integer()) throw ValidationError("Student.from_json: missing/invalid id");
    if (!j.contains("name") || !j["name"].is_string()) throw ValidationError("Student.from_json: missing/invalid name");
    if (!j.contains("email") || !j["email"].is_string()) throw ValidationError("Student.from_json: missing/invalid email");
    if (!j.contains("grad_year") || !j["grad_year"].is_number_integer()) throw ValidationError("Student.from_json: missing/invalid grad_year");
    
    int id = j["id"].get<int>();
    std::string name = j["name"].get<std::string>();
    std::string email = j["email"].get<std::string>();
    int grad_year = j["grad_year"].get<int>();

    std::vector<std::string> courses;
    if (j.contains("courses") && j["courses"].is_array()) {
      for (const auto& it : j["courses"]) {
        if (!it.is_string()) throw ValidationError("Student.from_json: courses must be array of strings");
        courses.push_back(it.get<std::string>());
      }
    }

    // validate before constructing (uses protected Person::validate_email)
    Person::validate_email(email);
    if (grad_year < 2000) throw ValidationError("grad_year too small");

    return Student(id, std::move(name), std::move(email), grad_year, std::move(courses));
  }

  // Optionally supply a map for polymorphic CSV writer
  std::map<std::string,std::string> csv_field_map() const override {
    std::map<std::string,std::string> m;
    m["role"] = role();
    m["id"] = std::to_string(id_);
    m["name"] = name_;
    m["email"] = email_;
    m["grad_year"] = std::to_string(grad_year_);
    std::string joined;
    for (size_t i=0;i<courses_.size();++i){ if(i) joined+=';'; joined+=courses_[i]; }
    m["courses"] = joined;
    m["office"] = "";
    m["teaches"] = "";
    return m;
  }
};