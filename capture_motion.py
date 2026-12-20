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
    chart.set_editor_property("bar_width", 58 if not side else 38)
    chart.set_editor_property("extrusion", 48)
    chart.set_editor_property("point_size", 15)
    chart.set_editor_property("line_width", 4)
    chart.set_editor_property("inner_ratio", 0.68)
    chart.set_editor_property("start_angle", -24)
    chart.set_editor_property("explode", 9)
    chart.set_editor_property("slice_gap", 3)
    chart.set_editor_property("slice_depths", [44, 30, 66, 22])
    chart.set_editor_property("legend_step", 30)
    chart.set_editor_property("legend_gap", 22)
    chart.set_editor_property("title_size", 23)
    chart.set_editor_property("title_offset", u.Vector(1, -60 if radial else 0, 0))
    chart.set_editor_property("label_offset", u.Vector(18, 0, 14 if side else 6))
    chart.set_editor_property("separate_title_color", True)
    chart.set_editor_property("title_color", u.Color(r=106, g=238, b=216, a=255))
    chart.set_editor_property("palette", [u.LinearColor(0.03,0.78,0.6,1), u.LinearColor(0.09,0.32,1,1),
                                          u.LinearColor(1,0.35,0.06,1), u.LinearColor(0.63,0.11,0.75,1)])
    camera.set_actor_location(u.Vector(1070 if side else 820, 165 if radial else 200, 10235 if radial or side else 10220), False, False)
    camera.set_actor_rotation(u.Rotator(0, -13 if radial else -11, -165 if not side else -166), False)
    chart.set_editor_property("spacing", 86 if side else 100)
    chart.preview()
    u.SystemLibrary.execute_console_command(world, "Editor.AsyncAssetCompilationFinishAll")
    capture.capture_scene()
    u.RenderingLibrary.export_render_target(world, rt, str(here), "TEST_" + mode + ".png")
    u.log("MMAR_CAPTURE " + mode)
    if mode == "BARS":
        frames = here / "Frames"
        frames.mkdir(exist_ok=True)
        for key, duration, stagger, ease, order in (
            ("entry_motion", 0.64, 0.12, "OUT", "FORWARD"),
            ("update_motion", 0.72, 0.08, "IN_OUT", "CENTER"),
            ("exit_motion", 0.56, 0.08, "IN", "REVERSE")
        ):
            spec = chart.get_editor_property(key)
            spec.set_editor_property("duration", duration)
            spec.set_editor_property("stagger", stagger)
            spec.set_editor_property("ease", getattr(type(spec.get_editor_property("ease")), ease))
            spec.set_editor_property("order", getattr(type(spec.get_editor_property("order")), order))
            chart.set_editor_property(key, spec)
        chart.set_editor_property("preview_hold", 0.6)
        chart.set_editor_property("preview_values", [25, 68, 34, 72])
        chart.set_editor_property("maximum", 72)
        phase = type(chart.get_editor_property("scrub_phase")).CYCLE
        assert abs(chart.motion_length(phase) - 3.8) < 0.001
        for frame in range(96):
            chart.preview_at(phase, frame/25)
            capture.capture_scene()
            u.RenderingLibrary.export_render_target(world, rt, str(frames), f"{frame:03}.png")
        chart.stop_preview()
        u.log("MMAR_CAPTURE_96")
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
