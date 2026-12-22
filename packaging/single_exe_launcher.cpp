#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <shlobj.h>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

static constexpr int IDR_PAYLOAD = 101;

static uint64_t fnv1a64(const uint8_t* data, size_t len) {
    uint64_t h = 14695981039346656037ULL;
    // Sample every 16 bytes for ultra-fast (<2 ms) hashing of ~12 MB payload + exact size
    for (size_t i = 0; i < len; i += 16) {
        h ^= data[i];
        h *= 1099511628211ULL;
    }
    h ^= static_cast<uint64_t>(len);
    h *= 1099511628211ULL;
    return h;
}

static bool fileExists(const std::wstring& path) {
    DWORD attr = GetFileAttributesW(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES) && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

static bool createDirs(const std::wstring& dir) {
    int res = SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    return (res == ERROR_SUCCESS || res == ERROR_ALREADY_EXISTS || res == ERROR_FILE_EXISTS);
}

static std::wstring getBaseCacheDir() {
    wchar_t path[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, path))) {
        return std::wstring(path) + L"\\EngineersCalculator";
    }
    GetTempPathW(MAX_PATH, path);
    return std::wstring(path) + L"EngineersCalculator";
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR lpCmdLine, int nCmdShow) {
    HRSRC hRes = FindResourceW(hInstance, MAKEINTRESOURCEW(IDR_PAYLOAD), RT_RCDATA);
    if (!hRes) {
        MessageBoxW(nullptr, L"Embedded application payload not found.", L"EngineersCalculator", MB_OK | MB_ICONERROR);
        return 1;
    }

    DWORD payloadSize = SizeofResource(hInstance, hRes);
    HGLOBAL hMem = LoadResource(hInstance, hRes);
    const uint8_t* payloadBytes = static_cast<const uint8_t*>(LockResource(hMem));
    if (!payloadBytes || payloadSize == 0) {
        MessageBoxW(nullptr, L"Failed to load embedded payload.", L"EngineersCalculator", MB_OK | MB_ICONERROR);
        return 1;
    }

    uint64_t hash = fnv1a64(payloadBytes, payloadSize);
    wchar_t hexBuf[32] = {};
    swprintf(hexBuf, 32, L"%016llx", static_cast<unsigned long long>(hash));

    std::wstring cacheDir = getBaseCacheDir() + L"\\rt_" + hexBuf;
    std::wstring exePath  = cacheDir + L"\\MuhendisHesapMakinesi.exe";
    std::wstring readyTag = cacheDir + L"\\.ready";

    if (!fileExists(readyTag) || !fileExists(exePath)) {
        if (!createDirs(cacheDir)) {
            MessageBoxW(nullptr, L"Could not create runtime cache directory.", L"EngineersCalculator", MB_OK | MB_ICONERROR);
            return 1;
        }

        std::wstring zipPath = cacheDir + L"\\payload.zip";
        HANDLE hFile = CreateFileW(zipPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile == INVALID_HANDLE_VALUE) {
            MessageBoxW(nullptr, L"Could not write temporary archive.", L"EngineersCalculator", MB_OK | MB_ICONERROR);
            return 1;
        }
        DWORD written = 0;
        BOOL ok = WriteFile(hFile, payloadBytes, payloadSize, &written, nullptr);
        CloseHandle(hFile);
        if (!ok || written != payloadSize) {
            DeleteFileW(zipPath.c_str());
            MessageBoxW(nullptr, L"Failed to unpack archive to disk.", L"EngineersCalculator", MB_OK | MB_ICONERROR);
            return 1;
        }

        // Extract silently using Windows built-in tar.exe (zero console flash)
        std::wstring tarCmd = L"tar.exe -xf \"" + zipPath + L"\" -C \"" + cacheDir + L"\"";
        std::vector<wchar_t> cmdBuf(tarCmd.begin(), tarCmd.end());
        cmdBuf.push_back(L'\0');

        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi{};

        if (!CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, cacheDir.c_str(), &si, &pi)) {
            DeleteFileW(zipPath.c_str());
            MessageBoxW(nullptr, L"Failed to invoke system archive extractor (tar.exe).", L"EngineersCalculator", MB_OK | MB_ICONERROR);
            return 1;
        }
        WaitForSingleObject(pi.hProcess, INFINITE);
        DWORD exitCode = 1;
        GetExitCodeProcess(pi.hProcess, &exitCode);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        DeleteFileW(zipPath.c_str());

        if (exitCode != 0 || !fileExists(exePath)) {
            MessageBoxW(nullptr, L"Failed to extract application runtime.", L"EngineersCalculator", MB_OK | MB_ICONERROR);
            return 1;
        }

        HANDLE hReady = CreateFileW(readyTag.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_HIDDEN, nullptr);
        if (hReady != INVALID_HANDLE_VALUE) CloseHandle(hReady);
    }

    // Launch the real Qt6 application
    std::wstring appCmd = L"\"" + exePath + L"\"";
    if (lpCmdLine && lpCmdLine[0] != L'\0') {
        appCmd += L" ";
        appCmd += lpCmdLine;
    }
    std::vector<wchar_t> appCmdBuf(appCmd.begin(), appCmd.end());
    appCmdBuf.push_back(L'\0');

    STARTUPINFOW appSi{};
    appSi.cb = sizeof(appSi);
    appSi.dwFlags = STARTF_USESHOWWINDOW;
    appSi.wShowWindow = static_cast<WORD>(nCmdShow);
    PROCESS_INFORMATION appPi{};

    if (!CreateProcessW(exePath.c_str(), appCmdBuf.data(), nullptr, nullptr, FALSE, 0, nullptr, cacheDir.c_str(), &appSi, &appPi)) {
        MessageBoxW(nullptr, L"Failed to start EngineersCalculator.", L"EngineersCalculator", MB_OK | MB_ICONERROR);
        return 1;
    }

    CloseHandle(appPi.hThread);
    CloseHandle(appPi.hProcess);
    return 0;
}
