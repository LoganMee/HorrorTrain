# HorrorTrain

Unreal Engine 5.9 C++ game project.

## Open and build

Open `HorrorTrain.uproject` in Unreal Engine 5.9. Visual Studio 2022 with the Game development with C++ workload and a Windows SDK is required for C++ builds.

Generated binaries, caches, IDE files and local Python environments are excluded from Git. Unreal assets use Git LFS; install Git LFS before cloning.

## Editor automation

The project enables Python Editor Script Plugin and Editor Scripting Utilities. `Content/Python/init_unreal.py` starts a local editor bridge automatically when the editor loads Python startup scripts.

The bridge binds only to `127.0.0.1:18765`, rejects browser Origin requests, and requires a fresh random bearer token written under ignored `Saved/`. It permits Python execution with the editor's permissions. Keep the endpoint local and use trusted MCP clients. One HorrorTrain editor instance should run at a time.

Set up the MCP environment with:

```powershell
python -m venv Tools/UnrealMCP/.venv
Tools/UnrealMCP/.venv/Scripts/python.exe -m pip install -r Tools/UnrealMCP/requirements.txt
```

T3's project-scoped MCP entry launches that environment's Python with `Tools/UnrealMCP/server.py` as its argument. Absolute paths are configured in T3, not committed machine settings.

Tools:
- `editor_status`: inspect the connection, project, engine and active map.
- `execute_python`: run editor Python on Unreal's main thread. Supports the editor APIs available in this engine; this is not unrestricted GUI or Blueprint graph editing.

With the editor open, run the end-to-end protocol and editor test:

```powershell
Tools/UnrealMCP/.venv/Scripts/python.exe Tools/UnrealMCP/smoke_test.py
```

The test creates a temporary level, actor, material and Blueprint, saves and reloads the level, restores the original level, and removes its temporary assets. Run with no unsaved editor work. Results are written under `Saved/`.

The optional VisualStudioTools plugin is disabled because its module is not installed in the current engine. This does not prevent C++ compilation.
