# VORION Client — 26.65 UI demo

A standalone Windows GUI mockup inspired by the supplied reference image.

## Features
- Insert globally toggles the window while the app is running.
- Escape hides the window.
- Click the module cards to toggle their visual switch.
- All modules are cosmetic placeholders; this program does not interact with Minecraft.

## Build (Windows)
1. Install Visual Studio 2022 with **Desktop development with C++**, or install CMake and a C++ compiler.
2. Open a terminal in this folder.
3. Run:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

The executable will be in `build/Release/Vorion.exe` with Visual Studio, or the corresponding build output directory for your generator.

This is a standalone UI application, not an injector and not a Minecraft mod.
