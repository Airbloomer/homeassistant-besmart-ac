import sys, time, frida
PID=int(sys.argv[1]); DUR=float(sys.argv[2]) if len(sys.argv)>2 else 90.0
dev=frida.get_usb_device(timeout=15)
session=dev.attach(PID)
script=session.create_script(open("hook_sign_plus.js").read())
script.on("message", lambda m,d: print("[SCRIPT-ERROR]", m.get("stack") or m) if m.get("type")=="error" else None)
script.set_log_handler(lambda level,text:(print(text),sys.stdout.flush()))
script.load()
print("[*] attached pid %d; streaming %.0fs"%(PID,DUR)); sys.stdout.flush()
t0=time.time()
while time.time()-t0<DUR: time.sleep(1)
