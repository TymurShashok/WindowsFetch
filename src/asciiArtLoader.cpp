#include "asciiArtLoader.hpp"

#include <algorithm>
#include <fstream>

void AsciiArtLoader::loadLogo(const std::string &filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open logo file: " + filepath);
  }

  std::string line;
  while (std::getline(file, line)) {
    lines_.push_back(line);
  }

  height = lines_.size();
  for (const std::string &line : lines_) {
    width = std::max(width, line.size());
  }
}