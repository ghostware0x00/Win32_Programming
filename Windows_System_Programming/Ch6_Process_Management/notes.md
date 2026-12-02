## Process

- A running program which has an assigned PID and resources allocated by the OS is called a Process.

## Threads

- Its the smallest execution unit inside a process.
- It allows multiple tasks to run simultaneously.

## TLS

- TLS stands for Thread Local Storage.
- Its an array like collection of pointers giving each thread the ability to allocate storage to create its own unique data environment.

![Process and Its Threads](./Images/image.png)

## Process Handle Tables

- a data structure maintained by the OS for each individual process to keep track of what system resources are allocated to these processes like (open files, registry keys, threads ... etc ...)

![Process Handle Tables](./Images/image-1.png)


## Inheritable Handles

- This talks about what happens when a child inherits the handle of the parent process.
- The child gains access to :-
  - same access rights to the files, open pipes are transferred to the processes and any changes made by the child process would also be reflected for the parent process.


# Windows Process Management API

## GetCurrentProcess()

- Retrieves the handle of the current process
- The main purpose is to use this handle to inspect, configure or make any operations we want to perform on the current process.

```c
HANDLE GetCurrentProcess(VOID)
```
## Return Values

- If handle fails then returns `INVALID_HANDLE_VALUE` 


## GetCurrentProcessId()

- Gives the current process's ID.

```c
DWORD GetCurrentProcessId();
```

## OpenProcess()

- Opens a handle to an existing process using the process's PID.
- By opening the handle of another process we can control it, monitor it ... etc ...


## Arguments

```c
HANDLE OpenProcess(
  [in] DWORD dwDesiredAccess,
  [in] BOOL  bInheritHandle,
  [in] DWORD dwProcessId
);
```
- **`DWORD dwDesiredAccess`**: defines the exact permissions we want of the target process. These are rights that the new handle we get from the OpenProcess() can use, nothing more.
  - `PROCESS_TERMINATE`	Force-close the target process using TerminateProcess.
  - `PROCESS_VM_READ`	Read the target process's virtual memory using ReadProcessMemory.
  - `PROCESS_VM_WRITE`	Write to the target process's virtual memory using WriteProcessMemory.

- **`BOOL bInheritHANDLE`**: OpenProcess() creates a handle of an exisiting process so here the **bInheritable** denotes the access rights of the child process from the handle we get using OpenProcess()
- **`DWORD dwDesiredAccess`**: The process's PID

## Return Values

- If fails then `INVALID_HANDLE_VALUE`


## CreateProcess()

- launches the application/program/process and creates the primary thread i.e. point to the entry point of the program (such as main, wmain or tmain)

```c
BOOL CreateProcessW(
  LPCWSTR lpApplicationName, 
  LPWSTR lpCommandLine,
  LPSECURITY_ATTRIBUTES lpProcessAttributes,
  LPSECURITY_ATTRIBUTES lpThreadAttributes, 
  BOOL bInheritHandles, 
  DWORD dwCreationFlags,
  LPVOID lpEnvironment, 
  LPCWSTR lpCurrentDirectory, 
  LPSTARTUPINFOW lpStartupInfo,
  LPPROCESS_INFORMATION lpProcessInformation
);
```

## Arguments

- **`lpApplicationName and lpCommandLine`**: The executable path and command-line arguments (the command line buffer must be writable for Unicode calls). If **NULL** is passed then the first white-space delimited token is the program name. **example**: if you pass `notepad.exe file.txt` then it will conside `notepad.exe`

- **`LPSECURITY_ATTRIBUTES lpProcessAttributes and lpThreadAttributes`**: point to the process and thread security. It accepts security descriptors (NULL for defaults). 

- **`BOOL bInheritHandles`**: determines whether the new process inherits the copies of the calling process's inheritable open handles like(files, mappings ... etc ...)

