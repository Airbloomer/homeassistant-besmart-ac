import frida,sys,time
PID=int(sys.argv[1]); DUR=float(sys.argv[2])
dev=frida.get_usb_device(timeout=15); s=dev.attach(PID)
sc=s.create_script(open('hook_http.js').read())
sc.on("message", lambda m,d: print("[ERR]", m.get("stack") or m) if m.get("type")=="error" else None)
sc.set_log_handler(lambda l,t:(print(t),sys.stdout.flush()))
sc.load(); print("[*] http hook attached"); sys.stdout.flush()
t0=time.time()
while time.time()-t0<DUR: time.sleep(1)
