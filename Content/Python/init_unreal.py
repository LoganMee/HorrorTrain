"""Local editor automation; requests execute on the editor main thread."""
import contextlib
import io
import json
import queue
import secrets
from pathlib import Path
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import unreal

_pending = queue.Queue()
_token = secrets.token_urlsafe(32)
_token_path = Path(unreal.Paths.project_saved_dir()) / "UnrealMCP.token"
_token_path.parent.mkdir(parents=True, exist_ok=True)
_token_path.write_text(_token)
class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass
    def do_POST(self):
        if self.path != "/execute":
            self.send_error(404)
            return
        if self.headers.get("Origin") or not secrets.compare_digest(self.headers.get("Authorization", ""), "Bearer " + _token):
            self.send_error(403)
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if not 0 < length <= 1048576:
                raise ValueError("Invalid request size")
            code = json.loads(self.rfile.read(length))["code"]
            if not isinstance(code, str):
                raise ValueError("code must be a string")
            done, result = threading.Event(), {}
            _pending.put((code, done, result))
            if not done.wait(120):
                raise TimeoutError("Editor did not respond within 120 seconds")
            payload = json.dumps(result).encode()
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(payload)))
            self.end_headers()
            self.wfile.write(payload)
        except Exception as exc:
            self.send_error(500, str(exc))

def _tick(delta):
    try:
        code, done, result = _pending.get_nowait()
    except queue.Empty:
        return
    output = io.StringIO()
    try:
        with contextlib.redirect_stdout(output), contextlib.redirect_stderr(output):
            exec(compile(code, "<HorrorTrainMCP>", "exec"), {"unreal": unreal})
        result.update(ok=True, output=output.getvalue())
    except Exception as exc:
        result.update(ok=False, output=output.getvalue(), error=str(exc))
    finally:
        done.set()

try:
    _server = ThreadingHTTPServer(("127.0.0.1", 18765), Handler)
    _server.daemon_threads = True
    _handle = unreal.register_slate_post_tick_callback(_tick)
    threading.Thread(target=_server.serve_forever, daemon=True).start()
    unreal.log("HorrorTrain MCP bridge listening on 127.0.0.1:18765")
except OSError as exc:
    unreal.log_warning("HorrorTrain MCP bridge could not start: " + str(exc))
