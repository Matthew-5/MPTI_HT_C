// Команда best печатает запись с наибольшим баллом в формате id:score.
// При равных баллах выбирается первая запись. Пустой журнал — StateError.
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

constexpr int cmaxScore = 10;

class LabError : public std::exception {
 public:
  explicit LabError(const std::string& message) : message_(message) {}
  const char* what() const noexcept override { return message_.c_str(); }

 private:
  std::string message_;
};

class ParseError : public LabError {
 public:
  using LabError::LabError;
};

class RangeError : public LabError {
 public:
  using LabError::LabError;
};

class StateError : public LabError {
 public:
  using LabError::LabError;
};

struct Record {
  int id;
  int score;
};

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) {
    throw ParseError("unexpected arguments");
  }
}

void Add(std::vector<Record>& journal, int id, int score) {
  if (score < 0 || score > cmaxScore) {
    throw RangeError("score out of range");
  }
  journal.push_back({id, score});
}

void Undo(std::vector<Record>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void List(const std::vector<Record>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }
    std::cout << journal[i].id << ':' << journal[i].score;
  }
  std::cout << '\n';
}

Record Best(const std::vector<Record>& journal) {
  if (journal.empty()) {
    throw StateError("journal is empty");
  }
  Record best = journal[0];
  for (const Record& record : journal) {
    if (record.score > best.score) {
      best = record;
    }
  }
  return best;
}

bool Execute(const std::string& line, std::vector<Record>& journal) {
  std::istringstream input(line);
  std::string cmd;
  if (!(input >> cmd)) {
    throw ParseError("empty command");
  }
  if (cmd == "add") {
    int id;
    int score;
    if (!(input >> id >> score)) {
      throw ParseError("expected id and score");
    }
    CheckEnd(input);
    Add(journal, id, score);
    return true;
  }
  CheckEnd(input);
  if (cmd == "undo") {
    Undo(journal);
  } else if (cmd == "list") {
    List(journal);
  } else if (cmd == "best") {
    Record best = Best(journal);
    std::cout << best.id << ':' << best.score << '\n';
  } else if (cmd == "stop") {
    return false;
  } else {
    throw ParseError("unknown command");
  }
  return true;
}

int main() {
  std::vector<Record> journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      if (!Execute(line, journal)) {
        break;
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
