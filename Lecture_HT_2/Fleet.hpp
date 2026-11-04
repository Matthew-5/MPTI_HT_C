#pragma once

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "Items.hpp"

struct FleetStats {
  int count;
  double energy;
};

class Fleet {
 public:
  void Add(std::shared_ptr<InventoryItem> item);
  void Remove(const std::string& id);
  void Focus(const std::string& id);
  std::string ShowFocus() const;
  void List(std::ostream& out) const;
  void Novice(std::ostream& out) const;
  FleetStats Stats() const;
  double PeakEnergy() const;

 private:
  std::shared_ptr<InventoryItem> Find(const std::string& id) const;

  std::vector<std::shared_ptr<InventoryItem>> items_;
  std::weak_ptr<InventoryItem> focus_;
  double peak_energy_ = 0.0;
};
