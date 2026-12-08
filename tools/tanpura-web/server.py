#!/usr/bin/env python3
import io
import json
import math
import os
import subprocess
import tempfile
import wave
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WEB_DIR = Path(__file__).resolve().parent
RENDERER = ROOT / "build-host" / "tanpura_web_render"
REFERENCE_RENDERER = ROOT / "build-host" / "tanpura_ref"
REFERENCE_RATE = 24000000 / 544 / 2
SWARA_RATIOS = (0.500, 0.527, 0.562, 0.593, 0.625, 0.667, 0.703, 0.750, 0.790,
                0.833, 0.889, 0.949, 1.000, 1.053, 1.125, 1.185, 1.250, 1.333)


def swara_ratio(swara):
    if not isinstance(swara, int) or isinstance(swara, bool) or not 0 <= swara < len(SWARA_RATIOS):
        raise ValueError("Swara fuori intervallo.")
    return SWARA_RATIOS[swara] / SWARA_RATIOS[0]


def first_string_hz(sa_hz, swara):
    return sa_hz * swara_ratio(swara) * 0.5


def checked_values(data):
    fields = {
        "sa": (-1900, 700, int),
        "first": (0, 17, int),
        "jawari": (1, 6, int),
        "volume": (0, 100, int),
        "length": (0.7, 1.1, float),
        "ei": (0.25, 4.0, float),
        "s0": (-1.0, 1.5, float),
        "s1": (0.0, 0.02, float),
        "s3": (0.0, 0.00002, float),
        "xc_trim": (-1.0, 1.0, float),
        "kc": (0.0, 600000.0, float),
        "rc": (0.0, 5.0, float),
        "pluck": (0.1, 0.7, float),
        "cycle": (25, 100, int),
    }
    if not isinstance(data, dict) or set(data) != set(fields) | {"engine", "material", "radius", "wc", "xb", "wb", "kb"}:
        raise ValueError("Richiesta incompleta o con campi non supportati.")
    if data["engine"] not in ("firmware", "dafx"):
        raise ValueError("Motore non supportato.")
    if data["material"] not in ("steel", "bronze"):
        raise ValueError("Materiale non supportato.")
    values = {}
    for name, (minimum, maximum, kind) in fields.items():
        value = data[name]
        if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value):
            raise ValueError(f"Valore non numerico per {name}.")
        if value < minimum or value > maximum or (kind is int and int(value) != value):
            raise ValueError(f"{name} fuori intervallo ({minimum}–{maximum}).")
        values[name] = int(value) if kind is int else float(value)
    for name, minimum, maximum in (
        ("radius", 0.1, 0.24),
        ("wc", 0.6, 2.4),
        ("xb", 8.0, 12.0),
        ("wb", 0.8, 4.0),
        ("kb", 100000000.0, 800000000.0),
    ):
        value = data[name]
        if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value):
            raise ValueError(f"Valore non numerico per {name}.")
        if value < minimum or value > maximum:
            raise ValueError(f"{name} fuori intervallo ({minimum}–{maximum}).")
        values[name] = float(value)
    values["engine"] = data["engine"]
    values["material"] = data["material"]
    return values


