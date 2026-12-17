#include <fstream>
#include <functional>
#include <string>

using Strategy = std::function<bool(const std::string&)>;
using Printer = std::function<void(const std::string&)>;

bool All(const std::string&) { return true; }

bool WithoutAdjacentOnes(const std::string& s) {
  return s.empty() || s.back() == '0';
}

Printer WithNumbers(const Printer& print) {
  return [print, number = 0ULL](const std::string& s) mutable {
    ++number;
    print(std::to_string(number) + ". " + s);
  };
}

void Generate(std::string& s, int n, const Strategy& can_add_one,
              const Printer& print) {
  if (static_cast<int>(s.size()) == n) {
    print(s);
    return;
  }
  s.push_back('0');
  Generate(s, n, can_add_one, print);
  s.pop_back();

  if (can_add_one(s)) {
    s.push_back('1');
    Generate(s, n, can_add_one, print);
    s.pop_back();
  }
}

int main() {
  std::ifstream in("input.txt");
  std::ofstream out("output.txt");
  int n;
  if (!(in >> n) || n < 0 || !out) {
    return 1;
  }

  Strategy can_add_one = All;
  Printer print = [&out](const std::string& s) { out << s << '\n'; };
  std::string mode;
  if (in >> mode) {
    if (mode == "no11") {
      can_add_one = WithoutAdjacentOnes;
    } else if (mode != "all") {
      return 1;
    }
  }

  std::string option;
  if (in >> option) {
    if (option != "numbered") {
      return 1;
    }
    print = WithNumbers(print);
  }

  std::string s;
  Generate(s, n, can_add_one, print);
}
