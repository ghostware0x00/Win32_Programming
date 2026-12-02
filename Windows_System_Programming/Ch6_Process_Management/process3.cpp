#include <Windows.h>
#include <iostream>
#include <thread>
#include <chrono>


double FileTimetoNanoSeconds(const FILETIME &ft){
    ULARGE_INTEGER ns;
    ns.LowPart = ft.dwLowDateTime;
    ns.HighPart = ft.dwHighDateTime;
    return static_cast<double>(ns.QuadPart);
}


int wmain(){
    /*
        we are going to checkout GetProcessTimes
        GetProcessTimes() windows function is used to determine the amount of time a process has consumed
        arguments required by GetProcessTimes() :-
        <------------------------------------------>
        BOOL GetProcessTimes(
            [in]  HANDLE     hProcess,
            [out] LPFILETIME lpCreationTime,
            [out] LPFILETIME lpExitTime,
            [out] LPFILETIME lpKernelTime,
            [out] LPFILETIME lpUserTime
        );
        • hProcess ([in]): Handle to the process, requiring PROCESS_QUERY_INFORMATION or PROCESS_QUERY_LIMITED_INFORMATION rights (or GetCurrentProcess()).
        • lpCreationTime / lpExitTime ([out]): Pointers to FILETIME structures for creation and exit timestamps (exit time is undefined if the process is active).
        • lpKernelTime / lpUserTime ([out]): Pointers to FILETIME structures for total kernel-mode and user-mode execution times across all threads

        Return Values
        Nonzero on success; 0 (or FALSE) on failure. Call GetLastError() for details.
    */
    for(int i=0; i<50000000ULL; i++){}
    FILETIME ftCreation, ftExit, ftKernel, ftUser;
    if(GetProcessTimes(GetCurrentProcess(), &ftCreation, &ftExit, &ftKernel, &ftUser)){
        std::wcout << L"kernel time(in nanoseconds): " << FileTimetoNanoSeconds(ftKernel) << std::endl;
        std::wcout << L"User Time(in nanoseconds): " << FileTimetoNanoSeconds(ftUser) << std::endl;
    }
    else{
        std::wcout << L"[!] retrieving process time failed" << std::endl;
        return -1;
    }
    return 0;
}