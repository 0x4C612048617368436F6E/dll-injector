#include<Windows.h>
#include<iostream>

typedef HMODULE(*_LoabLibraryA)(LPCSTR lpLibFileName);
int main() {
	char nameOfModuleToInject[] = "C:\\Users\\benja\\source\\repos\\dll_Injection\\x64\\Debug\\dll_Injection.dll";
	//Every application will defintely use Kernel32.dll, so can utilise that
	HMODULE HKernel32 = GetModuleHandleA("kernel32.dll");
	if (!HKernel32) {
		std::cout << "Unable to load module" << std::endl;
		exit(EXIT_FAILURE);
	}

	_LoabLibraryA pointerToLoadLibrary = (_LoabLibraryA)GetProcAddress(HKernel32, "LoadLibraryA");
	if (!pointerToLoadLibrary) {
		std::cout << "Unable to load function" << std::endl;
		exit(EXIT_FAILURE);
	}
	//process ID of my current MSPaint is 19140
	HANDLE hndToMsPaint = OpenProcess(PROCESS_VM_OPERATION | PROCESS_VM_WRITE, FALSE, 19140);
	if (!hndToMsPaint){
		std::cout << "Unable to open process" << std::endl;
		exit(EXIT_FAILURE);
	}
	LPVOID pointerToAllocatedMemoryInAnotherProcess = VirtualAllocEx(hndToMsPaint, NULL, sizeof(nameOfModuleToInject), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (!pointerToAllocatedMemoryInAnotherProcess) {
		std::cout << "Unable to allocate memory" << std::endl;
		exit(EXIT_FAILURE);
	}
	//now copy dll name to allocated space
	SIZE_T numOfBytesWritten = 0;
	if (WriteProcessMemory(hndToMsPaint, pointerToAllocatedMemoryInAnotherProcess, nameOfModuleToInject, sizeof(nameOfModuleToInject), &numOfBytesWritten) == 0) {
		std::cout << "Unable to write to process memory" << std::endl;
		exit(EXIT_FAILURE);
	}
	DWORD remoteThreadId = 0;
	//create thread
	HANDLE remoteThreadRunningInAddressSpaceOfDifferenteProcess = CreateRemoteThread(hndToMsPaint, NULL, 0, (LPTHREAD_START_ROUTINE)pointerToLoadLibrary, pointerToAllocatedMemoryInAnotherProcess, 0, &remoteThreadId);
	if (!remoteThreadRunningInAddressSpaceOfDifferenteProcess) {
		std::cout << "Unable to allocate memory" << std::endl;
		exit(EXIT_FAILURE);
	}

	DWORD signaled = WaitForSingleObject(remoteThreadRunningInAddressSpaceOfDifferenteProcess, INFINITE);
	switch (signaled) {
	case WAIT_ABANDONED:
		std::cout << "The specified object is a mutex object that was not released by the thread that owned the mutex object before the owning thread terminated" << std::endl;
		break;
	case WAIT_OBJECT_0:
		std::cout << "The state of the specified object is signaled" << std::endl;
		break;
	case WAIT_TIMEOUT:
		std::cout << "The time-out interval elapsed, and the object's state is nonsign" << std::endl;
		break;
	case WAIT_FAILED:
		std::cout << "The function has failed" << std::endl;
		break;
	}

	return 0;

}