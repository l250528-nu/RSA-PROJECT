# server.py - connects the web page to rsa_cli (our C++ code).
# Run:  python server.py   then open http://localhost:8000
import json
import os
import subprocess
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

here = os.path.dirname(os.path.abspath(__file__))
exe = os.path.join(here, "rsa_cli" + (".exe" if os.name == "nt" else ""))
allowed = ["keys", "enc", "dec", "pow", "egcd", "brk", "mulmod", "gcd", "inv", "prime", "encn", "decn", "bs"]


class Handler(BaseHTTPRequestHandler):
    def send(self, code, body, kind):
        data = body.encode("utf-8") if isinstance(body, str) else body
        self.send_response(code)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path in ("/", "/index.html"):
            with open(os.path.join(here, "rsa_studio.html"), "rb") as f:
                self.send(200, f.read(), "text/html; charset=utf-8")
        else:
            self.send(404, "not found", "text/plain")

    def do_POST(self):
        if self.path != "/api":
            self.send(404, "not found", "text/plain")
            return
        size = int(self.headers.get("Content-Length", 0))
        try:
            args = json.loads(self.rfile.read(size))
        except ValueError:
            self.send(400, "ERR bad request", "text/plain")
            return
        if not isinstance(args, list) or len(args) == 0 or args[0] not in allowed:
            self.send(400, "ERR bad command", "text/plain")
            return
        if not os.path.exists(exe):
            self.send(500, "ERR rsa_cli is not compiled yet", "text/plain")
            return
        try:
            result = subprocess.run([exe] + [str(a) for a in args],
                                    capture_output=True, text=True, timeout=30)
            self.send(200, result.stdout.strip(), "text/plain")
        except subprocess.TimeoutExpired:
            self.send(200, "ERR took too long", "text/plain")
        except OSError:
            self.send(200, "ERR could not run rsa_cli", "text/plain")

    def log_message(self, *args):
        pass  # keep the terminal quiet


print("RSA Studio running at http://localhost:8000  (Ctrl+C to stop)")
ThreadingHTTPServer(("127.0.0.1", 8000), Handler).serve_forever()