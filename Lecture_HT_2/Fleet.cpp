#include "Fleet.hpp"

#include <algorithm>
#include <ostream>

#include "Errors.hpp"
#include "Total.hpp"

std::shared_ptr<InventoryItem> Fleet::Find(const std::string& id) const {
  for (const auto& item : items_) {
    if (item->InventoryId() == id) {
      return item;
    }
  }
  return nullptr;
}

void Fleet::Add(std::shared_ptr<InventoryItem> item) {
  if (Find(item->InventoryId())) {
    throw CommandError("duplicate id");
  }
  items_.push_back(item);
  double energy = Stats().energy;
  if (energy > peak_energy_) {
    peak_energy_ = energy;
  }
}

double Fleet::PeakEnergy() const { return peak_energy_; }

void Fleet::Remove(const std::string& id) {
  for (auto it = items_.begin(); it != items_.end(); ++it) {
    if ((*it)->InventoryId() == id) {
      items_.erase(it);
      return;
    }
  }
  throw CommandError("unknown id");
}

void Fleet::Focus(const std::string& id) {
  auto item = Find(id);
  if (!item) {
    throw CommandError("unknown id");
  }
  focus_ = item;
}

std::string Fleet::ShowFocus() const {
  auto item = focus_.lock();
  if (!item) {
    return "expired";
  }
  return item->Describe();
}

void Fleet::List(std::ostream& out) const {
  std::vector<std::shared_ptr<InventoryItem>> sorted = items_;
  std::sort(sorted.begin(), sorted.end(),
            [](const auto& a, const auto& b) { return *a < *b; });
  for (const auto& item : sorted) {
    out << *item << '\n';
  }
}

void Fleet::Novice(std::ostream& out) const {
  for (const auto& item : items_) {
    if (item->CanNovice()) {
      out << *item << '\n';
    }
  }
}

FleetStats Fleet::Stats() const {
  Total<int> count;
  Total<double> energy;
  for (const auto& item : items_) {
    count += 1;
    energy += item->Energy();
  }
  return {count.Value(), energy.Value()};
}
