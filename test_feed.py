import json
import os
from unittest.mock import patch
import tempfile
import threading
import zipfile
from pathlib import Path
from http.server import BaseHTTPRequestHandler, HTTPServer
from feed import update

data = b'[{"label":"Lyon","value":-4.2}]'


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        self.send_response(200)
        self.end_headers()
        self.wfile.write(data)


with tempfile.TemporaryDirectory() as d:
    p = Path(d)
    out = p / "test.tsv"
    update("demo.csv", out)
    assert len(out.read_text().splitlines()) == 4
    (p / "a.json").write_bytes(data)
    update(str(p / "a.json"), out)
    expected = "Lyon\t-4.20\n"
    assert out.read_text("utf-8-sig") == expected
    (p / "a.json").write_bytes(b"[]")
    try:
        update(str(p / "a.json"), out)
    except ValueError:
        pass
    else:
        raise AssertionError
    assert out.read_text("utf-8-sig") == expected
    with zipfile.ZipFile(p / "a.xlsx", "w") as z:
        z.writestr("xl/worksheets/sheet1.xml", """<worksheet xmlns="urn:test"><sheetData>
        <row><c r="A1"><v>label</v></c><c r="B1"><v>value</v></c></row>
        <row><c r="A2" t="inlineStr"><is><t>Nice</t></is></c><c r="B2"><v>8</v></c></row>
        </sheetData></worksheet>""")
    update(str(p / "a.xlsx"), out)
    assert out.read_text("utf-8-sig") == "Nice\t8.00\n"
    (p / "a.json").write_text(json.dumps({"result":{"rows":[{"city":"Évry","stats":{"count":12}}]}}), encoding="utf-8")
    update(str(p / "a.json"), out, root="result.rows", label="city", value="stats.count")
    assert out.read_text("utf-8-sig") == "Évry\t12.00\n"
    stamp = out.stat().st_mtime_ns
    update(str(p / "a.json"), out, root="result.rows", label="city", value="stats.count")
    assert out.stat().st_mtime_ns == stamp
    csv_file = p / "mapped.csv"
    csv_file.write_text("points;ville\n4,5;Nîmes\n", encoding="utf-8")
    update(str(csv_file), out, label="ville", value="points")
    assert out.read_text("utf-8-sig") == "Nîmes\t4.50\n"
    for bad in ["NaN","-Infinity","1e64","abc",""]:
        csv_file.write_text("label;value\nX;" + bad, encoding="utf-8")
        try:
            update(str(csv_file), out)
        except Exception:
            pass
        else:
            raise AssertionError
        assert out.read_text("utf-8-sig") == "Nîmes\t4.50\n"
    with patch.dict(os.environ, {"MMAR_TOKEN":"dummy"}):
        try:
            update("http://127.0.0.1:1/", out)
        except ValueError:
            pass
        else:
            raise AssertionError
    with patch.dict(os.environ, {"MMAR_TOKEN":""}), HTTPServer(("127.0.0.1", 0), Handler) as server:
        threading.Thread(target=server.handle_request, daemon=True).start()
        update("http://127.0.0.1:%s/" % server.server_port, out)
        assert out.read_text("utf-8-sig") == expected
print("Réussi / Passed")
