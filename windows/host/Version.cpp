#include "Version.h"
#include <windows.h>
#include <string>
#include <vector>

namespace tv {

std::string currentVersion() {
    wchar_t buf[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
    if (!n) return "2.0.0";
    std::wstring self(buf, buf + n);
    DWORD handle = 0;
    DWORD size = GetFileVersionInfoSizeW(self.c_str(), &handle);
    if (size > 0) {
        std::vector<uint8_t> data(size);
        if (GetFileVersionInfoW(self.c_str(), 0, size, data.data())) {
            VS_FIXEDFILEINFO* fi = nullptr;
            UINT len = 0;
            if (VerQueryValueW(data.data(), L"\\", reinterpret_cast<void**>(&fi), &len) && fi) {
                int major = HIWORD(fi->dwFileVersionMS);
                int minor = LOWORD(fi->dwFileVersionMS);
                int patch = HIWORD(fi->dwFileVersionLS);
                return std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
            }
        }
    }
    return "2.0.0";
}

}
