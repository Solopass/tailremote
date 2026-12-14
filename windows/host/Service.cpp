#include "Service.h"
#include <winsvc.h>

namespace tv {
namespace {
constexpr wchar_t kServiceName[] = L"TailRemote";

struct ScHandle {
    SC_HANDLE h = nullptr;
    ~ScHandle() { if (h) CloseServiceHandle(h); }
    operator SC_HANDLE() const { return h; }
};
}

void wakeDisplay() {
    SetThreadExecutionState(ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED);
    SendNotifyMessageW(HWND_BROADCAST, WM_SYSCOMMAND, SC_MONITORPOWER, -1);
}

bool serviceInstalled() { return false; }
bool serviceManaged() { return false; }
ServiceChildExit lastServiceChildExit() { return {}; }

int uninstallService() {
    ScHandle scm{OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT)};
    if (!scm) return 1;
    ScHandle svc{OpenServiceW(scm, kServiceName, SERVICE_STOP | SERVICE_QUERY_STATUS | DELETE)};
    if (!svc) return GetLastError() == ERROR_SERVICE_DOES_NOT_EXIST ? 0 : 2;
    SERVICE_STATUS status{};
    ControlService(svc, SERVICE_CONTROL_STOP, &status);
    for (int i = 0; i < 50; ++i) {
        SERVICE_STATUS_PROCESS ssp{};
        DWORD needed = 0;
        if (!QueryServiceStatusEx(svc, SC_STATUS_PROCESS_INFO, reinterpret_cast<LPBYTE>(&ssp), sizeof(ssp), &needed) ||
            ssp.dwCurrentState == SERVICE_STOPPED) {
            break;
        }
        Sleep(100);
    }
    if (!DeleteService(svc) && GetLastError() != ERROR_SERVICE_MARKED_FOR_DELETE)
        return 3;
    return 0;
}
}
