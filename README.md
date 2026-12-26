# Metal Slug 3 Recompiled

Static recompilation of **Metal Slug 3** (Xbox 360 XBLA, SNK Playmore, 2009;
Title ID 584108CF, default.xex 0.0.1.3, 46,829,568 bytes, SHA-1 `a1789537…`) to native
Windows and Linux (Steam Deck / SteamOS) with the [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) v0.9.0. Same treatment as the
Poker Smash / After Burner Climax / OutRun / Lode Runner recomps.

**No game data is included.** Put your own Metal Slug 3 XBLA package (the LIVE file, or the `584108CF`
folder from the console) next to `metal_slug_3.exe` and run it: the first start builds the `assets` folder.
Other versions of `default.xex` are refused with a message naming the supported one.

## Download
Get the latest `metal_slug_3-<version>-win-amd64.zip` from [Releases](https://github.com/darkuni/metal-slug-3-recomp/releases),
unzip it, put your package next to `metal_slug_3.exe` and run it. Requirements: 64-bit Windows 10/11 and the
[Microsoft Visual C++ Redistributable 2015-2022 (x64)](https://aka.ms/vs/17/release/vc_redist.x64.exe).

Linux / Steam Deck: get `metal_slug_3-<version>-linux-amd64.tar.gz`, extract it, put your package in the
`metal_slug_3` folder and run `./metal_slug_3`. On the Deck, add it in Desktop Mode with "Add a Non-Steam Game"
and play it from Game Mode. Needs a Vulkan driver (the Deck and current Mesa / NVIDIA drivers have one).

## Building
GitHub Actions (`.github/workflows/build-windows.yml`) builds Windows and Linux on every push to `main`:
Windows against the prebuilt stock SDK from `darkuni/rexglue-sdk-builds`, Linux against stock SDK v0.9.0
built in the job (cached after the first run). Run it by hand with `release_tag` set to publish a prerelease.

## Codegen
`metal_slug_3_manifest.toml` + `metal_slug_3_overrides.toml` -> `generated/`:
- 5 branch-only tail thunks the analyzer missed (including the CRT context-save routine at 0x8210C0D0)
- 105 functions reachable only through data pointers (`tools/scan_pointer_funcs.py`; import stubs at
  0x825E7xxx excluded, and so are the 16 C++ try/catch resume points the scan reports inside .pdata
  functions: registering one splits its function and corrupts nonvolatile registers)
- 15 functions whose address is built in code (`tools/scan_code_addr_funcs.py`)
- `[rexcrt]` fibers: the game runs on XAPI fibers (ConvertThreadToFiber 0x82109450, ConvertFiberToThread
  0x821094E0, CreateFiber 0x82109530, DeleteFiber 0x82109610, SwitchToFiber 0x82109670). Its own
  SwitchToFiber swaps guest registers and stacks by hand, which recompiled code can't follow, so the SDK's
  rexcrt versions (one host fiber per guest fiber) replace them
- `setjmp_address` / `longjmp_address` in the manifest (CRT setjmp 0x82444650, longjmp 0x82444330, 7 setjmp
  callers): emitted as host setjmp/longjmp so the host stack unwinds with the guest one

## In-game settings (F1 or Esc)
Keyboard: arrows move (D-pad and stick), Z / X = A / B, A / S = X / Y, C / V = triggers,
Q / W = bumpers, Enter = Start, Backspace = Back. Controllers work as-is.

Display mode (also F11), window size, render resolution, VSync, aspect ratio, texture filtering, audio
buffer, keyboard on/off, per-button key rebinding, quit. F3 = performance overlay. Runs as the full game.
Crash reports: `crash-*.txt` + `.dmp` next to the exe; `metal_slug_3.map` decodes them.

Not affiliated with or endorsed by SNK or Microsoft.
