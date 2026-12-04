// Страж моделирует захват принтера: Printer::busy хранит состояние ресурса.
// При исключении released печатается из деструктора до error, затем проверяется
// free. Дополнение: PrintCopies(count) моделирует печать нескольких копий;
// count > 0. Копирование и перемещение стража запрещены, поэтому двойного
// освобождения нет.
#include <iostream>
#include <stdexcept>
#include <string>

struct Printer {
  std::string name;
  bool busy = false;
};

class PrinterGuard {
 public:
  explicit PrinterGuard(Printer& printer) : printer_(printer) {
    if (printer_.busy) {
      throw std::runtime_error("printer is busy");
    }
    printer_.busy = true;
    std::cout << "acquired " << printer_.name << '\n';
  }

  ~PrinterGuard() {
    printer_.busy = false;
    std::cout << "released " << printer_.name << '\n';
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;
  PrinterGuard(PrinterGuard&&) = delete;
  PrinterGuard& operator=(PrinterGuard&&) = delete;

  void use() const {
    Check();
    std::cout << "using " << printer_.name << '\n';
  }

  void PrintCopies(int count) const {
    Check();
    if (count <= 0) {
      throw std::invalid_argument("copy count must be positive");
    }
    std::cout << "printing " << count << " copies on " << printer_.name << '\n';
  }

 private:
  void Check() const {
    if (!printer_.busy) {
      throw std::logic_error("printer is not acquired");
    }
  }

  Printer& printer_;
};

void ShowState(const Printer& printer) {
  std::cout << (printer.busy ? "busy\n" : "free\n");
}

int main() {
  Printer printer{"lab-printer"};
  {
    PrinterGuard guard(printer);
    guard.use();
  }
  ShowState(printer);

  try {
    PrinterGuard guard(printer);
    throw std::runtime_error("simulated failure");
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  ShowState(printer);

  {
    PrinterGuard guard(printer);
    guard.PrintCopies(2);
  }
  ShowState(printer);
}
