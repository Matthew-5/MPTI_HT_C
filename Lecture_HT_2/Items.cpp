#include "Items.hpp"

#include <ostream>
#include <utility>

#include "Errors.hpp"

std::ostream& operator<<(std::ostream& out, const InventoryItem& item) {
  return out << item.Describe();
}

bool operator<(const InventoryItem& a, const InventoryItem& b) {
  return a.InventoryId() < b.InventoryId();
}

NamedItem::NamedItem(std::string id, std::string name)
    : id_(std::move(id)), name_(std::move(name)) {
  if (id_.empty() || name_.empty()) {
    throw CommandError("empty id or name");
  }
}

const std::string& NamedItem::InventoryId() const { return id_; }

const std::string& NamedItem::Name() const { return name_; }

std::string NamedItem::Describe() const { return id_ + " " + name_; }

Transport::Transport(std::string id, std::string name, int score)
    : NamedItem(std::move(id), std::move(name)), score_(score) {
  const int max_score = 10;
  if (score < 1 || score > max_score) {
    throw CommandError("score must be from 1 to 10");
  }
}

bool Transport::CanNovice() const {
  const int novice_score = 6;
  return score_ >= novice_score;
}

int Transport::Score() const { return score_; }

Scooter::Scooter(std::string id, std::string name, double energy, int score)
    : Transport(std::move(id), std::move(name), score), energy_(energy) {
  if (!(energy_ >= 0)) {
    throw CommandError("energy must be non-negative");
  }
}

double Scooter::DailyEnergy() const { return energy_; }

double Scooter::Energy() const { return DailyEnergy(); }

Bike::Bike(std::string id, std::string name, int score)
    : Transport(std::move(id), std::move(name), score) {}

EBike::EBike(std::string id, std::string name, double energy, int score)
    : Transport(std::move(id), std::move(name), score), energy_(energy) {
  if (!(energy_ >= 0)) {
    throw CommandError("energy must be non-negative");
  }
}

double EBike::DailyEnergy() const { return energy_; }

double EBike::Energy() const { return DailyEnergy(); }

Tandem::Tandem(std::string id, std::string name, int score)
    : Transport(std::move(id), std::move(name), score) {}

bool Tandem::CanNovice() const {
  const int tandem_score = 8;
  return Score() >= tandem_score;
}

Helmet::Helmet(std::string id, std::string name)
    : NamedItem(std::move(id), std::move(name)) {}

Dock::Dock(std::string id, std::string name, double energy)
    : NamedItem(std::move(id), std::move(name)), energy_(energy) {
  if (!(energy_ >= 0)) {
    throw CommandError("energy must be non-negative");
  }
}

double Dock::DailyEnergy() const { return energy_; }

double Dock::Energy() const { return DailyEnergy(); }

void Inspect(const Transport& item) {
  std::string name = item.Name();
  for (char& letter : name) {
    if (letter >= 'A' && letter <= 'Z') {
      letter = static_cast<char>(letter - 'A' + 'a');
    }
  }
  if (name.find("broken") != std::string::npos) {
    throw InspectionError();
  }
}
