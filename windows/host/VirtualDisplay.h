#pragma once
#include <windows.h>
#include <string>

namespace tv::vdd {

struct InstallResult {
    bool ok = false;
    bool cancelled = false;
    std::string error;
};

// Returns true if the Virtual Display Driver (Root\MttVDD) device is installed.
bool isDriverInstalled();

// Returns true if the given GDI display device name (e.g. L"\\\\.\\DISPLAY2") belongs to MttVDD.
bool isVirtualOutput(const std::wstring& deviceName);

// Sends a command to \\.\pipe\MTTVirtualDisplayPipe (returns true if pipe responded).
bool sendPipeCommand(const std::wstring& command, std::string* response = nullptr);

// Writes C:\VirtualDisplayDriver\vdd_settings.xml with the requested monitor count and custom resolution.
bool writeSettingsXml(int monitorCount, int customWidth, int customHeight, std::string& error);

// Ensures virtual display exists at the requested dimensions (applying hiDPI 2x pixel dimensions when requested).
// Requires driver to be installed first.
bool setVirtualDisplay(int width, int height, bool hiDPI, std::string& error);

// Removes active virtual display (sets count=0 and reloads driver).
bool removeVirtualDisplay(std::string& error);

// Returns true if the current process is elevated.
bool isProcessElevated();

} // namespace tv::vdd
