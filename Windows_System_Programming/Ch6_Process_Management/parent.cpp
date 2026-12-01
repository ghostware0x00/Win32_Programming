#include <Windows.h>
#include <iostream>


int wmain(){
    STARTUPINFOW sI = {0};
    PROCESS_INFORMATION pI;
    // launching the child.exe process
    BOOL success = CreateProcessW(L"child.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL, &sI, &pI);
    if(!success){
        std::wcout << L"[!] failed to launch child.exe process" << std::endl;
        return 1;
    }
    // the parent process waits for the child process to finish first
    DWORD cP = WaitForSingleObject(pI.hProcess, INFINITE);
    if(cP == WAIT_OBJECT_0){ // in other words wait succeeded
        DWORD exitCode = 0;
        GetExitCodeProcess(pI.hProcess, &exitCode);
        std::wcout << L"[Parent] child process finished with exit code: " << exitCode << std::endl;
    } 
    else{
        std::wcout << L"[Parent] Wait failed: " << GetLastError() << std::endl;
    }
    CloseHandle(pI.hProcess);
    CloseHandle(pI.hThread);
    return 0;
}