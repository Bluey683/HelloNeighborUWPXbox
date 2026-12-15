# Hello Neighbor UWP Xbox

An experimental Xbox UWP project for a Hello Neighbor Xbox build, with planned multiplayer and mod support.

> **Development status:** early design/documentation stage. This repository currently does not contain a Unity project, native C++ solution, game binaries, or a working PC Steam compatibility runtime. The compatibility components below are planned work, not implemented features.

## Planned compatibility architecture

- **Xbox UWP host:** package lifecycle, CoreWindow, controller input, storage, and supported Xbox APIs.
- **Win32 compatibility:** implement the desktop APIs proven necessary by the target PC build.
- **WinRT:** use supported Windows Runtime APIs and add shims only where needed.
- **Windows ABI / COM:** SDK-compatible ABI types, IUnknown, IInspectable, GUID/IID, HRESULT, HSTRING, vtables, and activation factories.
- **Native module loading:** support only modules and loading behavior permitted by the Xbox package/runtime model.
- **JIT:** investigate x64 dynamic code execution only after validating Xbox UWP memory and execution policy. JIT is not assumed to work; if dynamic code is restricted, use an allowed ahead-of-time/native strategy.
- **Graphics and input:** map required rendering and input behavior to supported Xbox APIs.

A Steam desktop game is not made UWP-compatible merely by packaging it. Its Windows API, graphics, audio, runtime, CPU execution, and Steam/DRM requirements must each be evaluated. Use game files and services only with the appropriate license and keep Steam authentication/DRM intact.

## Development prerequisites

The original project notes mention:

- Visual Studio 2017 + C++ UWP x64
- Unity 2018.4.36f1 x64
- Xbox Developer Mode

These are historical notes and have not been verified against a current Xbox SDK. Select the Visual Studio and Xbox SDK versions that match the actual console target.

## First milestones

1. Create and build a minimal Xbox UWP C++ host.
2. Deploy it to an Xbox Dev Mode console and verify lifecycle, CoreWindow, controller, storage, and graphics.
3. Add ABI/COM smoke tests using the Xbox SDK's canonical declarations.
4. Inventory the exact target game's imports and runtime dependencies.
5. Evaluate Win32/WinRT compatibility and JIT feasibility on-device before implementing those layers.

See [docs/PORTING_ARCHITECTURE.md](docs/PORTING_ARCHITECTURE.md) for the detailed architecture and validation checklist.

By: Onyx
