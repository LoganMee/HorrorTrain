"""End-to-end check of Epic's native Unreal MCP server."""
import asyncio
import json
import re
from pathlib import Path
from mcp import ClientSession
from mcp.client.streamable_http import streamablehttp_client

ROOT = Path(__file__).resolve().parents[2]
PYTHON = 'editor_toolset.toolsets.python_scripting.PythonScriptingTools'

def value(result):
    assert not result.isError, result
    if result.structuredContent is not None:
        return result.structuredContent
    text = next(c.text for c in result.content if c.type == 'text')
    try:
        return json.loads(text)
    except json.JSONDecodeError:
        return text

async def main():
    report = {}
    async with streamablehttp_client('http://127.0.0.1:8000/mcp', terminate_on_close=False) as (read, write, _):
        async with ClientSession(read, write) as session:
            init = await session.initialize()
            assert init.serverInfo.name == 'unreal-mcp'
            report['server'] = init.serverInfo.model_dump(mode='json')
            tools = await session.list_tools()
            report['gateway_tools'] = [t.name for t in tools.tools]
            assert set(report['gateway_tools']) == {'call_tool', 'describe_tools', 'describe_toolsets', 'list_toolsets'}
            toolsets = value(await session.call_tool('list_toolsets', {}))
            names = re.findall(r'^- ([A-Za-z_]\w*(?:\.\w+)+):', toolsets, re.MULTILINE)
            assert len(names) > 50
            assert PYTHON in names
            report['toolset_count'] = len(names)
            report['toolsets'] = names
            schema_count = 0
            for start in range(0, len(names), 12):
                schema = value(await session.call_tool('describe_toolsets', {'toolset_names': names[start:start+12], 'include_schemas': True}))
                assert not schema.get('errors'), schema.get('errors')
                schema_count += sum(len(s['tools']) for s in schema['toolsets'].values())
            report['described_tool_count'] = schema_count
            direct = value(await session.call_tool('call_tool', {'toolset_name': 'EditorToolset.AssetToolset', 'tool_name': 'ListFolders', 'arguments': {'rootPath': '/Game/', 'bRecursive': False}}))
            assert '/Game/FirstPerson/' in direct['returnValue']
            report['native_asset_listing'] = True
            value(await session.call_tool('call_tool', {'toolset_name': PYTHON, 'tool_name': 'read_me', 'arguments': {}}))
            for name in ['get_editor_subsystem', 'LevelEditorSubsystem', 'EditorActorSubsystem', 'UnrealEditorSubsystem', 'EditorAssetLibrary', 'AssetTools', 'AssetToolsHelpers', 'BlueprintFactory', 'MaterialFactoryNew', 'BlueprintEditorLibrary', 'EditorLoadingAndSavingUtils', 'Actor', 'StaticMeshActor', 'StaticMeshComponent', 'PrimitiveComponent', 'Object', 'Paths', 'SystemLibrary']:
                value(await session.call_tool('call_tool', {'toolset_name': PYTHON, 'tool_name': 'get_symbol', 'arguments': {'name': name}}))
            result = value(await session.call_tool('call_tool', {'toolset_name': PYTHON, 'tool_name': 'execute_python', 'arguments': {'script': {'content': (ROOT / 'Tools/UnrealMCP/editor_smoke.py').read_text(), 'language': 'Python'}}}))
            report['editor_smoke'] = json.loads(result['returnValue'])
            error = await session.call_tool('call_tool', {'toolset_name': PYTHON, 'tool_name': 'execute_python', 'arguments': {'script': {'content': "raise ValueError('expected verification error')", 'language': 'Python'}}})
            assert error.isError
            assert 'expected verification error' in str(error)
            report['error_handling'] = True
            current = value(await session.call_tool('call_tool', {'toolset_name': 'EditorToolset.LevelToolset', 'tool_name': 'GetCurrentLevel', 'arguments': {}}))
            assert '/Game/FirstPerson/Lvl_FirstPerson' in current['returnValue']
            report['restored_level'] = current['returnValue']
    (ROOT / 'Saved/UnrealMCP-verification.json').write_text(json.dumps(report, indent=2))
    print(json.dumps({k: v for k, v in report.items() if k != 'toolsets'}, indent=2))

if __name__ == '__main__':
    asyncio.run(main())
