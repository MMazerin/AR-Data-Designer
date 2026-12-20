"""Continuité sur mise à jour interrompue / Interrupted update continuity."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unreal as u

editor = u.get_editor_subsystem(u.EditorActorSubsystem)
chart = editor.spawn_actor_from_class(u.load_class(None, "/Script/MMARData.MMChart"), u.Vector(), transient=True)
try:
    with TemporaryDirectory() as tmp:
        path = Path(tmp) / "chart.tsv"
        path.write_text("A\t80\nB\t30", encoding="utf-8-sig")
        chart.set_editor_property("file_name", str(path))
        chart.preview()
        def heights():
            return sorted(round(part.get_editor_property("relative_scale3d").z,5)
                          for part in chart.get_components_by_class(u.StaticMeshComponent)
                          if part.is_visible())
        chart.set_editor_property("scrub_phase", type(chart.get_editor_property("scrub_phase")).ENTRY)
        chart.set_editor_property("scrub_percent", 50)
        chart.set_editor_property("scrub", True)
        assert heights()==[0.3375,0.9], heights()
        chart.set_editor_property("scrub", False)
        phase = type(chart.get_editor_property("scrub_phase"))
        chart.preview_at(phase.UPDATE, 0.1)
        before = heights()
        path.write_text("A\t150\nB\t5", encoding="utf-8-sig")
        assert chart.refresh() and heights()==before
        chart.stop_preview()
        assert heights()==[0.06,1.8], heights()
        u.log("MMAR_CONTINUITY_OK")
finally:
    editor.destroy_actor(chart)
