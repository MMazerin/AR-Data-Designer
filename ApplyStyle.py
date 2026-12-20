"""Appliquer Saved/MMStyle.json à la sélection / Apply Saved/MMStyle.json to selected charts."""
import json
import re
from pathlib import Path
import unreal as u

LIMITS = {
    "spacing": (1, 1000), "bar_width": (0, 500), "extrusion": (0, 500),
    "line_width": (0.1, 100), "point_size": (0.1, 200), "inner_ratio": (0.01, 0.98),
    "start_angle": (-360, 360), "slice_gap": (0, 90), "explode": (0, 200),
    "legend_step": (0, 300), "font_size": (1, 100), "label_z": (-500, 500)
}


def linear(value):
    def channel(i):
        c = int(value[i:i+2], 16) / 255
        return c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4
    if not isinstance(value, str) or not re.fullmatch("#[0-9a-fA-F]{6}", value):
        raise ValueError("Couleur invalide / Invalid color")
    return u.LinearColor(channel(1), channel(3), channel(5), 1)


def apply_preset(actors, preset):
    if not actors:
        raise ValueError("Sélectionnez MMChart / Select MMChart")
    if preset.get("version") != 1 or preset.get("style") not in ("BARS", "HORIZONTAL", "LINE", "PIE", "RING"):
        raise ValueError("Style invalide / Invalid style")
    palette = preset.get("palette")
    if not isinstance(palette, list) or not 1 <= len(palette) <= 64:
        raise ValueError("Palette invalide / Invalid palette")
    settings = {"palette": [linear(c) for c in palette],
                "style": getattr(type(actors[0].get_editor_property("style")), preset["style"])}
    for key, (low, high) in LIMITS.items():
        if key in preset:
            value = preset[key]
            if type(value) not in (int, float) or not low <= value <= high:
                raise ValueError("Hors limites / Out of range " + key)
            if key != "label_z":
                settings[key] = value
    with u.ScopedEditorTransaction("Appliquer le style / Apply chart style"):
        for chart in actors:
            chart.modify()
            for key, value in settings.items():
                chart.set_editor_property(key, value)
            if "label_z" in preset:
                old = chart.get_editor_property("label_offset")
                chart.set_editor_property("label_offset", u.Vector(old.x, old.y, preset["label_z"]))
            chart.apply_style()
    u.log("Style appliqué / Style applied × " + str(len(actors)))


def main():
    u.load_class(None, "/Script/MMARData.MMChart")
    selected = u.get_editor_subsystem(u.EditorActorSubsystem).get_selected_level_actors()
    actors = [a for a in selected if isinstance(a, u.MMChart)]
    path = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir())) / "MMStyle.json"
    if not path.is_file():
        raise FileNotFoundError("Fichier absent / Missing file " + str(path))
    apply_preset(actors, json.loads(path.read_text(encoding="utf-8-sig")))


if __name__ == "__main__":
    main()
