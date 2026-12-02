#include <Windows.h>
#include <iostream>

DWORD WINAPI WorkerThread(LPVOID data){
    int value = *(int*)data;
    std::wcout << "[+] value received by worker thread: " << value << std::endl;
    return 0;
}


int wmain(){
    int *data = (int*)std::malloc(sizeof(int));
    *data = 42; // store 42 
    HANDLE hThread = CreateThread(NULL, 0, WorkerThread, data, 0, NULL);
    if(hThread == INVALID_HANDLE_VALUE){
        std::wcout << L"[!] failed to create new thread" << std::endl;
        std::wcout << GetLastError << std::endl;
        return 1;
    }
    if(!(WaitForSingleObject(hThread, 3000))){ // this makes sure the main thread waits atleast for 3 seconds for the other thread to finish its job before the main thread proceeds. This makes sure the main thread doesn't automatically terminate without the worker thread finishes its job
        std::wcout << L"[!] waiting for thread failed" << std::endl;
        std::wcout << GetLastError() << std::endl;
        return 2;
    }
    CloseHandle(hThread);
    std::free(data);
    std::wcout << "[*] back to main thread ... exiting program" << std::endl;
    return 0;
}