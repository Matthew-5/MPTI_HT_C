// Draft владеет буфером char*. Copy-and-swap находится в operator=(const
// Draft&). Move-and-swap находится в operator=(Draft&&): временный объект
// забирает буфер, затем обменивается с текущим. Copy a a и move a a сохраняют
// содержимое. После обычного move b a источник a пуст и снова поддерживает
// append.
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class Draft {
 public:
  Draft() = default;

  ~Draft() { delete[] data_; }

  Draft(const Draft& other) {
    if (other.data_ != nullptr) {
      data_ = new char[other.capacity_];
      size_ = other.size_;
      capacity_ = other.capacity_;
      std::memcpy(data_, other.data_, size_ + 1);
    }
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    swap(temp);
    return *this;
  }

  Draft(Draft&& other) noexcept { swap(other); }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }
    if (text.size() > std::numeric_limits<std::size_t>::max() - size_ - 1) {
      throw std::length_error("draft is too large");
    }
    Reserve(size_ + text.size() + 1);
    std::memcpy(data_ + size_, text.data(), text.size());
    size_ += text.size();
    data_[size_] = '\0';
  }

  void clear() noexcept {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }
    return out << draft.data_;
  }

 private:
  void Reserve(std::size_t required) {
    if (required <= capacity_) {
      return;
    }
    std::size_t capacity = capacity_ == 0 ? 1 : capacity_;
    while (capacity < required) {
      if (capacity > std::numeric_limits<std::size_t>::max() / 2) {
        capacity = required;
        break;
      }
      capacity *= 2;
    }
    char* data = new char[capacity];
    if (size_ != 0) {
      std::memcpy(data, data_, size_);
    }
    data[size_] = '\0';
    delete[] data_;
    data_ = data;
    capacity_ = capacity;
  }

  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) {
    throw std::runtime_error("unexpected arguments");
  }
}

Draft& Get(std::map<std::string, Draft>& drafts, const std::string& name) {
  auto it = drafts.find(name);
  if (it == drafts.end()) {
    throw std::runtime_error("unknown draft");
  }
  return it->second;
}

void Execute(const std::string& cmd, std::istringstream& input,
             std::map<std::string, Draft>& drafts) {
  std::string name;
  if (!(input >> name)) {
    throw std::runtime_error("expected name");
  }
  if (cmd == "new") {
    CheckEnd(input);
    drafts[name].clear();
  } else if (cmd == "show") {
    CheckEnd(input);
    std::cout << Get(drafts, name) << '\n';
  } else if (cmd == "append") {
    std::string text;
    if (!(input >> text)) {
      throw std::runtime_error("expected text");
    }
    CheckEnd(input);
    Get(drafts, name).append(text);
  } else if (cmd == "copy" || cmd == "move") {
    std::string src;
    if (!(input >> src)) {
      throw std::runtime_error("expected source");
    }
    CheckEnd(input);
    Draft& dst = Get(drafts, name);
    Draft& source = Get(drafts, src);
    if (cmd == "copy") {
      dst = source;
    } else {
      dst = std::move(source);
    }
  } else {
    throw std::runtime_error("unknown command");
  }
}

int main() {
  std::map<std::string, Draft> drafts;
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
      Execute(cmd, input, drafts);
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
}
