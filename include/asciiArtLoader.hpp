#pragma once

#include <string>
#include <vector>
#include <windows.h>

#include "ansiColor.hpp"

class AsciiArtLoader {
private:
  AnsiColor ansColor_;

public:
  AsciiArtLoader() {};
  AsciiArtLoader(const std::string &path) { loadLogo(path); }

  std::vector<std::string> lines_;
  std::size_t width = 0;
  std::size_t height = 0;

  std::string resetColor() const { return ansColor_.resetColor(); }
  std::string getColor() const { return ansColor_.getColor(); }
  void loadLogo(const std::string &filepath);
};