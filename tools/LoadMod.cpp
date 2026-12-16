#include <windows.h>
#include <tlhelp32.h>
#include <iostream>

DWORD FindProcessId(const wchar_t* processName) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W entry = { sizeof(entry) };
    if (Process32FirstW(snap, &entry)) {
        do {
            if (_wcsicmp(entry.szExeFile, processName) == 0) {
                CloseHandle(snap);
                return entry.th32ProcessID;
            }
        } while (Process32NextW(snap, &entry));
    }
    CloseHandle(snap);
    return 0;
}

int main() {
    // Legacy injector, superseded by the winmm.dll proxy. Point this at
    // wherever you built the DLL.
    const char* dllPath = "RadioVolumeMod.dll";
    
    DWORD pid = FindProcessId(L"larp.exe");
    if (!pid) pid = FindProcessId(L"game_scarlett_master.exe");
    if (!pid) {
        std::cout << "FEJL: Kunne ikke finde larp.exe! Start spillet foerst.\n";
        system("pause");
        return 1;
    }
    std::cout << "Fandt proces PID: " << pid << "\n";

    HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!hProc) {
        std::cout << "FEJL: OpenProcess fejlede (Kode " << GetLastError() << "). Hoegreklik og koer LoadMod.exe som ADMINISTRATOR!\n";
        system("pause");
        return 1;
    }

    void* allocMem = VirtualAllocEx(hProc, nullptr, strlen(dllPath) + 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    WriteProcessMemory(hProc, allocMem, dllPath, strlen(dllPath) + 1, nullptr);

    HANDLE hThread = CreateRemoteThread(hProc, nullptr, 0, (LPTHREAD_START_ROUTINE)LoadLibraryA, allocMem, 0, nullptr);
    if (!hThread) {
        std::cout << "FEJL: CreateRemoteThread fejlede (Kode " << GetLastError() << ").\n";
        system("pause");
        return 1;
    }

    WaitForSingleObject(hThread, INFINITE);
    DWORD exitCode = 0;
    GetExitCodeThread(hThread, &exitCode);

    if (exitCode == 0) {
        std::cout << "FEJL: LoadLibraryA returnerede 0 (DLL kunne ikke indlaeses fra stien).\n";
    } else {
        std::cout << "SUCCES! RadioVolumeMod.dll er indlaest i spillet!\n";
    }

    CloseHandle(hThread);
    CloseHandle(hProc);
    system("pause");
    return 0;
}