- **`DWORD dwCreationFlags`**: 
    - `CREATE_SUSPENDED` indicates that the primary thread is in a suspended state and will run only when the program calls ResumeThread.
    - `DETACHED_PROCESS` lauches the console application without giving it the console window and without letting it inherit the parent process's console.

    - `CREATE_NEW_CONSOLE` creates a brand-new independent console window for the child process.

    - `CREATE_UNICODE_ENVIRONMENT` should be set if UNICODE (or _UNICODE) is defined (and a custom Unicode environment block is passed in lpEnvironment).

    - `CREATE_NEW_PROCESS_GROUP` makes the new process the root of a new process group, where group ID equals to the new process's ID(`dwProcessID`).

- **`LPVOID lpEnvironment`** points to an environment block holding **environment variables**. For example:- `PATH` or `TEMP` variable. 

- **`LPCWSTR lpCurrentDirectory`** specifies the drive and directory for the new process. If **NULL** the parent's working directory is used.

- **`LPSTARTUPINFO lpStartInfo`** is complex and specifies the main window appearance of the newly created process and standard device handles for the new process. Windows needs to know how to display the new application to the user. Instead of letting the new program open at its default size and position, STARTUPINFO lets your program override those defaults.

## Return Value

- `NON ZERO` if process created successfully
- `ZERO` if failed to create process


## WaitForSingleObject()

- pauses the execution of the calling thread until a specified kernel object becomes signaled or a set time-out interval elapses. 
- This mainly used for synchronization purposes because when we create a process, that process runs asynchronously so both the calling process and the newly created process run solo ... so lets say one process is dependent on the other one so we use this function to synchronize them and use p2 to write to p1 and then read it from there (just an example).
- understand this that after the timer goes out, the process doesn't terminate, for that we need to explicitly call TerminateProcess().

```c
DWORD WaitForSingleObject(
  HANDLE hHandle,
  DWORD  dwMilliseconds
);
```

## Arguments

- **`Handle`**: Handle to a synchronization object (mutex, event, semaphore, process, or thread).

- **`dwMilliseconds`**: Time-out interval in milliseconds (0 for immediate return; INFINITE or 0xFFFFFFFF to wait indefinitely).

## Return Values
	
- **`WAIT_OBJECT_0 (0x00000000)`**: Object is signaled (compare explicitly, as this evaluates to 0).

- **`WAIT_TIMEOUT (0x00000102)`**: Time-out interval elapsed first.

- **`WAIT_ABANDONED (0x00000080)`**: Mutex was abandoned by its owning thread.

- **`WAIT_FAILED`**: Function failed due to an invalid handle or error


## GetProcessTimes()

- used to find out the amount of time the process has consumed.

## Arguments 

```c
BOOL GetProcessTimes(
  [in]  HANDLE     hProcess,
  [out] LPFILETIME lpCreationTime,
  [out] LPFILETIME lpExitTime,
  [out] LPFILETIME lpKernelTime,
  [out] LPFILETIME lpUserTime
);
```

* **`hProcess` (`[in]`):** Handle to the process, requiring `PROCESS_QUERY_INFORMATION` or `PROCESS_QUERY_LIMITED_INFORMATION` rights (or `GetCurrentProcess()`).
* **`lpCreationTime` / `lpExitTime` (`[out]`):** Pointers to `FILETIME` structures for creation and exit timestamps (exit time is undefined if the process is active).
* **`lpKernelTime` / `lpUserTime` (`[out]`):** Pointers to `FILETIME` structures for total kernel-mode and user-mode execution times across all threads.

## Return Value

-  **Nonzero on success**: `0` (or `FALSE`) on failure. Call `GetLastError()` for details.






## TerminateProcess()

- Used to terminate the process using the process's handle.

## Arguments

```c
BOOL TerminateProcess(HANDLE hProcess, UINT uExitCode);
```

- **`HANDLE hProcess`**: The process's handle we want to terminate.
- **`UINT ExitCode`**: The exit status code returned when the process terminates.