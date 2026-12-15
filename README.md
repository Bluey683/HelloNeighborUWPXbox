# Hello Neighbor UWP Xbox

An experimental native C++ project exploring a Hello Neighbor port to Xbox UWP.

> **No Unity is used.** The host and compatibility layers are intended to be native C++ and use the Xbox hardware through platform-supported APIs. This repository does not contain the original game's source code or binaries.

## Current status

The first native host scaffold has been added:

- x64 Visual Studio C++ UWP project.
- Xbox UWP package manifest and placeholder package logos.
- CoreWindow-based application host (no XAML UI).
- Initial Windows ABI smoke test using the SDK HSTRING functions.

**This scaffold has not yet been compiled or deployed on an Xbox.** It is not a playable port, and the ABI test is only a first sanity check.

## Architecture

- **Native C++ host:** application lifecycle and CoreWindow.
- **Win32 compatibility:** implement only desktop APIs proven necessary by the exact PC build.
- **WinRT / Windows ABI / COM:** use canonical declarations and functions from the Xbox/Windows SDK.
- **Graphics:** use supported Xbox graphics APIs (targeting Direct3D); no software PC emulation is intended.
- **CPU execution:** native code runs on the console CPU. x64 JIT/dynamic code generation is a separate feasibility test and is not assumed to be permitted by Xbox UWP.
- **Input, audio and storage:** map the game's requirements to APIs supported by the Xbox package model.

A Steam desktop game is not made UWP-compatible merely by packaging it. Its imports, graphics, audio, runtime, CPU execution, filesystem assumptions, and Steam/DRM requirements must each be evaluated. Keep Steam authentication/DRM intact and use game files only with the appropriate license.

## Build prerequisites

- Visual Studio 2022 with the C++ Universal Windows Platform workload.
- A Windows SDK and Xbox extension/SDK version supported by the target console.
- Xbox Developer Mode for on-device deployment.

The project currently contains a baseline Windows SDK target version in its project file. Adjust it to the installed SDK and Xbox development environment before building. The package publisher identity must also match the certificate used to sign the package.

## Next milestones

1. Build the host with the intended Xbox SDK and fix any SDK-version-specific project settings.
2. Deploy to Xbox Dev Mode and verify activation, CoreWindow lifecycle, controller input, storage, graphics, and audio.
3. Expand ABI/COM tests for interface identity, reference counting, HRESULT handling, strings, and async completion.
4. Inventory imports and runtime dependencies from the exact PC game build.
5. Evaluate each required Win32 API and test JIT feasibility on-device before implementing a compatibility runtime.

See [docs/PORTING_ARCHITECTURE.md](docs/PORTING_ARCHITECTURE.md) for the detailed plan.

By: Onyx
