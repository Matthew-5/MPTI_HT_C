// PairValue требует вывода в ostream и сравнения == с результатом, приводимым к
// bool. Например, Pair<std::vector<int>, int> не подходит: у vector нет
// operator<<. Дополнение: Reversed возвращает новую пару с переставленными
// полями и типами. Команда reverse room i / reverse course i печатает такую
// пару, не меняя журнал.
#include <concepts>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T>
concept PairValue = requires(const T& a, const T& b, std::ostream& out) {
  { out << a } -> std::same_as<std::ostream&>;
  { a == b } -> std::convertible_to<bool>;
};

template <PairValue First, PairValue Second>
class Pair {
 public:
  First first;
  Second second;

  Pair(const First& a, const Second& b) : first(a), second(b) {}

  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << '(' << pair.first << ", " << pair.second << ')';
  }

  Pair<Second, First> Reversed() const { return {second, first}; }
};

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) {
    throw std::runtime_error("unexpected arguments");
  }
}

template <PairValue First, PairValue Second>
void Print(const std::vector<Pair<First, Second>>& journal) {
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }
    std::cout << journal[i];
  }
  std::cout << '\n';
}

template <typename T>
void CheckIndex(const std::vector<T>& journal, int i) {
  if (i < 0 || static_cast<std::size_t>(i) >= journal.size()) {
    throw std::runtime_error("invalid index");
  }
}

template <PairValue First, PairValue Second>
void Compare(std::istringstream& input,
             const std::vector<Pair<First, Second>>& journal) {
  int i;
  int j;
  if (!(input >> i >> j)) {
    throw std::runtime_error("expected indices");
  }
  CheckEnd(input);
  CheckIndex(journal, i);
  CheckIndex(journal, j);
  std::cout << (journal[i] == journal[j] ? "equal\n" : "not equal\n");
}

template <PairValue First, PairValue Second>
void Process(const std::string& cmd, std::istringstream& input,
             std::vector<Pair<First, Second>>& journal) {
  if (cmd == "put") {
    First first;
    Second second;
    if (!(input >> first >> second)) {
      throw std::runtime_error("expected pair");
    }
    CheckEnd(input);
    journal.emplace_back(first, second);
  } else if (cmd == "print") {
    CheckEnd(input);
    Print(journal);
  } else if (cmd == "eq") {
    Compare(input, journal);
  } else if (cmd == "reverse") {
    int i;
    if (!(input >> i)) {
      throw std::runtime_error("expected index");
    }
    CheckEnd(input);
    CheckIndex(journal, i);
    std::cout << journal[i].Reversed() << '\n';
  } else {
    throw std::runtime_error("unknown command");
  }
}

void Find(std::istringstream& input,
          const std::vector<Pair<std::string, int>>& room) {
  std::string name;
  if (!(input >> name)) {
    throw std::runtime_error("expected name");
  }
  CheckEnd(input);
  for (const auto& pair : room) {
    if (pair.first == name) {
      std::cout << pair << '\n';
      return;
    }
  }
  throw std::runtime_error("not found");
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string cmd;
      std::string name;
      if (!(input >> cmd)) {
        throw std::runtime_error("empty command");
      }
      if (cmd == "quit") {
        CheckEnd(input);
        break;
      }
      if (!(input >> name)) {
        throw std::runtime_error("expected journal");
      }
      if (name == "room" && cmd == "find") {
        Find(input, room);
      } else if (name == "room") {
        Process(cmd, input, room);
      } else if (name == "course") {
        Process(cmd, input, course);
      } else {
        throw std::runtime_error("unknown journal");
      }
    } catch (const std::runtime_error&) {
      std::cout << "error\n";
    }
  }
}
