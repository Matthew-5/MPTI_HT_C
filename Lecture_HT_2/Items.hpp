#pragma once

#include <iosfwd>
#include <string>

class InventoryItem {
 public:
  virtual ~InventoryItem() = default;
  virtual const std::string& InventoryId() const = 0;
  virtual const std::string& Name() const = 0;
  virtual std::string Describe() const = 0;
  virtual double Energy() const { return 0.0; }
  virtual bool CanNovice() const { return false; }
};

std::ostream& operator<<(std::ostream& out, const InventoryItem& item);
bool operator<(const InventoryItem& a, const InventoryItem& b);

class EnergyConsumer {
 public:
  virtual ~EnergyConsumer() = default;
  virtual double DailyEnergy() const = 0;
};

class NamedItem : public InventoryItem {
 public:
  NamedItem(std::string id, std::string name);
  const std::string& InventoryId() const override;
  const std::string& Name() const override;
  std::string Describe() const override;

 private:
  std::string id_;
  std::string name_;
};

class Transport : public NamedItem {
 public:
  Transport(std::string id, std::string name, int score);
  bool CanNovice() const override;

 protected:
  int Score() const;

 private:
  int score_;
};

class Scooter : public Transport, public EnergyConsumer {
 public:
  Scooter(std::string id, std::string name, double energy, int score);
  double DailyEnergy() const override;
  double Energy() const override;

 private:
  double energy_;
};

class Bike : public Transport {
 public:
  Bike(std::string id, std::string name, int score);
};

class EBike : public Transport, public EnergyConsumer {
 public:
  EBike(std::string id, std::string name, double energy, int score);
  double DailyEnergy() const override;
  double Energy() const override;

 private:
  double energy_;
};

class Tandem : public Transport {
 public:
  Tandem(std::string id, std::string name, int score);
  bool CanNovice() const override;
};

class Helmet : public NamedItem {
 public:
  Helmet(std::string id, std::string name);
};

class Dock : public NamedItem, public EnergyConsumer {
 public:
  Dock(std::string id, std::string name, double energy);
  double DailyEnergy() const override;
  double Energy() const override;

 private:
  double energy_;
};

void Inspect(const Transport& item);
