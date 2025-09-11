#pragma once
#include "person.hpp"
#include "csv.hpp"
#include <vector>
#include <nlohmann/json.hpp>

static Instructor from_json(const nlohmann::json& j);

class Instructor : public Person {
  std::string office_;
  std::vector<std::string> teaches_;
public:
  Instructor(int id, std::string name, std::string email,
             std::string office, std::vector<std::string> teaches = {})
    : Person(id, std::move(name), std::move(email)),
      office_(std::move(office)), teaches_(std::move(teaches)) {
    if (office_.empty()) throw ValidationError("office is required");
  }

  std::string role() const override { return "Instructor"; }

  nlohmann::json to_json() const override {
    return {
      {"role", role()},
      {"id", id_},
      {"name", name_},
      {"email", email_},
      {"office", office_},
      {"teaches", teaches_}
    };
  }

  YAML::Node to_yaml() const override {
    YAML::Node n;
    n["role"] = role();
    n["id"] = id_;
    n["name"] = name_;
    n["email"] = email_;
    n["office"] = office_;
    for (const auto& c : teaches_) n["teaches"].push_back(c);
    return n;
  }

  std::string csv_header() const override {
    return "role,id,name,email,office,teaches";
  }

  std::string csv_row() const override {
    std::string joined;
    for (size_t i=0;i<teaches_.size();++i) {
      if (i) joined+=';';
      joined += teaches_[i];
    }
    return csv_escape(role()) + "," + std::to_string(id_) + "," +
           csv_escape(name_) + "," + csv_escape(email_) + "," +
           csv_escape(office_) + "," + csv_escape(joined);
  }

  static Instructor from_json(const nlohmann::json& j) {
    if (!j.contains("id") || !j["id"].is_number_integer()) throw ValidationError("Instructor.from_json: missing/invalid id");
    if (!j.contains("name") || !j["name"].is_string()) throw ValidationError("Instructor.from_json: missing/invalid name");
    if (!j.contains("email") || !j["email"].is_string()) throw ValidationError("Instructor.from_json: missing/invalid email");
    if (!j.contains("office") || !j["office"].is_string()) throw ValidationError("Instructor.from_json: missing/invalid office");

    int id = j["id"].get<int>();
    std::string name = j["name"].get<std::string>();
    std::string email = j["email"].get<std::string>();
    std::string office = j["office"].get<std::string>();

    std::vector<std::string> teaches;
    if (j.contains("teaches") && j["teaches"].is_array()) {
      for (const auto& it : j["teaches"]) {
        if (!it.is_string()) throw ValidationError("Instructor.from_json: teaches must be array of strings");
        teaches.push_back(it.get<std::string>());
      }
    }

    Person::validate_email(email);
    if (office.empty()) throw ValidationError("office is required");

    return Instructor(id, std::move(name), std::move(email), std::move(office), std::move(teaches));
  }

  std::map<std::string,std::string> csv_field_map() const override {
    std::map<std::string,std::string> m;
    m["role"] = role();
    m["id"] = std::to_string(id_);
    m["name"] = name_;
    m["email"] = email_;
    m["grad_year"] = "";
    m["office"] = office_;
    std::string joined;
    for (size_t i=0;i<teaches_.size();++i){ if(i) joined+=';'; joined+=teaches_[i]; }
    m["teaches"] = joined;
    m["courses"] = "";
    return m;
  }
};