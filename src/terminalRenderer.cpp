#include "terminalRenderer.hpp"
#include <algorithm>
#include <iomanip>
#include <iostream>

void TerminalRenderer::update(SystemInfo &info) {
  info.upTime = info.formatUpTime();
  info.getRam();
}

void TerminalRenderer::render(const std::vector<std::string> &infoLines) {
  std::string output;

  int j = 0;
  int totalRows = std::max(asciiLoader.lines_.size(), infoLines.size());
  const int gap = 4;

  for (int i = 0; i < totalRows; i++) {
    int lineLen = 0;
    if (i < asciiLoader.lines_.size()) {
      output += asciiLoader.getColor();
      output += asciiLoader.lines_[i];
      output += asciiLoader.resetColor();
      lineLen += asciiLoader.lines_[i].size();
    }

    const size_t pad =
        (asciiLoader.width > lineLen) ? (asciiLoader.width - lineLen) : 0;

    output.append(pad + gap, ' ');

    if (i < infoLines.size()) {
      output += infoLines[i];
    }
    output += "\n";
  }
  std::cout << "\033[H" << output;
}