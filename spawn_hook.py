import sys, time, frida
PKG="com.besmartac.besmart"; HOOK=sys.argv[1]; DUR=float(sys.argv[2]) if len(sys.argv)>2 else 180
dev=frida.get_usb_device(timeout=15); pid=dev.spawn([PKG]); s=dev.attach(pid)
sc=s.create_script(open(HOOK).read())
sc.on("message", lambda m,d: print("[ERR]", m.get("stack") or m) if m.get("type")=="error" else None)
sc.set_log_handler(lambda l,t:(print(t),sys.stdout.flush()))
sc.load(); dev.resume(pid); print("[*] resumed",pid); sys.stdout.flush()
t0=time.time()
while time.time()-t0<DUR: time.sleep(1)
