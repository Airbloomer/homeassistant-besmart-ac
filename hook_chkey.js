'use strict';
function hx(b) { var s = ''; for (var i = 0; i < b.length; i++) s += ('0' + (b[i] & 0xff).toString(16)).slice(-2); return s; }

// --- native mbedtls_gcm_setkey: catches ALL native GCM keys (incl. channel key) ---
function installNative() {
  var MOD = 'libthing_security.so';
  if (!Process.findModuleByName(MOD)) return false;
  try {
    var sk = Module.getExportByName(MOD, 'mbedtls_gcm_setkey'); // (ctx, cipher, key*, keybits)
    Interceptor.attach(sk, {
      onEnter: function (a) {
        try {
          var bits = a[3].toInt32(); var nb = bits / 8;
          if (nb >= 16 && nb <= 32) {
            var k = new Uint8Array(a[2].readByteArray(nb));
            console.log('[GCMKEY] bits=' + bits + ' key=' + hx(k) + ' ascii=' + tryAscii(k));
          }
        } catch (e) {}
      }
    });
    console.log('[+] hooked mbedtls_gcm_setkey');
    // keystore decoders in the algorithm lib (t_s.bmp sign key, maybe t_cdc.tcfg channel key)
    var ALG = 'libthing_security_algorithm.so';
    ['read_keys_from_content', 'read_keys_from_file'].forEach(function (fn) {
      try {
        var p = Module.getExportByName(ALG, fn);
        Interceptor.attach(p, {
          onEnter: function (a) { this.appId = a[0].readUtf8String(); this.pKeys = a[1]; this.pCount = a[2]; },
          onLeave: function (ret) {
            try {
              var cnt = this.pCount.readInt(); var arr = this.pKeys.readPointer();
              console.log('\n[' + fn.toUpperCase() + '] appId=' + JSON.stringify(this.appId) + ' count=' + cnt);
              for (var i = 0; i < cnt && i < 8; i++) {
                var kp = arr.add(i * Process.pointerSize).readPointer();
                console.log('  key[' + i + ']=' + JSON.stringify(kp.readUtf8String()));
              }
            } catch (e) {}
          }
        });
        console.log('[+] hooked ' + fn);
      } catch (e) {}
    });
    return true;
  } catch (e) { console.log('[-] gcm_setkey: ' + e); return false; }
}
function tryAscii(u8) { try { var s = ''; for (var i = 0; i < u8.length; i++) { var c = u8[i]; if (c < 32 || c > 126) return '<bin>'; s += String.fromCharCode(c); } return s; } catch (e) { return '<e>'; } }

Java.perform(function () {
  console.log('[*] hook_chkey loaded');
  // Java AES keys
  try {
    var SKS = Java.use('javax.crypto.spec.SecretKeySpec');
    SKS.$init.overload('[B', 'java.lang.String').implementation = function (k, alg) {
      try {
        var u = []; for (var i = 0; i < k.length; i++) u.push(k[i] & 0xff);
        console.log('[KEYSPEC] alg=' + alg + ' len=' + k.length + ' hex=' + hx(u) + ' ascii=' + tryAscii(u));
      } catch (e) {}
      return this.$init(k, alg);
    };
    console.log('[+] hooked SecretKeySpec');
  } catch (e) { console.log('[-] SKS: ' + e); }

  // getChKey + related native-backed methods
  try {
    var SNA = Java.use('com.thingclips.smart.security.jni.SecureNativeApi');
    SNA.getChKey.implementation = function (ctx, b) {
      var out = this.getChKey(ctx, b);
      try { console.log('\n[GETCHKEY] inLen=' + (b ? b.length : 0) + ' -> ' + JSON.stringify(String(out))); } catch (e) {}
      return out;
    };
    console.log('[+] hooked getChKey');
    SNA.getEncryptoKey.overload('java.lang.String', 'java.lang.String').implementation = function (a, b) {
      var out = this.getEncryptoKey(a, b);
      try { var u = []; for (var i = 0; i < out.length; i++) u.push(out[i] & 0xff); console.log('[ENCKEY] a=' + JSON.stringify(a) + ' -> ' + tryAscii(u)); } catch (e) {}
      return out;
    };
  } catch (e) { console.log('[-] SNA: ' + e); }

  rpc.exports = {
    chkey: function () { var r = null; Java.perform(function () { try { var S = Java.use('com.thingclips.smart.security.jni.SecureNativeApi'); } catch (e) {} }); return r; }
  };
});

if (!installNative()) { var n = 0; var t = setInterval(function () { n++; if (installNative() || n > 60) clearInterval(t); }, 500); }
