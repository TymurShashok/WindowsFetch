#pragma once
#include <windows.h>

class Cursor {
private:
  CONSOLE_CURSOR_INFO cursorInfo;

public:
  Cursor() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    if (console != INVALID_HANDLE_VALUE && console != nullptr) {

      DWORD mode = 0;

      if (GetConsoleMode(console, &mode)) {
        mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING | ENABLE_PROCESSED_OUTPUT;
        SetConsoleMode(console, mode);
        GetConsoleCursorInfo(console, &cursorInfo);
        cursorInfo.bVisible = false;
        SetConsoleCursorInfo(console, &cursorInfo);
      }
    }
  }
  ~Cursor() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    if (console != INVALID_HANDLE_VALUE) {
      GetConsoleCursorInfo(console, &cursorInfo);
      cursorInfo.bVisible = true;
      SetConsoleCursorInfo(console, &cursorInfo);
    }
  }
};