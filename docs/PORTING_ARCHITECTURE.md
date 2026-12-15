# Hello Neighbor UWP Xbox — Porting Architecture

This repository currently contains project notes only. It does not yet contain a Unity project, native C++ solution, game binaries, or a compatibility runtime. The components below are an implementation plan, not working features.

## Target

Prepare an Xbox UWP host for a legally obtained PC build of Hello Neighbor, while preserving the existing Xbox mod/multiplayer goals. A UWP package is not automatically able to launch an arbitrary Steam desktop executable.

## Proposed layers

1. **Xbox UWP host** — package identity, lifecycle, permissions, CoreWindow, controller input, storage, and supported Xbox graphics/audio APIs.
2. **Win32 compatibility** — implement only the desktop APIs actually required by the target game. Prefer native Xbox/WinRT services where appropriate.
3. **WinRT** — use the platform's supported Windows Runtime APIs. Add compatibility shims only for missing APIs; do not duplicate platform ABI declarations.
4. **Windows ABI / COM** — ABI-compatible interface layouts, vtables, GUID/IID handling, IUnknown, IInspectable, HRESULT, HSTRING, activation factories, and async interfaces. Use SDK-provided declarations and ABI types wherever possible.
5. **Native module loading** — load only modules permitted by the Xbox package model and supported by the runtime. Do not assume desktop DLL search paths or unrestricted LoadLibrary behavior.
6. **JIT / CPU execution** — investigate only after confirming the Xbox execution policy and memory protections permit generated executable code. Dynamic code generation may be restricted or unavailable in the target UWP environment. Do not advertise x64 JIT as supported until a real Xbox build and runtime test proves it.
7. **Graphics and input** — map the game's required rendering API to supported Xbox graphics APIs; map Xbox controller input to the game's input model.

## ABI implementation checklist

- [ ] Establish target architecture and Xbox SDK/toolset version.
- [ ] Use the platform SDK's canonical COM/WinRT ABI headers.
- [ ] Verify calling conventions, structure packing, vtable order, and ownership rules.
- [ ] Implement and test reference counting and QueryInterface behavior for any project-owned COM objects.
- [ ] Handle HRESULT values consistently.
- [ ] Use WindowsCreateString / WindowsDeleteString and the SDK HSTRING ABI; avoid a home-grown HSTRING representation.
- [ ] Resolve WinRT activation through supported platform activation APIs.
- [ ] Add ABI tests for interface identity, lifetime, strings, and async completion.

## Win32 / WinRT checklist

- [ ] Inventory imports and runtime API usage from the exact PC build.
- [ ] Separate APIs already available on Xbox from APIs requiring a compatibility layer.
- [ ] Implement only APIs demonstrated to be needed.
- [ ] Keep filesystem access inside package-approved locations and capabilities.
- [ ] Validate windowing, input, audio, threading, and graphics separately.

## JIT feasibility gate

Before implementing a JIT, create a minimal Xbox UWP test that checks whether the platform permits allocating writable memory, emitting a tiny test routine, changing it to executable under the platform's policy, and invoking it. Follow Xbox platform rules; do not attempt to bypass security mitigations. If dynamic code is blocked, use an ahead-of-time/native build or another permitted execution strategy instead.

## Build status

No runtime code has been implemented by this architecture document. The current repository has no solution/project files or CI build definition. The next concrete milestone is to add a minimal Xbox UWP C++ host project and a platform-SDK-based ABI smoke test, then build and deploy it on an actual Xbox Dev Mode console.

## Development prerequisites

Use a currently supported Visual Studio + Xbox SDK combination for the intended console target. The README's historical Visual Studio 2017 / Unity 2018.4.36f1 notes should be treated as legacy requirements until verified against the actual project and target SDK.
