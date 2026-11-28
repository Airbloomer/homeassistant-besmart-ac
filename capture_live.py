#!/usr/bin/env python3
"""Spawn BeSMART under Frida and stream hook output for a long window while the UI
is driven externally (adb). Does NOT kill the app. Ctrl-C or timeout ends it."""
import sys, time, frida

PKG = "com.besmartac.besmart"
DUR = float(sys.argv[1]) if len(sys.argv) > 1 else 240.0

def main():
    dev = frida.get_usb_device(timeout=15)
    pid = dev.spawn([PKG])
    session = dev.attach(pid)
    with open("hook_sign_plus.js") as f:
        src = f.read()
    script = session.create_script(src)
    script.on("message", lambda m, d: print("[SCRIPT-ERROR]", m.get("stack") or m) if m.get("type") == "error" else None)
    script.set_log_handler(lambda level, text: (print(text), sys.stdout.flush()))
    script.load()
    dev.resume(pid)
    print("[*] resumed pid %d; streaming for %.0fs" % (pid, DUR)); sys.stdout.flush()
    t0 = time.time()
    while time.time() - t0 < DUR:
        time.sleep(1)
    print("[*] window elapsed")

if __name__ == "__main__":
    main()
