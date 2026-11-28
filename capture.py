#!/usr/bin/env python3
"""Spawn BeSMART under Frida, load hook_sign_plus.js, collect output, and force
one on-demand sign so the native HMAC key-dump fires even headless."""
import sys, time, frida

PKG = "com.besmartac.besmart"
WAIT_INIT = float(sys.argv[1]) if len(sys.argv) > 1 else 14.0
WAIT_TAIL = float(sys.argv[2]) if len(sys.argv) > 2 else 8.0
TEST_CANON = "a=test.api||clientId=TESTCLIENT||time=1700000000||v=1.0"

def main():
    dev = frida.get_usb_device(timeout=15)
    print("[*] device:", dev)
    pid = dev.spawn([PKG])
    print("[*] spawned pid", pid)
    session = dev.attach(pid)
    with open("hook_sign_plus.js") as f:
        src = f.read()
    script = session.create_script(src)

    def on_message(msg, data):
        if msg.get("type") == "error":
            print("[SCRIPT-ERROR]", msg.get("stack") or msg)
        else:
            print("[MSG]", msg)
    script.on("message", on_message)
    script.set_log_handler(lambda level, text: print(text))
    script.load()
    dev.resume(pid)
    print("[*] resumed; waiting %.0fs for SDK init..." % WAIT_INIT)
    time.sleep(WAIT_INIT)

    # Force an on-demand sign -> triggers [HMACKEY] native dump + a (canonical,sign) pair
    try:
        exports = getattr(script, "exports_sync", None) or script.exports
        print("[*] calling rpc sign() with:", TEST_CANON)
        out = exports.sign(TEST_CANON)
        print("[RPCSIGN] canonical=%r sign=%r" % (TEST_CANON, out))
    except Exception as e:
        print("[*] rpc sign failed (SDK maybe not inited yet):", e)

    time.sleep(WAIT_TAIL)
    try:
        dev.kill(pid)
    except Exception:
        pass
    print("[*] done")

if __name__ == "__main__":
    main()
