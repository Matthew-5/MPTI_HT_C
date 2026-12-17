#include <fstream>
#include <functional>
#include <string>

using Strategy = std::function<bool(const std::string&)>;

bool All(const std::string&) { return true; }

bool WithoutAdjacentOnes(const std::string& s) {
  return s.empty() || s.back() == '0';
}

void Generate(std::string& s, int n, const Strategy& can_add_one,
              std::ostream& out) {
  if (static_cast<int>(s.size()) == n) {
    out << s << '\n';
    return;
  }
  s.push_back('0');
  Generate(s, n, can_add_one, out);
  s.pop_back();

  if (can_add_one(s)) {
    s.push_back('1');
    Generate(s, n, can_add_one, out);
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
  std::string mode;
  if (in >> mode) {
    if (mode == "no11") {
      can_add_one = WithoutAdjacentOnes;
    } else if (mode != "all") {
      return 1;
    }
  }

  std::string s;
  Generate(s, n, can_add_one, out);
}
