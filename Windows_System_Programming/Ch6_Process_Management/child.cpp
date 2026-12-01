#include <Windows.h>
#include <iostream>
#include <thread> // required for the std::this_thread::sleep_for()
#include <chrono> // required to give time units ... seconds 

int wmain(){
    std::wcout << L"[*] working on child process ..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(5));
    std::wcout << L"[+] child.exe process work is done" << std::endl;
    return 10;
}

