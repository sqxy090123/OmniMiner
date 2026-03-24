#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#include <tlhelp32.h>
#include <winring0.h>  // WinRing0 API
#pragma comment(lib, "WinRing0.lib")
#endif

#ifdef __linux__
#include <unistd.h>
#include <sys/resource.h>
#include <pthread.h>
#endif

void set_process_priority(int priority) {
#ifdef _WIN32
    HANDLE hProcess = GetCurrentProcess();
    if (priority == 1) {
        SetPriorityClass(hProcess, HIGH_PRIORITY_CLASS);
    } else {
        SetPriorityClass(hProcess, NORMAL_PRIORITY_CLASS);
    }
#else
    int which = PRIO_PROCESS;
    id_t pid = getpid();
    int value = (priority == 1) ? -10 : 0;
    setpriority(which, pid, value);
#endif
}

void maximize_cpu_performance(void) {
#ifdef _WIN32
    // 使用WinRing0设置CPU倍频和电压（需要驱动已加载）
    // 示例：设置所有核心为最大性能
    DWORD cpuCount = 0;
    GetLogicalProcessorInformation(NULL, &cpuCount);
    // 实际WinRing0操作需要调用其API，例如：
    // WriteMSR(0x1A0, 0x850089); // 禁用节能
    // 这里只是框架，实际需要根据CPU型号调整
    // 更多代码见WinRing0文档
#else
    // Linux: 使用cpufreq-set
    system("cpufreq-set -g performance");
    // 也可通过sysfs直接设置
#endif
}

void maximize_gpu_performance(void) {
#ifdef _WIN32
    // 可以通过NVAPI或ADL（AMD）设置，这里简化
    // 或者通过设置电源方案
    system("powercfg -setactive 8c5e7fda-e8bf-4a96-9a85-a6e23a8c635c"); // 高性能
#else
    // Linux: 设置nvidia-smi或radeontop
    system("nvidia-smi -pm 1"); // 持久模式
    system("nvidia-smi -ac 5001,1590"); // 固定频率
#endif
}

void kill_other_gui_apps(void) {
#ifdef _WIN32
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(PROCESSENTRY32);
    if (Process32First(hSnapshot, &pe)) {
        do {
            // 检查是否有窗口（GUI）
            HWND hWnd = FindWindow(NULL, pe.szExeFile);
            if (hWnd && IsWindowVisible(hWnd) && !IsIconic(hWnd)) {
                // 终止进程
                HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
                if (hProcess) {
                    TerminateProcess(hProcess, 0);
                    CloseHandle(hProcess);
                }
            }
        } while (Process32Next(hSnapshot, &pe));
    }
    CloseHandle(hSnapshot);
#endif
}

int get_cpu_core_count(void) {
#ifdef _WIN32
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    return sysinfo.dwNumberOfProcessors;
#else
    return sysconf(_SC_NPROCESSORS_ONLN);
#endif
}

void set_cpu_affinity(int thread_id, int core_id) {
#ifdef _WIN32
    HANDLE hThread = GetCurrentThread();
    DWORD_PTR mask = 1ULL << core_id;
    SetThreadAffinityMask(hThread, mask);
#else
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);
    pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);
#endif
}

void install_windriver(void) {
#ifdef _WIN32
    // 需要管理员权限，调用WinRing0的驱动安装函数
    // 实际可执行：rundll32 setupapi.dll,InstallHinfSection DefaultInstall 132 WinRing0.inf
    system("rundll32 setupapi.dll,InstallHinfSection DefaultInstall 132 WinRing0.inf");
#endif
}

void uninstall_windriver(void) {
#ifdef _WIN32
    // 卸载驱动
    system("rundll32 setupapi.dll,InstallHinfSection DefaultUninstall 132 WinRing0.inf");
#endif
}