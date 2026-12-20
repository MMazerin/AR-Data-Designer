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
