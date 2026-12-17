#!/usr/bin/env python3
"""Build the Cloudflare Pages _worker.js that serves the Aurora Launcher site.

The site is deployed as a single Pages Function worker: every file is embedded
as a JSON-escaped string, the GPL LICENSE is embedded gzip+base64 and inflated
with DecompressionStream at request time.

Usage: python3 scripts/build-site-worker.py [output-path]
"""
import base64
import gzip
import json
import sys
from pathlib import Path

SITE = Path(__file__).resolve().parent.parent / "site"

PAGES = {
    "index.html": "text/html; charset=utf-8",
    "styles.css": "text/css; charset=utf-8",
    "script.js": "text/javascript; charset=utf-8",
    "aurora.svg": "image/svg+xml",
    "NOTICE": "text/plain; charset=utf-8",
}


def main() -> None:
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("/tmp/site-worker.js")
    entries = []
    for name, ctype in PAGES.items():
        content = (SITE / name).read_text(encoding="utf-8")
        entries.append(f"  {json.dumps('/' + name, ensure_ascii=False)}: [{json.dumps(ctype, ensure_ascii=False)}, {json.dumps(content, ensure_ascii=False)}]")
    license_gz = base64.b64encode(gzip.compress((SITE / "LICENSE").read_bytes(), 9)).decode()
    entries_block = (",\n").join(entries)

    src = f"""const PAGES = {{
{entries_block}
}};

const LICENSE_GZ = {json.dumps(license_gz)};

const SECURITY_HEADERS = {{
  "X-Content-Type-Options": "nosniff",
  "Referrer-Policy": "strict-origin-when-cross-origin",
  "X-Frame-Options": "DENY",
  "Content-Security-Policy": "default-src 'self'; img-src 'self' data:; style-src 'self'; script-src 'self'; base-uri 'self'; frame-ancestors 'none'",
}};

export default {{
  async fetch(request) {{
    const url = new URL(request.url);
    let path = url.pathname;
    if (path === "/") path = "/index.html";

    if (path === "/LICENSE") {{
      const bin = Uint8Array.from(atob(LICENSE_GZ), (c) => c.charCodeAt(0));
      const text = await new Response(
        new Blob([bin]).stream().pipeThrough(new DecompressionStream("gzip")),
      ).text();
      return new Response(text, {{
        headers: {{ ...SECURITY_HEADERS, "Content-Type": "text/plain; charset=utf-8" }},
      }});
    }}

    const hit = PAGES[path];
    if (!hit) {{
      return new Response("Not found", {{ status: 404, headers: SECURITY_HEADERS }});
    }}
    return new Response(hit[1], {{
      headers: {{ ...SECURITY_HEADERS, "Content-Type": hit[0] }},
    }});
  }},
}};
"""
    out.write_text(src, encoding="utf-8")
    print(f"wrote {out} ({len(src.encode())} bytes)")


if __name__ == "__main__":
    main()
