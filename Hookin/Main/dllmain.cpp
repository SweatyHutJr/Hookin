// Whenever making a DLL, right click the name of your project, in this case "Hookin"
// Go to C++ -> Precompiled Headers -> Not Using Precompiled Headers. This just makes it so you dont have to include "pch.h".
// Now delete framework.h, pch.h and pch.cpp or you will get compile error. 

// Whenever you create a new folder or file in Visual studio it doesn't reflect in the windows file explorer
// This can be confusing so if you extend or drag out your solution explorer more
// you should see a button for "Show all files." This makes it so when you actually create a folder/file
// it also gets created in the file explorer or directory in windows

// Includes are just imported libraries that are full of functions that we need
// Like cstdio is used for console because the library contains the function for the console to be created
// instead of manually finding the console, opening it, making permissions etc.

// Windows API is used in most cheats whether internal or external
// They contain functions like ReadProcessMemory and WriteProcessMemory which is typically used by externals
// In this case i just want to be able to log user input whenever a key is pressed, GetAsyncKeyState
#include <Windows.h>
// Minhook is minimalistic hoooking. This is used for hooking functions
// Hooking is kinda complicated in its own way but you should get used to including it
// Sometimes you will get the error "Cannot open input file 'C;\..." meaning you dont have the .lib
// Go to the minhook page, download source, build the latest one then copy and paste the .lib that sits in the 
// includes folder in the MinHook folder after building
// If you can't compile it just comment it out as we don't use it in this code but its useful to know 
#include <Minhook.h>
// cstdio is just for the console 
#include <cstdio>
// Offsets.hpp is where the entityList, localplayerPawn is, ViewMatrix, etc.
#include "../Offsets/offsets.hpp"
// CLient_dll holds structures like CSPlayerPawn which contains the pawns properties like VecOldOrigin (Coordinaates) and m_iHealth which is the health value of pawn
#include "../Offsets/client_dll.hpp"
// Buttons.hpp is what it sounds like, if you want your code to attack (shoot) then you use the attack offset
#include "../Offsets/buttons.hpp"

// MAKE SURE WHEN BUILDING THAT ITS ON RELEASE X64



// This is the int main() of DLL files, if you want to run code it needs to be in this block
DWORD WINAPI MainThread(LPVOID lpParam) {
    HMODULE hModule = (HMODULE)lpParam;

    // Creating console, can look into each line if you want but not needed
    AllocConsole();
    FILE* f = nullptr;
    freopen_s(&f, "CONOUT$", "w", stdout);

    // So we store all of our offsets in the offsets folder
    // Make sure you dump the game using cs2_dumper so their up to date
    // If not up to date your cheat won't work at all 
    printf("Waiting for client.dll...\n");

    //Initializing clientBase, this is just best practice
    uintptr_t clientBase = 0;
    while (!(clientBase = (uintptr_t)GetModuleHandleW(L"client.dll")))
        Sleep(500);

    printf("client.dll found!\n");

    printf("Waiting for local player to spawn..\n");
    uintptr_t localPlayerPawn = 0;
    while (localPlayerPawn == 0) {
        localPlayerPawn = *reinterpret_cast<uintptr_t*>(clientBase + cs2_dumper::offsets::client_dll::dwLocalPlayerPawn);
        Sleep(100);
    }

    uintptr_t newLocalPlayerPawn = localPlayerPawn;
    printf("Local player has spawned!\n");

    // While true means this loop will always run unless you break AKA return false. So this stops the program from doing something once and makes it always run
    // Code like aimbot, BHOP, triggerbot, anything that always needs to run goes in the while loop
    // I only want to find the localPlayer once so my code doesn't run something like Aimbot or Triggerbot in the main menu
    while (true) {
        // GetAsyncKeyState is a key, in this case VK_F11.
        // Were using an if statement, so if this button, F11, isn't pressed we move on with the rest of the code
        // But if it is pressed we break; which returns false and stops the while loop
        if (GetAsyncKeyState(VK_F11) & 1)
            break;


        // Constantly reading localPlayer to see if the player joined a new game
        // *reinterpret_cast<uintptr_t*> is how you dereference a pointer to read the actual value that lives in that memory address
        // In this case we want to read 8 bytes because the local player is an interger.
        // We also need to constantly read localPlayerPawn address thus its in the while loop. If we don't constantly read the while loop then localPlayerPawn
        // address neever changes 
        localPlayerPawn = *reinterpret_cast<uintptr_t*>(clientBase + cs2_dumper::offsets::client_dll::dwLocalPlayerPawn);
        // Earlier in the code after getting the localPlayer value we assigned the same value to newLocalPlayerPawn
        // This is basically session handling. If our newLocalPlayerPawn doesn't equal (!=) localPlayerPawn then we know a new localPlayerPawn has spawned
        if (newLocalPlayerPawn != localPlayerPawn) {
            printf("New local player pawn has spawned!\n");
            // We redefine newLocalPlayerPawn to equal the new localPlayerPawn because if we don't then the if statement will always run
            // as newLocalPlayerPawn would always not equal localPlayerPawn
            newLocalPlayerPawn = localPlayerPawn;

            // You can use a boolean like newSession; to maybe tell your ESP to now refresh the cache or to start hooking functions again
            // // It would look like this:
            // newSession = true;
            // printf("New session created!\n");
        }
        // Sleep tells our program to sleep for x many miliseconds. In this case 1 milisecond. Stops CPU from reaching 100% Usage
        //  If your code runs slow and you have sleep set to like 20 you may want to lower it to provide more CPU resources
        Sleep(1);
    }




    // If console is open then close when breaking out of while loop AKA pressing F11
    if (f) fclose(f);
    FreeConsole();
    // Stop our thread from executing our code
    // A thread in windows is basically the worker of code. A thread is what actually executes our code. If we dont assign our program a thread it may never run
    // Or be inconsistent in running as we'd have to fight with the other DLLs for runtime.
    FreeLibraryAndExitThread(hModule, 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        // Creating thread so our code can run 
        HANDLE t = CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, nullptr);
        if (t) CloseHandle(t);
    }
    else if (reason == DLL_PROCESS_DETACH) {
    }
    return TRUE;
}