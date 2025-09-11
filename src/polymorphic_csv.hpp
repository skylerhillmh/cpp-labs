#include <span>
#include <sstream>

inline std::string polymorphic_csv_rtti(std::span<const Person* const> people) {
  std::ostringstream out;
  out << "role,id,name,email,grad_year,office,courses,teaches\n";
  for (auto p : people) {
    if (auto s = dynamic_cast<const Student*>(p)) {
      out << s->csv_row(); 
    } else if (auto i = dynamic_cast<const Instructor*>(p)) {
      // compose row for superset
    } else {
      // fallback: empty values
    }
  }
  return out.str();
}