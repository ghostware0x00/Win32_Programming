## Threads

- independent unit of execution within a process.
- traditionally when a process is created, it is single threaded so when other threads are created, many/other tasks can be performed parallely
- threads share storage and other resources within a process so a thread can accidentally modify the process's data and lead situations like race conditions.
- each thread has its own stack.


## Windows Thread Management API

## CreateThread

- creates a new thread within the virtual address space of the calling process.

## Arguments

```c
HANDLE CreateThread(
  LPSECURITY_ATTRIBUTES   lpThreadAttributes,
  SIZE_T                  dwStackSize,
  LPTHREAD_START_ROUTINE  lpStartAddress,
  __drv_aliasesMem LPVOID lpParameter,
  DWORD                   dwCreationFlags,
  LPDWORD                 lpThreadId
);
```

* **`lpThreadAttributes`**: Pointer to a `SECURITY_ATTRIBUTES` structure that determines whether the returned handle can be inherited by child processes. Pass `NULL` for default security attributes and a non-inheritable handle.
* **`dwStackSize`**: Initial stack size in bytes. Pass `0` to use the default size for the executable (typically ~1 MB).
* **`lpStartAddress`**: Pointer to the application-defined function (`ThreadProc`) the thread executes. It must accept one `LPVOID` parameter and return a `DWORD`.
    - the thread signature function is `DWORD WINAPI <ThreadFunction>(LPVOID)`. 
* **`lpParameter`**: Single pointer (`LPVOID`) passed to the thread function. To pass multiple values, pack them into a heap-allocated `struct` and cast the pointer back inside the thread function.
* **`dwCreationFlags`**: Controls thread creation behavior:
  * `0`: Thread runs immediately after creation.
  * `CREATE_SUSPENDED`: Thread starts suspended until `ResumeThread` is called.
  * `STACK_SIZE_PARAM_IS_A_RESERVATION`: `dwStackSize` specifies the initial reserve size rather than commit size.
* **`lpThreadId`**: Pointer to a `DWORD` variable that receives the thread identifier. Pass `NULL` on modern Windows versions if you do not need the ID.


## SuspendThread()

- suspending a thread means temporarily pausing the execution of a thread 
  - increments the thread's suspend count by 1 and holds the user-mode execution.
  - thread remains suspended until the suspend count becomes 0.
## Arguments required

```c
DWORD SuspendThread(
  [in] HANDLE hThread
);
```
* **Parameter (`hThread`)**: A valid handle to the thread you want to pause or restart. Do not pass a process handle (`hProcess`), as that will cause an invalid handle error.
  * **Required Access Right**: If you obtain the handle via `OpenThread`, you must request at least `THREAD_SUSPEND_RESUME` (or `THREAD_ALL_ACCESS`). Handles returned directly by `CreateThread` or `CreateProcess` (`PROCESS_INFORMATION.hThread`) already have full access.
## Return Value
- Both return the thread's previous suspend count as a `DWORD` on success, or `(DWORD)-1` (`0xFFFFFFFF`) on failure. Call `GetLastError()` to inspect failures.

## ResumeThread()

- resuming a thread means allowing it to run from the point it got suspended in the first place.
  - decrements the suspend count of the thread by 1.
  - if the count reaches 0, the thread resumes its execution.

## Arguments

```c
DWORD ResumeThread(
  [in] HANDLE hThread
);
```

* **Parameter (`hThread`)**: A valid handle to the thread you want to pause or restart. Do not pass a process handle (`hProcess`), as that will cause an invalid handle error.
  * **Required Access Right**: If you obtain the handle via `OpenThread`, you must request at least `THREAD_SUSPEND_RESUME` (or `THREAD_ALL_ACCESS`). Handles returned directly by `CreateThread` or `CreateProcess` (`PROCESS_INFORMATION.hThread`) already have full access.
## Return Value
- Both return the thread's previous suspend count as a `DWORD` on success, or `(DWORD)-1` (`0xFFFFFFFF`) on failure. Call `GetLastError()` to inspect failures.