class Handler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(WEB_DIR), **kwargs)

    def send_json(self, status, message):
        payload = json.dumps({"error": message}, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(payload)))
        self.end_headers()
        self.wfile.write(payload)

    def do_POST(self):
        if self.path != "/api/render":
            self.send_json(404, "Endpoint non trovato.")
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if length <= 0 or length > 4096:
                raise ValueError("Dimensione della richiesta non valida.")
            values = checked_values(json.loads(self.rfile.read(length)))
        except (ValueError, json.JSONDecodeError) as error:
            self.send_json(400, str(error))
            return

        with tempfile.TemporaryDirectory(prefix="teentaal-tanpura-") as temp_dir:
            output = Path(temp_dir) / "tanpura.wav"
            if values["engine"] == "firmware":
                args = [
                    str(RENDERER), str(output),
                    str(values["sa"]), str(values["first"]), str(values["jawari"]),
                    str(values["volume"]), format(values["length"], ".8g"),
                    format(values["ei"], ".8g"), format(values["s0"], ".8g"),
                    format(values["s1"], ".8g"), format(values["s3"], ".8g"),
                    format(values["xc_trim"], ".8g"), format(values["kc"], ".8g"),
                    format(values["rc"], ".8g"), format(values["pluck"], ".8g"),
                    str(values["cycle"]),
                ]
            else:
                sa_hz = 440.0 * 2 ** ((values["sa"] - 900) / 1200)
                period = values["cycle"] / 10
                first_hz = first_string_hz(sa_hz, values["first"])
                xc = (3 + values["jawari"] + values["xc_trim"]) * 0.001
                args = [
                    str(REFERENCE_RENDERER), "-web-wav",
                    "-fs", format(REFERENCE_RATE, ".12g"),
                    "-dur", format(4 * period, ".8g"),
                    "-cycle", format(period, ".8g"),
                    "-L", format(values["length"], ".8g"),
                    "-ei-scale", format(values["ei"], ".8g"),
                    "-volume", str(values["volume"]),
                    "-xc", format(xc, ".8g"),
                    "-wc", format(values["wc"] * 0.001, ".8g"),
                    "-kc", format(values["kc"], ".8g"),
                    "-rc", format(values["rc"], ".8g"),
                    "-xb", format(values["xb"] * 0.001, ".8g"),
                    "-wb", format(values["wb"] * 0.001, ".8g"),
                    "-kb", format(values["kb"], ".8g"),
                    "-s0", format(0.6 if values["s0"] < 0 else values["s0"], ".8g"),
                    "-s1", format(values["s1"], ".8g"),
                    "-s3", format(values["s3"], ".8g"),
                    "-xe", format(values["pluck"] * values["length"], ".8g"),
                    "-s", f"{first_hz:.10g}:{values['material']}:{values['radius'] * 0.001:.8g}",
                    "-s", f"{sa_hz:.10g}:{values['material']}:{values['radius'] * 0.001:.8g}",
                    "-s", f"{sa_hz:.10g}:{values['material']}:{values['radius'] * 0.001:.8g}",
                    "-s", f"{sa_hz * 0.5:.10g}:bronze:0.00018",
                    "-p", "0:0.02",
                    "-p", f"1:{0.02 + period * 0.25:.10g}",
                    "-p", f"2:{0.02 + period * 0.5:.10g}",
                    "-p", f"3:{0.02 + period * 0.75:.10g}",
                    str(output),
                ]
            try:
                result = subprocess.run(args, capture_output=True, text=True, timeout=120, check=False)
            except subprocess.TimeoutExpired:
                self.send_json(504, "Render troppo lento; riduci il ciclo o i parametri del modello.")
                return
            except OSError as error:
                self.send_json(500, f"Impossibile avviare il renderer locale: {error}")
                return
            if result.returncode:
                self.send_json(500, result.stderr.strip() or "Il renderer non ha prodotto audio.")
                return
            try:
                with wave.open(str(output), "rb") as source:
                    params = source.getparams()
                    period_frames = int(params.framerate * values["cycle"] / 10)
                    source.setpos(max(0, params.nframes - period_frames))
                    audio = source.readframes(period_frames)
                response = io.BytesIO()
                with wave.open(response, "wb") as target:
                    target.setparams(params)
                    target.writeframes(audio)
                payload = response.getvalue()
            except (OSError, EOFError, wave.Error) as error:
                self.send_json(500, f"Audio renderizzato non leggibile: {error}")
                return

        self.send_response(200)
        self.send_header("Content-Type", "audio/wav")
        self.send_header("Content-Length", str(len(payload)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(payload)


if __name__ == "__main__":
    missing = [path for path in (RENDERER, REFERENCE_RENDERER) if not path.is_file()]
    if missing:
        raise SystemExit(f"Renderer mancanti: esegui `bash tools/tanpura-web.sh` (attesi {', '.join(map(str, missing))}).")
    try:
        port = int(os.environ.get("TEENTAAL_TANPURA_PORT", "8792"))
    except ValueError as error:
        raise SystemExit("TEENTAAL_TANPURA_PORT deve essere un numero tra 1 e 65535.") from error
    if not 1 <= port <= 65535:
        raise SystemExit("TEENTAAL_TANPURA_PORT deve essere un numero tra 1 e 65535.")
    address = ("127.0.0.1", port)
    print(f"Webapp tanpura: http://{address[0]}:{address[1]}/ (solo localhost)")
    ThreadingHTTPServer(address, Handler).serve_forever()
