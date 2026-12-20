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
u.SystemLibrary.execute_console_command(world, "Editor.AsyncAssetCompilationFinishAll")
u.log("MMAR_COLOR " + str(u.MaterialEditingLibrary.get_vector_parameter_names(u.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))))
style = type(chart.get_editor_property("style"))
for mode in ("BARS", "LINE", "HORIZONTAL", "RING", "PIE"):
    chart.set_editor_property("style", getattr(style, mode))
    side = mode == "HORIZONTAL"
    radial = mode in ("RING","PIE")
    camera.set_actor_location(u.Vector(1140 if side else 850, -65 if radial or side else 0, 76 + 10000 if side or radial else 10120), False, False)
    chart.set_editor_property("spacing", 86 if side else 100)
    chart.preview()
    u.SystemLibrary.execute_console_command(world, "Editor.AsyncAssetCompilationFinishAll")
    capture.capture_scene()
    u.RenderingLibrary.export_render_target(world, rt, str(here), mode + ".png")
    u.log("MMAR_CAPTURE " + mode)
chart.set_editor_property("demo", False)
chart.set_editor_property("file_name", str(here / "absent.tsv"))
assert not chart.refresh()
import tempfile
with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp) / "sample.tsv"
    chart.set_editor_property("file_name", str(source))
    for content, valid in [("A\t0", False), ("A\t-4", False), ("A\t3\nB\t8", True), ("bad", False), ("Équipe\t24", True)]:
        source.write_text(content, encoding="utf-8-sig")
        assert chart.refresh() == valid
for obj in (chart, light, camera):
    editor.destroy_actor(obj)
u.log("MMAR_SCENE_OK")
