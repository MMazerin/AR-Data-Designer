"""Test autonome dans un hôte temporaire / Standalone temporary host check."""
import unreal as u
import traceback


def test():
    editor = u.get_editor_subsystem(u.EditorActorSubsystem)
    chart = editor.spawn_actor_from_class(u.load_class(None, "/Script/MMARData.MMChart"), u.Vector(0, 0, 0), transient=True)
    chart.set_editor_property("demo", True)
    chart.set_editor_property("loop_preview", True)
    for name in ("entry_motion", "update_motion", "exit_motion"):
        value = chart.get_editor_property(name)
        value.set_editor_property("duration", 0.6)
        value.set_editor_property("stagger", 0.08)
        chart.set_editor_property(name, value)
    chart.set_editor_property("preview_hold", 0.1)
    chart.play_cycle()
    bars = chart.get_components_by_class(u.StaticMeshComponent)
    samples = []
    elapsed = 0.0
    paused = False
    frozen = []
    u.EditorPythonScripting.set_keep_python_script_alive(True)

    def finish():
        u.unregister_slate_post_tick_callback(handle)
        chart.stop_preview()
        editor.destroy_actor(chart)
        u.EditorPythonScripting.set_keep_python_script_alive(False)

    def tick(dt):
        nonlocal elapsed, paused
        try:
            elapsed += min(dt, 0.2)
            z = max([round(c.get_editor_property("relative_scale3d").z, 4)
                     for c in bars if c.is_visible()] or [0])
            samples.append(z)
            if not paused and 0.1 < z < 1.65 and not frozen:
                chart.pause_preview()
                paused = True
            if paused:
                frozen.append(z)
                if len(frozen) == 6:
                    chart.pause_preview()
                    paused = False
            if elapsed >= 7 or len(samples) > 4000:
                u.log("MMAR_VIEW samples=%s unique=%s pause=%s" % (len(samples), len(set(samples)), frozen))
                assert len(set(samples)) >= 8 and len(frozen)==6 and len(set(frozen))==1
                u.log("MMAR_VIEW_OK")
                finish()
        except Exception:
            u.log_error(traceback.format_exc())
            finish()

    handle = u.register_slate_post_tick_callback(tick)


test()
