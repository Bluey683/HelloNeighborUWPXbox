# Hello Neighbor UWP Xbox — Porting Architecture

This project is a **native C++ porting effort. It will not use Unity**. The repository now contains an initial x64 UWP host scaffold and a small Windows ABI smoke test. It does not contain the original game's source code or binaries, a complete Win32 compatibility runtime, or a playable port.

## Target

Prepare an Xbox UWP host for a legally obtained PC build of Hello Neighbor. The game must be ported or adapted to the Xbox package model; a UWP package is not automatically able to launch an arbitrary Steam desktop executable.

## Proposed layers

1. **Xbox UWP host** — package identity, lifecycle, CoreWindow, controller input, storage, and supported Xbox graphics/audio APIs. Initial CoreWindow host source is in src/Host/App.cpp.
2. **Win32 compatibility** — implement only the desktop APIs actually required by the target game. Prefer native Xbox/WinRT services where appropriate.
3. **WinRT** — use the platform's supported Windows Runtime APIs. Add compatibility shims only for missing APIs; do not duplicate platform ABI declarations.
4. **Windows ABI / COM** — ABI-compatible interface layouts, vtables, GUID/IID handling, IUnknown, IInspectable, HRESULT, HSTRING, activation factories, and async interfaces. Use SDK-provided declarations and ABI types wherever possible. The first HSTRING sanity test is in src/Abi/AbiSmokeTests.cpp.
5. **Native module loading** — load only modules permitted by the Xbox package model and supported by the runtime. Do not assume desktop DLL search paths or unrestricted LoadLibrary behavior.
6. **JIT / CPU execution** — investigate only after confirming the Xbox execution policy and memory protections permit generated executable code. Dynamic code generation may be restricted or unavailable in the target UWP environment. Do not advertise x64 JIT as supported until a real Xbox build and runtime test proves it.
7. **Graphics and input** — use supported Xbox graphics APIs (targeting Direct3D) and map Xbox controller input to the game's input model. The console's real CPU/GPU are the target; this is not a plan to emulate an entire PC.

## ABI implementation checklist

- [ ] Establish target architecture and Xbox SDK/toolset version.
- [x] Use SDK-provided HSTRING functions for the initial string smoke test.
- [ ] Use the platform SDK's canonical COM/WinRT ABI headers throughout the host.
- [ ] Verify calling conventions, structure packing, vtable order, and ownership rules.
- [ ] Implement and test reference counting and QueryInterface behavior for any project-owned COM objects.
- [ ] Handle HRESULT values consistently.
- [ ] Resolve WinRT activation through supported platform activation APIs.
- [ ] Add ABI tests for interface identity, lifetime, strings, and async completion.

## Win32 / WinRT checklist

- [ ] Inventory imports and runtime API usage from the exact PC build.
- [ ] Separate APIs already available on Xbox from APIs requiring a compatibility layer.
- [ ] Implement only APIs demonstrated to be needed.
- [ ] Keep filesystem access inside package-approved locations and capabilities.
- [ ] Validate windowing, input, audio, threading, and graphics separately.

## JIT feasibility gate

Before implementing a JIT, create a minimal Xbox UWP test that checks whether the platform permits allocating writable memory, emitting a tiny test routine, changing it to executable under the platform's policy, and invoking it. Follow Xbox platform rules; do not attempt to bypass security mitigations. If dynamic code is blocked, use an allowed ahead-of-time/native strategy instead.

## Current build status

The repository now includes:

- HelloNeighborUWPXbox.vcxproj — initial x64 C++ UWP project configuration.
- Package.appxmanifest — Xbox UWP package identity and target family.
- src/Host/App.cpp — CoreWindow-based native host entry point, without XAML.
- src/Abi/AbiSmokeTests.cpp — basic SDK HSTRING create/read/delete check.
- Assets — placeholder package logos.

**The project has not yet been compiled or deployed on an Xbox.** The baseline SDK version and package publisher identity may need adjustment for the actual development machine and console. The smoke test does not prove complete ABI or game compatibility.

## Next validation steps

1. Build with the installed Visual Studio C++ UWP workload and the Xbox SDK/extension that matches the target console.
2. Correct any project/manifest settings required by that SDK and sign with a matching package certificate.
3. Deploy to Xbox Dev Mode and verify activation, CoreWindow lifecycle, and the HSTRING test.
4. Add controller, storage, graphics, and audio tests.
5. Inspect the exact PC game's imports and dependencies before writing Win32 shims.

JIT feasibility must be tested separately and must follow Xbox platform security policy.
