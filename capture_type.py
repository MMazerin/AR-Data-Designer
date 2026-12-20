import unreal as u
from pathlib import Path

here = Path(__file__).resolve().parent
editor = u.get_editor_subsystem(u.EditorActorSubsystem)
world = u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()
spawn = editor.spawn_actor_from_class
origin = u.Vector(0, 0, 10000)
chart = spawn(u.load_class(None, "/Script/MMARData.MMChart"), origin, transient=True)
chart.set_editor_property("demo", True)
chart.set_editor_property("title", "AUDIENCE")
chart.set_editor_property("height", 120)
chart.set_editor_property("spacing", 100)
chart.preview()
assert len(chart.get_components_by_class(u.TextRenderComponent)) == 5
light = spawn(u.DirectionalLight, origin, u.Rotator(0, -38, 158), transient=True)
light.get_component_by_class(u.DirectionalLightComponent).set_editor_property("intensity", 5)
camera = spawn(u.SceneCapture2D, u.Vector(800, 0, 10080), u.Rotator(0, -3, 180), transient=True)
capture = camera.get_component_by_class(u.SceneCaptureComponent2D)
capture.set_editor_property("capture_every_frame", False)
capture.set_editor_property("fov_angle", 42)
capture.set_editor_property("capture_source", u.SceneCaptureSource.SCS_FINAL_COLOR_LDR)
rt = u.RenderingLibrary.create_render_target2d(world, 960, 540, u.TextureRenderTargetFormat.RTF_RGBA8)
capture.set_editor_property("texture_target", rt)
capture.set_editor_property("primitive_render_mode",u.SceneCapturePrimitiveRenderMode.PRM_USE_SHOW_ONLY_LIST)
chart.set_editor_property("independent_tracks", True)
chart.set_editor_property("shared_font", u.load_asset("/Engine/EngineFonts/Roboto"))
for key,depth in (("title_type",8),("label_type",1),("value_type",2)):
    spec=chart.get_editor_property(key)
    spec.set_editor_property("depth",depth)
    spec.set_editor_property("bevel",0.25)
    chart.set_editor_property(key,spec)
chart.set_editor_property("title_size",40)
chart.set_editor_property("font_size",18)
chart.set_editor_property("number_size",21)
chart.set_editor_property("label_offset",u.Vector(24,0,6))
chart.set_editor_property("title_offset",u.Vector(0,0,22))
camera.set_actor_location(u.Vector(770,325,10260),False,False)
camera.set_actor_rotation(u.Rotator(0,-12,-157),False)
chart.preview()
ticks=0
def finish(dt):
    global ticks
    ticks+=1
    if ticks<45:
        return
    u.unregister_slate_post_tick_callback(handle)
    try:
        u.SystemLibrary.execute_console_command(world, "Editor.AsyncAssetCompilationFinishAll")
        capture.show_only_actor_components(chart)
        roots = [part for part in chart.get_components_by_class(u.SceneComponent) if part.get_name()=="TextRoot"]
        assert len(roots)==9 and all(part.get_world_location().z>10010 for part in roots)
        capture.capture_scene()
        u.RenderingLibrary.export_render_target(world, rt, str(here), "Typography.png")
        u.log("MM_TYPE_RENDER_OK")
    finally:
        for obj in (chart,light,camera):
            editor.destroy_actor(obj)
        if "-renderoffscreen" in u.SystemLibrary.get_command_line().lower():
            u.SystemLibrary.execute_console_command(world, "QUIT_EDITOR")
handle=u.register_slate_post_tick_callback(finish)
