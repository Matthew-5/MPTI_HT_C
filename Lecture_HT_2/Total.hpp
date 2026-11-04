#pragma once

template <typename T>
class Total {
 public:
  Total& operator+=(T x) {
    value_ += x;
    return *this;
  }

  T Value() const { return value_; }

 private:
  T value_{};
};
