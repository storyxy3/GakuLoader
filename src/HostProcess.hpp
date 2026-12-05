// SPDX-License-Identifier: GPL-3.0-only
//
// See LICENSE and LICENSES/GakuLoader-Plugin-Exception.txt.

#pragma once
#include <windows.h>
#include <shellapi.h>
#include <cwchar>

namespace GakuLoader {

enum class HostProcess { Other, Dmm, TrueEnd };

// Assigned once on process attach, before any startup worker runs.
inline HostProcess g_hostProcess = HostProcess::Other;

inline HostProcess ChooseHostProcess(const wchar_t* executable) {
    const wchar_t* name = std::wcsrchr(executable, L'\\');
    name = name ? name + 1 : executable;
    if (lstrcmpiW(name, L"gakumas.exe") == 0) return HostProcess::Dmm;
    if (std::wcscmp(name, L"TrueEnd.exe") == 0) return HostProcess::TrueEnd;
    return HostProcess::Other;
}

inline bool HasTrueEndOptIn(const wchar_t* commandLine) {
    int count = 0;
    wchar_t** arguments = CommandLineToArgvW(commandLine, &count);
    if (!arguments) return false;
    bool enabled = false;
    for (int index = 1; index < count; ++index) {
        if (std::wcscmp(arguments[index], L"--gakuloader") == 0) {
            enabled = true;
            break;
        }
    }
    LocalFree(arguments);
    return enabled;
}

} // namespace GakuLoader
