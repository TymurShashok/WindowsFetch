#pragma once

#include <string>

class AnsiColor {
private:
  std::string color_ = "\033[38;2;163;230;53m";

public:
  std::string getColor() const { return color_; }
  std::string resetColor() const { return "\033[0m"; }
};