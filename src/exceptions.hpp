#pragma once // prevention of duplicates
#include <stdexcept>
#include <string>

struct ValidationError   : std::runtime_error { using std::runtime_error::runtime_error; };
struct SerializationError: std::runtime_error { using std::runtime_error::runtime_error; };