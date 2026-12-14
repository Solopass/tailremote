#pragma once
#include <windows.h>
#include <string>

namespace tv {
struct ServiceChildExit {
    bool hasExitCode = false;
    DWORD exitCode = 0;
    std::string at;
};
// Wakes the interactive user's display. Does not attach to the secure desktop.
void wakeDisplay();
// Always false. The Remote Unlock service is not installed or started by this build.
bool serviceInstalled();
bool serviceManaged();
ServiceChildExit lastServiceChildExit();
// Deletes a previously installed Remote Unlock service if this process can.
// Does not create or start a service.
int uninstallService();
}
