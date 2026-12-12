"""MCP stdio transport for the project-local Unreal editor bridge."""
import json
from pathlib import Path
import urllib.request
from mcp.server.fastmcp import FastMCP
mcp = FastMCP("HorrorTrain Unreal Editor")

@mcp.tool()
def execute_python(code: str) -> dict:
    """Execute Python on Unreal Editor's main thread. unreal is pre-imported.
    Supports editor actors, assets, levels, materials, Blueprints and editor APIs.
    Editor must be open with HorrorTrain. Inspect API availability before use.
    """
    token_path = Path(__file__).resolve().parents[2] / "Saved/UnrealMCP.token"
    if not token_path.exists():
        return {"ok": False, "error": "Editor bridge has not started"}
    request = urllib.request.Request("http://127.0.0.1:18765/execute",
        data=json.dumps({"code": code}).encode(),
        headers={"Content-Type": "application/json", "Authorization": "Bearer " + token_path.read_text()}, method="POST")
    try:
        with urllib.request.urlopen(request, timeout=130) as response:
            return json.load(response)
    except Exception as exc:
        return {"ok": False, "error": str(exc)}

@mcp.tool()
def editor_status() -> dict:
    """Check editor connection, engine version, project path and current level."""
    return execute_python("import json\nprint(json.dumps({'engine': unreal.SystemLibrary.get_engine_version(), 'project': unreal.Paths.project_file_path(), 'map': unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world().get_path_name()}))")

if __name__ == "__main__":
    mcp.run(transport="stdio")
