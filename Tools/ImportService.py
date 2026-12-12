from pathlib import Path
import unreal as u

folder = '/Game/LastService'
files = Path(__file__).resolve().parents[1] / 'Saved/ServiceArt'
assets = u.EditorAssetLibrary
tools = u.AssetToolsHelpers.get_asset_tools()
graph = u.MaterialEditingLibrary


def import_media(audio=True):
    tasks = []
    sounds = sorted(files.glob('S_*.wav')) if audio else []
    if isinstance(audio, list):
        sounds = [files / ('S_' + name + '.wav') for name in audio]
    for path in [files / 'T_Line.png', *sounds]:
        # Replacing a loaded, rooted SoundWave can assert in the 5.9 audio importer.
        if path.suffix == '.wav' and assets.does_asset_exist(folder + '/' + path.stem):
            u.log_warning(f'Skipping existing {path.stem}. See README for sound updates.')
            continue
        task = u.AssetImportTask()
        task.set_editor_properties(dict(automated=True, save=True, replace_existing=path.suffix == ".png",
                                        filename=str(path), destination_path=folder))
        tasks.append(task)
    tools.import_asset_tasks(tasks)
    for task in tasks:
        name = Path(task.get_editor_property('filename')).stem
        obj = assets.load_asset(folder + '/' + name)
        assert obj, name
        if name == 'T_Line':
            obj.set_editor_property('never_stream', True)
            obj.set_editor_property('filter', u.TextureFilter.TF_BILINEAR)
        else:
            obj.set_editor_property('looping', name in ('S_Room', 'S_Rail', 'S_Drone', 'S_Gale'))
        assets.save_loaded_asset(obj)
    return len(tasks)


def night_print():
    name = 'M_NightPrint'
    if assets.does_asset_exist(folder + '/' + name):
        # Update in place: deleting a loaded material's rooted nodes can crash UE 5.9.
        mat = assets.load_asset(folder + '/' + name)
        shader = graph.get_material_property_input_node(mat, u.MaterialProperty.MP_EMISSIVE_COLOR)
        if not isinstance(shader, u.MaterialExpressionCustom) or len(shader.get_editor_property('inputs')) != 11:
            raise RuntimeError('Material layout changed. Close Unreal and move M_NightPrint.uasset outside Content before rebuilding.')
        shader.set_editor_property('description', 'Severnaya station and carriage lighting')
        shader.set_editor_property('code', Path(__file__).with_name('NightPrint.hlsl').read_text())
        graph.recompile_material(mat)
        assert assets.save_loaded_asset(mat, False)
        return mat.get_path_name()
    else:
        mat = tools.create_asset(name, folder, u.Material, u.MaterialFactoryNew())
    mat.set_editor_properties(dict(two_sided=True, shading_model=u.MaterialShadingModel.MSM_UNLIT))
    nodes = dict(
        Paper=(u.MaterialExpressionTextureSample, dict(texture=assets.load_asset(folder + '/T_Line'))),
        Dye=(u.MaterialExpressionVertexColor, {}),
        Spots=(u.MaterialExpressionTextureCoordinate, dict(coordinate_index=1)),
        SurfacePos=(u.MaterialExpressionWorldPosition, {}),
        RangeCm=(u.MaterialExpressionPixelDepth, {}),
        Seconds=(u.MaterialExpressionTime, {}),
        Pulse=(u.MaterialExpressionScalarParameter, dict(parameter_name='Pulse')),
        Travel=(u.MaterialExpressionScalarParameter, dict(parameter_name='Travel')),
        CabFog=(u.MaterialExpressionScalarParameter, dict(parameter_name='CabFog')),
        TrainRange=(u.MaterialExpressionScalarParameter, dict(parameter_name='TrainRange')),
        ToEye=(u.MaterialExpressionCameraVectorWS, {}))
    shader = graph.create_material_expression(mat, u.MaterialExpressionCustom, -450, 0)
    inputs = []
    for key in nodes:
        slot = u.CustomInput()
        slot.set_editor_property('input_name', key)
        inputs.append(slot)
    shader.set_editor_properties(dict(inputs=inputs, output_type=u.CustomMaterialOutputType.CMOT_FLOAT3,
                                      description='Severnaya station and carriage lighting',
                                      code=Path(__file__).with_name('NightPrint.hlsl').read_text()))
    for i, (key, (kind, props)) in enumerate(nodes.items()):
        node = graph.create_material_expression(mat, kind, -900, i*235-610)
        if props:
            node.set_editor_properties(props)
        assert graph.connect_material_expressions(node, '', shader, key), key
    assert graph.connect_material_property(shader, '', u.MaterialProperty.MP_EMISSIVE_COLOR)
    graph.recompile_material(mat)
    assert assets.save_loaded_asset(mat, False)
    return mat.get_path_name()
