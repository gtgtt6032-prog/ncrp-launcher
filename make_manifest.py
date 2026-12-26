#!/usr/bin/env python3
"""
Generate manifest.json for NEON CITY ROLE PLAY (NCRP) Android Launcher.

Usage:
    python3 make_manifest.py /path/to/ncrp_data.zip https://your-host.com/files/
"""
import hashlib
import json
import os
import sys
import zipfile

def sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()

def main():
    if len(sys.argv) < 3:
        print("Usage: python3 make_manifest.py <modpack.zip> <base_url_ending_with_slash>")
        sys.exit(1)

    zip_path = sys.argv[1]
    base_url = sys.argv[2]
    if not base_url.endswith("/"):
        base_url += "/"

    if not os.path.isfile(zip_path):
        print(f"File not found: {zip_path}")
        sys.exit(1)

    size = os.path.getsize(zip_path)
    digest = sha256_file(zip_path)
    extracted = 0
    with zipfile.ZipFile(zip_path, "r") as zf:
        extracted = sum(info.file_size for info in zf.infolist())

    manifest = {
        "schema": 2,
        "launcher": {
            "versionCode": 2,
            "versionName": "NCRP-1.0.1",
            "apkUrl": "https://github.com/gtgtt6032-prog/ncrp-launcher/raw/main/NCRP-v1.0.1-arm32-arm64.apk"
        },
        "data": {
            "baseUrl": base_url,
            "extractedSize": extracted,
            "files": [
                {
                    "name": os.path.basename(zip_path),
                    "size": size,
                    "sha256": digest
                }
            ],
            "requiredFiles": [
                {"path": "texdb/gta3.img", "size": 0},
                {"path": "SAMP/settings.ini", "size": 0}
            ]
        }
    }

    with open("manifest.json", "w", encoding="utf-8") as out:
        json.dump(manifest, out, indent=2)
    print(f"Wrote manifest.json for {os.path.basename(zip_path)} ({size} bytes, sha256={digest})")

if __name__ == "__main__":
    main()
