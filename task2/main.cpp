#include <fstream>
#include <string>

void Generate(std::string& s, int pos, std::ostream& out) {
  if (pos == static_cast<int>(s.size())) {
    out << s << '\n';
    return;
  }
  s[pos] = '0';
  Generate(s, pos + 1, out);
  s[pos] = '1';
  Generate(s, pos + 1, out);
}

int main() {
  std::ifstream in("input.txt");
  std::ofstream out("output.txt");
  int n;
  if (!(in >> n) || n < 0 || !out) {
    return 1;
  }
  std::string s(n, '0');
  Generate(s, 0, out);
}
