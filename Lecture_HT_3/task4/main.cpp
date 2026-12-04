// Своя команда filter_priority k оставляет заявки с priority >= k.
// IsCourse — именованный функтор. Apply получает правило через std::function.
// Для sort_priority используется лямбда, для filter_priority — лямбда с
// захватом k.
#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  explicit IsCourse(int course) : course_(course) {}

  bool operator()(const Request& request) const {
    return request.course == course_;
  }

 private:
  int course_;
};

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) {
    throw std::runtime_error("unexpected arguments");
  }
}

void Apply(std::vector<Request>& requests,
           const std::function<bool(const Request&)>& keep) {
  auto end = std::remove_if(
      requests.begin(), requests.end(),
      [&keep](const Request& request) { return !keep(request); });
  requests.erase(end, requests.end());
}

void Print(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }
    const Request& request = requests[i];
    std::cout << request.id << ':' << request.course << ':' << request.priority;
  }
  std::cout << '\n';
}

void Filter(const std::string& cmd, std::istringstream& input,
            std::vector<Request>& requests) {
  int k;
  if (!(input >> k)) {
    throw std::runtime_error("expected filter argument");
  }
  CheckEnd(input);
  if (cmd == "filter_course") {
    Apply(requests, IsCourse(k));
  } else {
    Apply(requests,
          [k](const Request& request) { return request.priority >= k; });
  }
}

void Execute(const std::string& cmd, std::istringstream& input,
             std::vector<Request>& requests) {
  if (cmd == "add") {
    Request request;
    if (!(input >> request.id >> request.course >> request.priority)) {
      throw std::runtime_error("expected request");
    }
    CheckEnd(input);
    requests.push_back(request);
  } else if (cmd == "print") {
    CheckEnd(input);
    Print(requests);
  } else if (cmd == "filter_course" || cmd == "filter_priority") {
    Filter(cmd, input, requests);
  } else if (cmd == "sort_priority") {
    CheckEnd(input);
    std::stable_sort(requests.begin(), requests.end(),
                     [](const Request& a, const Request& b) {
                       return a.priority > b.priority;
                     });
  } else {
    throw std::runtime_error("unknown command");
  }
}

int main() {
  std::vector<Request> requests;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string cmd;
      if (!(input >> cmd)) {
        throw std::runtime_error("empty command");
      }
      if (cmd == "quit") {
        CheckEnd(input);
        break;
      }
      Execute(cmd, input, requests);
    } catch (const std::runtime_error&) {
      std::cout << "error\n";
    }
  }
}
