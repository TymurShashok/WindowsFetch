#pragma once

#include <cstdlib>
#include <cstring>
#include <dxgi1_6.h>
#include <fstream>
#include <intrin.h>
#include <iomanip>
#include <stdexcept>
#include <vector>
#include <windows.h>
#include <wrl/client.h>

#include "ansiColor.hpp"
#include "asciiArtLoader.hpp"
#include "cursor.hpp"

const std::string RESET = "\033[0m"; // Ansi esc command for color reset

struct SystemInfo {
  std::string name;
  std::string os;
  std::string cpu;
  std::string usedRam;
  std::string totalRam;
  std::string upTime;

  std::vector<std::string> gpu;
  int gpuCount = 0;

  std::string getHostName() {

    std::wstring computerName;
    DWORD size = 0;

    GetComputerNameExW(ComputerNameDnsHostname, nullptr, &size);
    computerName.resize(size); // Resizing wstring variable to size of Name;

    if (GetComputerNameExW(ComputerNameDnsHostname, computerName.data(),
                           &size)) {

      computerName.resize(size);
    }

    std::string computerNameString(computerName.begin(), computerName.end());
    return computerNameString;
  }

  std::string getOSName() {

    const char *subKey = "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";

    char buffer[256] = {};
    DWORD bufferSize = sizeof(buffer);

    LSTATUS status =
        RegGetValueA(HKEY_LOCAL_MACHINE, subKey, "ProductName", RRF_RT_REG_SZ,
                     nullptr, buffer,
                     &bufferSize); // Getting OS Name in System Folder

    if (status != ERROR_SUCCESS) {
      return "UNKNOWN OS!";
    }
    std::string osName(buffer);

    char buildBuf[32] = {};
    DWORD buildSize = sizeof(buildBuf);
    if (RegGetValueA(HKEY_LOCAL_MACHINE, subKey, "CurrentBuildNumber",
                     RRF_RT_REG_SZ, nullptr, buildBuf,
                     &buildSize) == ERROR_SUCCESS) {
      char *end = nullptr;
      const long build = std::strtol(buildBuf, &end, 10);

      if (end != buildBuf && build >= 22000) {
        const std::string target = "Windows 10";
        const std::size_t pos = osName.find(target);
        if (pos != std::string::npos) {
          osName.replace(pos, target.size(), "Windows 11");
        }
      }
    }
    return osName;
  }

  std::string getCpuName() {
    char buffer[49] = {0};
    int cpuInfo[4] = {0};

    for (int i = 0; i < 3; ++i) {
      __cpuid(cpuInfo, static_cast<int>(0x80000002u + i));
      memcpy(buffer + i * 16, cpuInfo, sizeof(cpuInfo));
    }

    return buffer;
  }

  void getGpuName() {
    Microsoft::WRL::ComPtr<IDXGIFactory> factory;
    if (FAILED(CreateDXGIFactory(__uuidof(IDXGIFactory), &factory))) {
      throw std::runtime_error("Create DXGI Factory Failed");
    }

    Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
    for (int i = 0; factory->EnumAdapters(i, &adapter) != DXGI_ERROR_NOT_FOUND;
         i++) {

      DXGI_ADAPTER_DESC desc;
      adapter->GetDesc(&desc);

      if (desc.VendorId == 0x1414 && desc.DeviceId == 0x8c)
        continue;

      gpuCount++;
      std::wstring description = desc.Description;
      std::string stringDescription(description.begin(), description.end());
      gpu.push_back(stringDescription);
    }
  }

  std::vector<std::string> initInfoLines(const std::string &color) {
    std::vector<std::string> info;

    info.push_back(color + "Host" + RESET + ": " + name);
    info.push_back(color + "OS" + RESET + ": " + os);
    info.push_back(color + "CPU" + RESET + ": " + cpu);

    for (int i = 0; i < gpu.size(); i++) {
      info.push_back(color + "GPU " + std::to_string(i + 1) + RESET + ": " +
                     gpu[i]);
    }

    info.push_back(color + "Uptime" + RESET + ": " + upTime);
    info.push_back(color + "Memory" + RESET + ": " + usedRam + " / " +
                   totalRam + " GiB");
    return info;
  }

  void getUsedRam() {
    MEMORYSTATUSEX memoryInfo;
    double total = 0.0;
    double available = 0.0;
    double used = 0.0;
    memoryInfo.dwLength = sizeof(MEMORYSTATUSEX);

    if (GlobalMemoryStatusEx(&memoryInfo)) {

      total = memoryInfo.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);
      available = memoryInfo.ullAvailPhys / (1024.0 * 1024.0 * 1024.0);
      used = total - available;
    }

    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << used;
    usedRam = out.str();
  }

  void getTotalRam() {
    MEMORYSTATUSEX memoryInfo;
    double total = 0.0;
    memoryInfo.dwLength = sizeof(MEMORYSTATUSEX);

    if (GlobalMemoryStatusEx(&memoryInfo)) {
      total = memoryInfo.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);
    }

    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << total;
    totalRam = out.str();
  }

  void getRam() {
    getUsedRam();
    getTotalRam();
  }

  SystemInfo() {
    name = getHostName();
    os = getOSName();
    cpu = getCpuName();
    upTime = formatUpTime();
    getGpuName();
    getRam();
  }

  void update() {
    upTime = formatUpTime();
    getUsedRam();
  }

  std::string formatUpTime() {
    long long int uptime = GetTickCount64();

    const int days = uptime / 86400000;
    const int hours = (uptime / 3600000) % 24;
    const int minutes = (uptime / 60000) % 60;

    return std::to_string(days) + " day, " + std::to_string(hours) +
           " hours, " + std::to_string(minutes) + " mins";
  }
};

class TerminalRenderer {
private:
  Cursor cursor;
  AsciiArtLoader asciiLoader;

public:
  TerminalRenderer(AsciiArtLoader loader) { asciiLoader = loader; }

  std::string getColor() const { return asciiLoader.getColor(); }

  void update(SystemInfo &info);
  void render(const std::vector<std::string> &infoLines);
};