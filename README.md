# demo-notifygroup
Demonstrate issue with MSFS 2024 SimConnect Notification Groups

## How to Reproduce
1. Open the Solution in VS 2026.
2. If the SDK is installed anywhere but *C:\MSFS 2024 SDK*, you must modify the following in the VS project:
   1. C/C++ -> General -> Additional Include Directories
   2. Linker -> General -> Additional Library Directories
3. Ensure build is set to Release x64.
4. Compile.
5. Start MSFS 2024, and launch an aircraft.
6. From a console, run DemoNotifyGroup\x64\Release\DemoNotifyGroup.exe
7. In MSFS 2024, press the R key.
8. Note the 2 exceptions in the console output for DemoNotifyGroup.exe
9. If you keep pressing the R key, you'll keep getting exceptions.
10. Press the X key to exit DemoNotifyGroup.exe
