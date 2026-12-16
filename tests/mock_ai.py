#!/usr/bin/env python3
"""Mock AI backends for AICL tests (test tooling only, not a runtime dependency).
Serves OpenAI-compatible /v1/chat/completions and Ollama /api/generate."""
import json
from http.server import BaseHTTPRequestHandler, HTTPServer
import sys

class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass
    def do_POST(self):
        length = int(self.headers.get("Content-Length", 0))
        body = json.loads(self.rfile.read(length) or b"{}")
        if self.path.endswith("/chat/completions"):
            prompt = body["messages"][-1]["content"]
            answer = "mock-answer: " + prompt[:60]
            payload = {
                "choices": [{"message": {"role": "assistant", "content": answer}}],
                "usage": {"prompt_tokens": 11, "completion_tokens": 7},
            }
        elif self.path.endswith("/api/generate"):
            prompt = body.get("prompt", "")
            payload = {"response": "local-answer: " + prompt[-40:],
                       "prompt_eval_count": 5, "eval_count": 3}
        else:
            self.send_response(404); self.end_headers(); return
        data = json.dumps(payload).encode()
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)
    def do_GET(self):
        data = b"mock-network-ok"
        self.send_response(200)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

if __name__ == "__main__":
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 18765
    HTTPServer(("127.0.0.1", port), Handler).serve_forever()
