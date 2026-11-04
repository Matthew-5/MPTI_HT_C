#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

#include "Errors.hpp"
#include "Fleet.hpp"
#include "Items.hpp"

void CheckEnd(std::istringstream& input) {
  std::string extra;
  if (input >> extra) {
    throw CommandError("too many arguments");
  }
}

std::shared_ptr<InventoryItem> MakeTransport(std::istringstream& input,
                                             const std::string& type,
                                             const std::string& id,
                                             const std::string& name) {
  std::unique_ptr<Transport> item;
  if (type == "bike" || type == "tandem") {
    int score;
    if (!(input >> score)) {
      throw CommandError("bad arguments");
    }
    CheckEnd(input);
    if (type == "bike") {
      item = std::make_unique<Bike>(id, name, score);
    } else {
      item = std::make_unique<Tandem>(id, name, score);
    }
  } else {
    double energy;
    int score;
    if (!(input >> energy >> score)) {
      throw CommandError("bad arguments");
    }
    CheckEnd(input);
    if (type == "scooter") {
      item = std::make_unique<Scooter>(id, name, energy, score);
    } else {
      item = std::make_unique<EBike>(id, name, energy, score);
    }
  }
  Inspect(*item);
  return std::shared_ptr<InventoryItem>(std::move(item));
}

std::shared_ptr<InventoryItem> MakeItem(std::istringstream& input) {
  std::string type;
  std::string id;
  std::string name;
  if (!(input >> type >> id >> name)) {
    throw CommandError("bad arguments");
  }
  if (type == "scooter" || type == "bike" || type == "ebike" ||
      type == "tandem") {
    return MakeTransport(input, type, id, name);
  }
  if (type == "helmet") {
    CheckEnd(input);
    return std::make_shared<Helmet>(id, name);
  }
  if (type == "dock") {
    double energy;
    if (!(input >> energy)) {
      throw CommandError("bad arguments");
    }
    CheckEnd(input);
    return std::make_shared<Dock>(id, name, energy);
  }
  throw CommandError("unknown item type");
}

void PrintReport(Fleet& fleet, const std::string& command) {
  if (command == "list") {
    fleet.List(std::cout);
  } else if (command == "novice") {
    fleet.Novice(std::cout);
  } else if (command == "show_focus") {
    std::cout << fleet.ShowFocus() << '\n';
  } else if (command == "energy") {
    std::cout << fleet.Stats().energy << '\n';
  } else if (command == "peak_energy") {
    std::cout << fleet.PeakEnergy() << '\n';
  } else if (command == "stats") {
    FleetStats stats = fleet.Stats();
    std::cout << stats.count << ' ' << stats.energy << '\n';
  }
}

bool RunCommand(Fleet& fleet, const std::string& line) {
  std::istringstream input(line);
  std::string command;
  if (!(input >> command)) {
    return true;
  }
  if (command == "quit") {
    CheckEnd(input);
    return false;
  }
  if (command == "add") {
    fleet.Add(MakeItem(input));
    return true;
  }
  if (command == "focus" || command == "remove") {
    std::string id;
    if (!(input >> id)) {
      throw CommandError("bad arguments");
    }
    CheckEnd(input);
    if (command == "focus") {
      fleet.Focus(id);
    } else {
      fleet.Remove(id);
    }
    return true;
  }
  if (command == "list" || command == "novice" || command == "energy" ||
      command == "stats" || command == "show_focus" ||
      command == "peak_energy") {
    CheckEnd(input);
    PrintReport(fleet, command);
    return true;
  }
  throw CommandError("unknown command");
}

int main() {
  Fleet fleet;
  std::cout << std::fixed << std::setprecision(1);
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      if (!RunCommand(fleet, line)) {
        break;
      }
    } catch (const FleetError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
