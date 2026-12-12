"""End-to-end MCP protocol and Unreal editor smoke test. Leaves no game assets."""
import asyncio
import json
import sys
from pathlib import Path
from mcp import ClientSession, StdioServerParameters
from mcp.client.stdio import stdio_client
CODE = r"""
import json
assets = unreal.EditorAssetLibrary
actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
level = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
original = world.get_path_name().split('.')[0]
root = '/Game/__MCP_SmokeTest'
assert not assets.does_directory_exist(root), 'Test directory already exists'
results = []
try:
    assert level.new_level(root + '/TestLevel')
    results.append('create level')
    actor = actors.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(0,0,100))
    actor.set_actor_label('MCP_TestCube')
    component = actor.static_mesh_component
    component.set_static_mesh(unreal.load_asset('/Engine/BasicShapes/Cube'))
    actor.set_actor_location(unreal.Vector(120,0,100), False, False)
    assert abs(actor.get_actor_location().x - 120) < 0.1
    actors.set_selected_level_actors([actor])
    assert actor in actors.get_selected_level_actors()
    results.append('spawn, inspect, transform and select actor')
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    material = tools.create_asset('TestMaterial', root, unreal.Material, unreal.MaterialFactoryNew())
    assert material
    component.set_material(0, material)
    assert assets.save_loaded_asset(material)
    results.append('create, assign and save material')
    factory = unreal.BlueprintFactory()
    factory.set_editor_property('parent_class', unreal.Actor)
    blueprint = tools.create_asset('BP_Test', root, unreal.Blueprint, factory)
    assert blueprint
    unreal.BlueprintEditorLibrary.compile_blueprint(blueprint)
    assert assets.save_loaded_asset(blueprint)
    results.append('create, compile and save Blueprint')
    assert level.save_current_level()
    assert level.load_level(root + '/TestLevel')
    loaded = [a for a in actors.get_all_level_actors() if a.get_actor_label() == 'MCP_TestCube']
    assert len(loaded) == 1
    assert actors.destroy_actor(loaded[0])
    results.append('save and reload level, delete actor')
finally:
    level.load_level(original)
    if assets.does_directory_exist(root):
        assert assets.delete_directory(root)
assert not assets.does_directory_exist(root)
results.append('restore original level and remove test assets')
print(json.dumps(results))
"""
async def main():
    params = StdioServerParameters(command=sys.executable, args=[str(Path(__file__).with_name('server.py'))])
    async with stdio_client(params) as (read, write):
        async with ClientSession(read, write) as session:
            await session.initialize()
            listed = await session.list_tools()
            assert {t.name for t in listed.tools} == {'editor_status', 'execute_python'}
            report = {'tools': [t.name for t in listed.tools]}
            for name, args, key in [('editor_status', {}, 'status'), ('execute_python', {'code': CODE}, 'editor_tests'), ('execute_python', {'code': "raise ValueError('expected smoke-test error')"}, 'error_handling')]:
                result = await session.call_tool(name, args)
                data = json.loads(result.content[0].text)
                report[key] = data
                if key == 'error_handling':
                    assert not data['ok'] and 'expected smoke-test error' in data['error']
                else:
                    assert data['ok'], data
            output = Path(__file__).resolve().parents[2] / 'Saved/UnrealMCP-smoke-results.json'
            output.write_text(json.dumps(report, indent=2))
            print(json.dumps(report, indent=2))
if __name__ == '__main__':
    asyncio.run(main())
