# Executed through Epic Unreal MCP, not directly by system Python.
assets = unreal.EditorAssetLibrary
actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
level = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
original = world.get_path_name().split('.')[0]
root = '/Game/__MCP_SmokeTest'
assert not unreal.EditorLoadingAndSavingUtils.get_dirty_map_packages(), 'Save existing map changes first'
assert not unreal.EditorLoadingAndSavingUtils.get_dirty_content_packages(), 'Save existing asset changes first'
assert not assets.does_directory_exist(root), 'Test directory already exists'
results = []
try:
    assert level.new_level(root + '/TestLevel')
    results.append('create level')
    actor = actors.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(0, 0, 100))
    actor.set_actor_label('MCP_TestCube')
    component = actor.static_mesh_component
    assert component.set_static_mesh(unreal.load_asset('/Engine/BasicShapes/Cube'))
    actor.set_actor_location(unreal.Vector(120, 0, 100), False, False)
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
    await asyncio.sleep(0)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property('parent_class', unreal.Actor)
    blueprint = tools.create_asset('BP_Test', root, unreal.Blueprint, factory)
    assert blueprint
    assert unreal.BlueprintEditorLibrary.compile_blueprint(blueprint)
    assert assets.save_loaded_asset(blueprint)
    results.append('create, compile and save Blueprint')
    assert level.save_current_level()
    assert level.load_level(root + '/TestLevel')
    loaded = [a for a in actors.get_all_level_actors() if a.get_actor_label() == 'MCP_TestCube']
    assert len(loaded) == 1
    assert actors.destroy_actor(loaded[0])
    results.append('save and reload level, delete actor')
finally:
    assert level.load_level(original)
    if assets.does_directory_exist(root):
        assert assets.delete_directory(root)
assert not assets.does_directory_exist(root)
results.append('restore original level and remove test assets')
{'checks': results, 'project': unreal.Paths.project_dir(), 'map': original, 'engine': unreal.SystemLibrary.get_engine_version()}
