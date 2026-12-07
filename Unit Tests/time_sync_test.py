#!/usr/bin/env python3
import subprocess
import time

def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True).stdout.strip()

info = dict(line.split("=", 1) for line in run(["timedatectl", "show"]).splitlines() if "=" in line)
print("System time:      ", time.strftime("%Y-%m-%d %H:%M:%S %Z"))
print("NTP enabled:      ", info.get("NTP"))
print("NTP synchronized: ", info.get("NTPSynchronized"))
print("Timezone:         ", info.get("Timezone"))
print("NTP server status:")
print(run(["timedatectl", "timesync-status"]) or "  (timesync-status unavailable)")
print("RTC (hwclock):    ", run(["sudo", "hwclock", "-r"]) or "not readable")

if info.get("NTPSynchronized") == "yes":
    print("\nNTP OK. Writing synced time to RTC so it's correct offline next boot...")
    subprocess.run(["sudo", "hwclock", "-w"])
else:
    print("\nNo NTP sync (no internet or NTP blocked on this network) -> system relies on the RTC.")
