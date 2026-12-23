#include<Windows.h>
#include<iostream>

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
	switch (fdwReason) {
	case DLL_PROCESS_ATTACH:
		MessageBoxA(NULL, "DLL Loaded", "Info", MB_OK);
		break;
	default:
		std::cout << "Not sure what reall happened" << std::endl;
	}
}