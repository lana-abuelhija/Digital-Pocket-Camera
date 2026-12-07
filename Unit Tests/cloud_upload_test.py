#!/usr/bin/env python3
import os
import sys
import time
from google.cloud import storage

KEY_FILE = "serviceAccountKey.json"
BUCKET = "el-pocketcamera.firebasestorage.app"

def main():
    photo = sys.argv[1] if len(sys.argv) > 1 else "test.jpg"
    count = int(sys.argv[2]) if len(sys.argv) > 2 else 10
    if not os.path.exists(photo):
        print(f"FAIL: {photo} not found")
        return
    if not os.path.exists(KEY_FILE):
        print(f"FAIL: {KEY_FILE} not found in this folder")
        return

    bucket = storage.Client.from_service_account_json(KEY_FILE).bucket(BUCKET)
    size_mb = os.path.getsize(photo) / 1e6
    print(f"Uploading {photo} ({size_mb:.2f} MB) x{count} to {BUCKET}")

    ok, times = 0, []
    for i in range(count):
        blob = bucket.blob(f"unit_test/test_{int(time.time())}_{i}.jpg")
        t0 = time.monotonic()
        try:
            blob.upload_from_filename(photo, content_type="image/jpeg", timeout=60)
            dt = time.monotonic() - t0
            times.append(dt)
            ok += 1
            print(f"  {i+1}/{count} OK  {dt:.1f}s  ({size_mb / dt:.2f} MB/s)")
        except Exception as e:
            print(f"  {i+1}/{count} FAIL: {e}")

    print("\n--- SUMMARY ---")
    print(f"Success: {ok}/{count}")
    if times:
        print(f"Avg {sum(times)/len(times):.1f}s per photo, min {min(times):.1f}s, max {max(times):.1f}s")
    print("Check the files in Firebase console > Storage > unit_test/")

if __name__ == "__main__":
    main()
