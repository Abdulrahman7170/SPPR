"""Serveer uitsluitend de meegeleverde Coin Collector-site op deze pc."""
import argparse
from contextlib import ExitStack
import errno
import hashlib
from http.client import HTTPConnection, HTTPException
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import re
import socket
from threading import Thread
import time
from urllib.parse import unquote
import webbrowser


TYPES = {
    ".html": "text/html; charset=utf-8", ".css": "text/css", ".js": "text/javascript",
    ".woff": "font/woff", ".woff2": "font/woff2", ".ttf": "font/ttf",
    ".eot": "application/vnd.ms-fontobject", ".svg": "image/svg+xml",
    ".ico": "image/x-icon", ".jpg": "image/jpeg", ".png": "image/png",
}


def load_site(site):
    root = site.resolve(strict=True)
    pages = {}
    digest = hashlib.sha256()
    # De kleine build past in het geheugen. Een URL wordt nooit een bestandspad.
    for path in sorted(root.rglob("*")):
        name = path.relative_to(root).as_posix()
        if name not in ("index.html", "favicon.ico") and not name.startswith(("assets/", "images/")):
            continue
        if path.suffix not in TYPES or not path.is_file() or not path.resolve().is_relative_to(root):
            continue
        data = path.read_bytes()
        pages["/" + name] = (TYPES[path.suffix], data)
        digest.update(name.encode() + b"\0" + hashlib.sha256(data).digest())
    if "/index.html" not in pages:
        raise ValueError("Website/index.html ontbreekt. Pak de hele ZIP uit.")
    index = pages["/index.html"][1].decode("utf-8")
    links = re.findall(r'''(?:src|href)=["'](/assets/[^"']+\.(?:js|css))["']''', index)
    if not links or any(link not in pages for link in links):
        raise ValueError("De website mist JavaScript of CSS. Pak de hele ZIP uit.")
    return pages, digest.hexdigest()


class Handler(BaseHTTPRequestHandler):
    timeout = 5

    def log_message(self, *args):
        pass

    def do_GET(self):
        port = self.server.server_port
        if self.headers.get("Host", "").lower() not in (f"localhost:{port}", f"127.0.0.1:{port}", f"[::1]:{port}"):
            self.send_error(403)
            return
        path = unquote(self.path.partition("?")[0])
        if not path.startswith("/") or "\\" in path or ".." in path.split("/"):
            self.send_error(404)
            return
        if "." not in path and not path.startswith(("/assets/", "/images/")):
            path = "/index.html"  # Vue-router, ook na verversen van /my-account.
        if path not in self.server.pages:
            self.send_error(404)
            return
        mime, data = self.server.pages[path]
        self.send_response(200)
        self.send_header("Content-Type", mime)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("X-SPPR-Build", self.server.build)
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        if self.command == "GET":
            self.wfile.write(data)

    do_HEAD = do_GET


class LocalServer(ThreadingHTTPServer):
    allow_reuse_address = False

    def handle_error(self, request, client_address):
        pass  # Een afgebroken browserverbinding hoeft geen uitvoer te geven.


class LocalServer6(LocalServer):
    address_family = socket.AF_INET6


def same_site(address, build):
    connection = HTTPConnection(*address, timeout=2)
    try:
        connection.request("HEAD", "/my-account")
        response = connection.getresponse()
        return response.status == 200 and response.getheader("X-SPPR-Build") == build
    except (OSError, HTTPException):
        return False
    finally:
        connection.close()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--site", required=True, type=Path)
    parser.add_argument("--port", type=int, default=5173)
    parser.add_argument("--no-browser", action="store_true")
    args = parser.parse_args()
    if not 1 <= args.port <= 65535:
        parser.error("Kies een poort tussen 1 en 65535.")
    pages, build = load_site(args.site)
    url = f"http://localhost:{args.port}/my-account"
    servers = []
    with ExitStack() as stack:
        # Windows kan localhost via zowel IPv4 als IPv6 openen.
        for cls, host in ((LocalServer, "127.0.0.1"), (LocalServer6, "::1")):
            address = (host, args.port)
            try:
                server = stack.enter_context(cls(address, Handler))
            except OSError as error:
                if host == "::1" and error.errno in (errno.EAFNOSUPPORT, errno.EADDRNOTAVAIL):
                    continue
                if same_site(address, build):
                    continue
                raise SystemExit(f"Poort {args.port} is bezet of geblokkeerd. Sluit de andere website en probeer opnieuw.")
            server.pages, server.build = pages, build
            servers.append(server)
        for server in servers:
            Thread(target=server.serve_forever, daemon=True).start()
            stack.callback(server.shutdown)
        print(f"Coin Collector staat klaar op {url}", flush=True)
        if not args.no_browser:
            webbrowser.open(url)
        if servers:
            print("Laat dit venster open tijdens het spelen. Druk op Ctrl+C om te stoppen.", flush=True)
            while True:
                time.sleep(1)  # Ook de Windows-console van Python 3.11 blijft gevoelig voor Ctrl+C.


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
    except (OSError, ValueError) as error:
        raise SystemExit(f"Website starten mislukt. {error}")
