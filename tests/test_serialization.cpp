#include <catch2/catch_test_macros.hpp>
#include "student.hpp"
#include "instructor.hpp"

TEST_CASE("Student JSON serialization") {
  Student s(10,"Alice","alice@uni.edu",2027, {"CS101","HIST110"});
  auto j = s.to_json();
  CHECK(j.at("role") == "Student");
  CHECK(j.at("name") == "Alice");
  CHECK(j.at("grad_year") == 2027);
}

TEST_CASE("Instructor YAML serialization") {
  Instructor i(11,"Bob","bob@uni.edu","C-210", {"CS101"});
  auto y = i.to_yaml();
  CHECK(y["role"].as<std::string>() == "Instructor");
  CHECK(y["office"].as<std::string>() == "C-210");
}

TEST_CASE("CSV escaping handles commas and quotes") {
  Student s(12,"Eve, \"The Great\"","eve@uni.edu",2028, {"CS,101","AI\"Lab"});
  auto row = s.csv_row();
  // check that name was properly escaped (contains doubled quotes inside and outer quotes)
  REQUIRE(row.find("\"Eve, \"\"The Great\"\"\"") != std::string::npos);
}

TEST_CASE("Validation throws on bad email") {
  REQUIRE_THROWS_AS(Student(13,"Zed","not-an-email",2026), ValidationError);
}

TEST_CASE("Round-trip JSON -> object -> JSON equality") {
  Student s1(20,"Sam","sam@uni.edu",2029, {"X","Y"});
  auto j = s1.to_json();
  auto s2 = Student::from_json(j);
  CHECK(s2.name() == s1.name());
  CHECK(s2.id() == s1.id());
  CHECK(s2.to_json() == s1.to_json());
}

TEST_CASE("Instructor from_json validation") {
  nlohmann::json bad = { {"id", 1}, {"name","NoEmail"} }; // missing email & office
  REQUIRE_THROWS_AS(Instructor::from_json(bad), ValidationError);
}

TEST_CASE("Student round-trip JSON parsing") {
    Student s1(1, "Ada", "ada@uni.edu", 2026, {"CS101","MATH200"});
    auto j = s1.to_json();

    Student s2 = Student::from_json(j);
    auto j2 = s2.to_json();

    REQUIRE(j == j2); // Catch2 assertion
}