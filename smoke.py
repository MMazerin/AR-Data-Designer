"""Hôte de test temporaire uniquement / Temporary test host only."""
import tempfile
from pathlib import Path
import unreal as u

cls = u.load_class(None, "/Script/MMARData.MMChart")
assert cls
editor = u.get_editor_subsystem(u.EditorActorSubsystem)
chart = editor.spawn_actor_from_class(cls, u.Vector(0, 0, 0), transient=True)
try:
    chart.set_editor_property("demo", True)
    style = type(chart.get_editor_property("style"))
    for name in ("BARS", "HORIZONTAL", "LINE", "PIE", "RING"):
        chart.set_editor_property("style", getattr(style, name))
        chart.preview()
        assert len(chart.get_components_by_class(u.TextRenderComponent)) == 5
        mesh = chart.get_components_by_class(u.ProceduralMeshComponent)[0]
        assert mesh.get_num_sections() == (4 if name in ("PIE", "RING") else 0)
    # Dimensions locales et style à données constantes / Local dimensions and style with unchanged data
    chart.set_editor_property("style", style.BARS)
    chart.set_editor_property("title", "STUDIO")
    chart.set_editor_property("bar_width", 32)
    chart.set_editor_property("extrusion", 68)
    chart.set_editor_property("spacing", 90)
    chart.set_editor_property("label_offset", u.Vector(5, 6, 7))
    chart.set_editor_property("row_offsets", [u.Vector(0, 0, 10)])
    chart.set_editor_property("title_offset", u.Vector(0, 0, 15))
    chart.set_editor_property("title_size", 24)
    chart.set_editor_property("cast_shadows", False)
    chart.set_editor_property("tint_custom", True)
    chart.set_editor_property("surface", u.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))
    chart.set_editor_property("scalars", {"Test": 0.6})
    chart.apply_style()
    parts = chart.get_components_by_class(u.StaticMeshComponent)
    shown = [c for c in parts if c.is_visible()]
    assert len(shown) == 4
    for part in shown:
        scale = part.get_editor_property("relative_scale3d")
        assert abs(scale.x - 0.68) < 0.001 and abs(scale.y - 0.32) < 0.001
        assert not part.get_editor_property("cast_shadow")
        assert isinstance(part.get_material(0), u.MaterialInstanceDynamic)
    labels = chart.get_components_by_class(u.TextRenderComponent)
    def position(name):
        return next(c for c in labels if str(c.get_editor_property("text")).startswith(name)).get_editor_property("relative_location")
    assert abs(position("STUDIO").z - 230) < 0.01
    assert abs(position("Paris").z - 202.6) < 0.01
    assert abs(position("Paris").y - 141) < 0.01
    mode = type(chart.get_editor_property("label_mode"))
    chart.set_editor_property("label_mode", mode.HIDDEN)
    chart.apply_style()
    assert sum(c.is_visible() for c in labels) == 1
    chart.set_editor_property("label_mode", mode.BOTH)
    chart.set_editor_property("style", style.RING)
    chart.set_editor_property("slice_depths", [82, 20, 42, 30])
    chart.set_editor_property("explode", 9)
    chart.set_editor_property("slice_gap", 5)
    chart.set_editor_property("inner_ratio", 0.72)
    chart.set_editor_property("legend_step", 27)
    chart.apply_style()
    assert mesh.get_num_sections() == 4
    assert abs(position("Paris").z - position("Lyon").z - 37) < 0.01
    u.log("MMAR_STYLE_OK")
    import runpy
    apply_preset = runpy.run_path(str(Path(__file__).with_name("ApplyStyle.py")))["apply_preset"]
    preset = {"version":1,"style":"RING","palette":["#22d6c9","#658eff"],"extrusion":48,
              "inner_ratio":0.7,"slice_gap":4,"label_z":9}
    assert isinstance(chart, u.MMChart)
    apply_preset([chart], preset)
    assert chart.get_editor_property("extrusion") == 48
    assert abs(chart.get_editor_property("inner_ratio") - 0.7) < 0.001
    assert chart.get_editor_property("label_offset").z == 9
    try:
        apply_preset([chart], dict(preset, extrusion=-10))
    except ValueError:
        pass
    else:
        raise AssertionError
    assert chart.get_editor_property("extrusion") == 48
    u.log("MMAR_PRESET_OK")
    # Animation déterministe / Deterministic animation
    phase = type(chart.get_editor_property("scrub_phase"))
    def timing(key, duration, delay, stagger, order, ease):
        key += "_motion"
        spec = chart.get_editor_property(key)
        for k, v in (("duration",duration),("delay",delay),("stagger",stagger)):
            spec.set_editor_property(k, v)
        for k, v in (("order",order),("ease",ease)):
            spec.set_editor_property(k, getattr(type(spec.get_editor_property(k)),v))
        chart.set_editor_property(key, spec)
    timing("entry", 1, 0.1, 0.2, "FORWARD", "LINEAR")
    timing("exit", 0.5, 0, 0.1, "REVERSE", "SMOOTH")
    timing("update", 1, 0, 0.25, "CENTER", "SINE")
    chart.set_editor_property("style", style.BARS)
    chart.set_editor_property("preview_values", [36,72,48,20])
    chart.preview()
    def heights():
        bars = [c for c in parts if c.is_visible()]
        bars.sort(key=lambda c:-c.get_editor_property("relative_location").y)
        return [round(c.get_editor_property("relative_scale3d").z*100, 2) for c in bars]
    assert abs(chart.motion_length(phase.ENTRY)-1.7)<0.001
    assert abs(chart.motion_length(phase.UPDATE)-1.25)<0.001
    assert abs(chart.motion_length(phase.EXIT)-0.8)<0.001
    chart.preview_at(phase.ENTRY, 0.05)
    assert not heights()
    chart.preview_at(phase.ENTRY, 0.6)
    assert heights()==[90,31.5,15.25],heights()
    chart.preview_at(phase.UPDATE, 0.5)
    assert abs(heights()[1]-142.5)<0.01,heights()
    chart.preview_at(phase.EXIT, 0.25)
    assert abs(heights()[-1]-35)<0.01,heights()
    chart.preview_at(phase.CYCLE, chart.motion_length(phase.CYCLE))
    assert not heights()
    chart.play_entry()
    chart.pause_preview()
    chart.pause_preview()
    chart.play_update()
    chart.play_exit()
    chart.play_cycle()
    chart.stop_preview()
    assert heights()==[180,105,152.5,70],heights()
    timing("entry", 0, 0, 0, "EDGES", "IN_OUT")
    chart.preview_at(phase.ENTRY,0)
    assert len(heights())==4
    chart.set_editor_property("style",style.RING)
    chart.preview()
    chart.preview_at(phase.EXIT,0.8)
    chart.stop_preview()
    assert mesh.get_num_sections()==4
    u.log("MMAR_MOTION_OK")
    # Pistes distinctes / Independent tracks
    chart.set_editor_property("independent_tracks", True)
    chart.set_editor_property("style", style.BARS)
    chart.set_editor_property("count_values", True)
    def fx(layer, stage, kind, delay=0, duration=1, **options):
        key = layer + "_track"
        track = chart.get_editor_property(key)
        effect = track.get_editor_property(stage)
        effect.set_editor_property("effect", getattr(type(effect.get_editor_property("effect")),kind))
        effect.set_editor_property("override_timing", True)
        spec = effect.get_editor_property("timing")
        spec.set_editor_property("duration",duration)
        spec.set_editor_property("delay",delay)
        effect.set_editor_property("timing",spec)
        for k,v in options.items():
            effect.set_editor_property(k,v)
        track.set_editor_property(stage,effect)
        chart.set_editor_property(key,track)
    fx("title","entry","FADE")
    fx("name","entry","MOVE",translation=u.Vector(0,40,0))
    fx("number","entry","SCALE",delay=0.25,scale=u.Vector(0,0,0))
    fx("body","entry","TURN",rotation=u.Rotator(0,0,60))
    fx("number","update","SCALE",scale=u.Vector(1.5,1.5,1.5))
    fx("body","update","CUT",delay=0.75)
    fx("body","exit","FADE")
    fx("name","exit","MIX",delay=0.6)
    chart.preview()
    texts = chart.get_components_by_class(u.TextRenderComponent)
    assert len(texts)==9, len(texts)
    title = next(c for c in texts if str(c.get_editor_property("text"))=="STUDIO")
    name = next(c for c in texts if str(c.get_editor_property("text"))=="Paris")
    number = next(c for c in texts if str(c.get_editor_property("text"))=="72")
    start = name.get_editor_property("relative_location").y
    assert abs(chart.motion_length(phase.ENTRY)-1.25)<0.001
    chart.preview_at(phase.ENTRY,0.5)
    assert abs(title.get_editor_property("text_render_color").a-128)<=1
    assert abs(name.get_editor_property("relative_location").y-start-20)<0.01
    assert abs(number.get_editor_property("relative_scale3d").x-0.25)<0.01
    first = max((p for p in parts if p.is_visible()), key=lambda p:p.get_editor_property("relative_location").y)
    assert abs(first.get_editor_property("relative_rotation").yaw-30)<0.1
    chart.preview_at(phase.UPDATE,0.5)
    assert abs(number.get_editor_property("relative_scale3d").x-1.5)<0.01
    assert abs(float(str(number.get_editor_property("text")))-54)<0.01
    assert heights()[0]==90, heights()
    chart.preview_at(phase.EXIT,0.5)
    assert abs(first.get_material(0).get_vector_parameter_value("Color").a-0.5)<0.01
    chart.preview_at(phase.EXIT,1.1)
    assert not first.is_visible() and name.is_visible()
    for key in ("LINE","HORIZONTAL","RING","PIE"):
        chart.set_editor_property("style",getattr(style,key))
        chart.preview()
        chart.preview_at(phase.ENTRY,0.5)
        chart.preview_at(phase.EXIT,0.5)
        chart.stop_preview()
    chart.set_editor_property("shared_font", u.load_asset("/Engine/EngineFonts/Roboto"))
    for key, depth in (("title_type",4),("label_type",1),("value_type",2)):
        spec = chart.get_editor_property(key)
        spec.set_editor_property("depth",depth)
        spec.set_editor_property("bevel",0.15)
        chart.set_editor_property(key,spec)
    chart.preview()
    meshes = chart.get_components_by_class(u.load_class(None,"/Script/Text3D.Text3DComponent"))
    assert len(meshes)==9, len(meshes)
    assert all(abs(abs(m.get_editor_property("relative_rotation").yaw)-180)<0.01 for m in meshes)
    assert not any(c.is_visible() for c in texts)
    chart.preview_at(phase.ENTRY,0.5)
    assert any(c.is_visible() for c in meshes)
    chart.stop_preview()
    chart.set_editor_property("shared_font",None)
    for key in ("title_type","label_type","value_type"):
        spec = chart.get_editor_property(key)
        spec.set_editor_property("depth",0)
        chart.set_editor_property(key,spec)
    u.log("MMAR_TYPE_OK")
    chart.set_editor_property("independent_tracks", False)
    chart.preview()
    assert sum(c.is_visible() for c in texts)==5
    u.log("MMAR_TRACKS_OK")
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "chart.tsv"
        chart.set_editor_property("file_name", str(path))
        chart.set_editor_property("demo", False)
        assert not chart.refresh()
        for content, valid in [("A\t0", False), ("A\t-4", False), ("A\t3\nB\t8", True),
                               ("bad", False), ("Équipe\t24", True)]:
            path.write_text(content, encoding="utf-8-sig")
            assert chart.refresh() == valid
        chart.set_editor_property("style", style.BARS)
        chart.set_editor_property("maximum", 10)
        assert not chart.refresh()
        path.write_text("A\t-5", encoding="utf-8-sig")
        chart.preview()
        assert chart.refresh()
        chart.out()
        chart.take()
finally:
    editor.destroy_actor(chart)
u.log("MMAR_OK " + cls.get_path_name())
