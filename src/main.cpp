#include <chrono>
#include <conio.h>
#include <thread>

#include "asciiArtLoader.hpp"
#include "terminalRenderer.hpp"

int main() {

  SystemInfo info;
  AsciiArtLoader loader("assets/logo.txt");

  TerminalRenderer renderer(loader);

  bool running = true;
  while (running) {

    renderer.render(info.initInfoLines(renderer.getColor()));
    renderer.update(info);

    if (_kbhit()) {
      int ch = _getch();
      if (ch == 'q' || ch == 'Q' || ch == 27) {
        return 0;
      }
    }

    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
  return 0;
}