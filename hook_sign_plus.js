/*
 * Enhanced Frida hook for BeSMART AC EVO2 (com.besmartac.besmart) Tuya REST signer.
 *
 * Captures, in one run (NO login needed — the pre-login
 * thing.m.user.username.token.get is signed on the login screen):
 *   [SIGN]     canonical -> sign              (Java pbbppqb.bdpdqbp)
 *   [PARAMS]   raw param map -> sign          (Java ThingApiSignManager)
 *   [APPINFO]  appId / appSecret              (Java setAppkey/setAppSecret + fields)
 *   [NATIVE0]  init(appSecret, appId)         (Java doCommandNative cmd 0)
 *   [RKC]      appId -> derivedKey0 = keys[0]  (native read_keys_from_content, EXPORTED)
 *   [HMACKEY]  the FULL assembled HMAC key    (native libthing_security.so HMAC fn)
 *
 * [HMACKEY] is the jackpot: it is the exact key bytes passed to HMAC-SHA256, so the
 * Python client needs nothing else (no decoder, no appId, no layout guessing).
 * [RKC] + [APPINFO] + [SIGN] are the offset-independent fallback for validate.py.
 *
 * Usage (emulator on this Mac):
 *   frida -U -f com.besmartac.besmart -l hook_sign_plus.js
 */
'use strict';

// libthing_security.so internal HMAC fn FUN_001179f8; Ghidra image base 0x100000
// => module offset 0x179f8. Args at entry: x0=md_ctx x1=keyptr x2=keylen
// x3=msgptr x4=msglen x5=out(32). If the base assumption is off, [HMACKEY] simply
// won't fire sanely; the [RKC]/[APPINFO] path still delivers everything.
var HMAC_MODULE = 'libthing_security.so';
var HMAC_OFFSET = 0x179f8;

function hx(ptr, len) {
  try { return hexdump(ptr, { length: len, header: false, ansi: false }); }
  catch (e) { return '<hexdump err ' + e + '>'; }
}
function rawHex(ptr, len) {
  var b = new Uint8Array(ptr.readByteArray(len));
  var s = '';
  for (var i = 0; i < b.length; i++) s += ('0' + b[i].toString(16)).slice(-2);
  return s;
}
function asAscii(ptr, len) {
  try { return ptr.readUtf8String(len); } catch (e) { return '<non-utf8>'; }
}

// ---- native hooks (install ASAP, independent of Java VM) --------------------
function installNative() {
  // read_keys_from_content(const char* appId, char*** keys, int* count, const void* bmp)
  try {
    var rkc = Module.getExportByName('libthing_security_algorithm.so', 'read_keys_from_content');
    Interceptor.attach(rkc, {
      onEnter: function (args) {
        this.appId = args[0].readUtf8String();
        this.pKeys = args[1];
        this.pCount = args[2];
      },
      onLeave: function (ret) {
        try {
          var count = this.pCount.readInt();
          var keysArr = this.pKeys.readPointer();
          console.log('\n[RKC] ret=' + ret.toInt32() + ' appId=' + JSON.stringify(this.appId) + ' count=' + count);
          for (var i = 0; i < count && i < 8; i++) {
            var kp = keysArr.add(i * Process.pointerSize).readPointer();
            console.log('[RKC] keys[' + i + ']=' + JSON.stringify(kp.readUtf8String()));
          }
        } catch (e) { console.log('[RKC] onLeave err ' + e); }
      }
    });
    console.log('[+] hooked read_keys_from_content');
  } catch (e) { console.log('[-] read_keys_from_content hook failed: ' + e); }

  // FUN_001179f8 — the HMAC core. Dump key + msg at entry, digest at leave.
  try {
    var mod = Process.findModuleByName(HMAC_MODULE);
    if (!mod) { console.log('[-] ' + HMAC_MODULE + ' not loaded yet; retrying later'); return false; }
    console.log('[i] ' + HMAC_MODULE + ' base=' + mod.base + ' size=' + mod.size);
    var target = mod.base.add(HMAC_OFFSET);
    Interceptor.attach(target, {
      onEnter: function (args) {
        this.keyPtr = args[1]; this.keyLen = args[2].toInt32();
        this.msgPtr = args[3]; this.msgLen = args[4].toInt32();
        this.out = args[5];
        if (this.keyLen > 16 && this.keyLen < 1024 && this.msgLen >= 0 && this.msgLen < 65536) {
          console.log('\n[HMACKEY] keyLen=' + this.keyLen + ' keyHex=' + rawHex(this.keyPtr, this.keyLen));
          console.log('[HMACKEY] keyAscii=' + JSON.stringify(asAscii(this.keyPtr, this.keyLen)));
          console.log('[HMACKEY] msgLen=' + this.msgLen + ' msg=' + JSON.stringify(asAscii(this.msgPtr, this.msgLen)));
          this.valid = true;
        }
      },
      onLeave: function (ret) {
        if (this.valid) {
          try { console.log('[HMACKEY] digest=' + rawHex(this.out, 32)); } catch (e) {}
        }
      }
    });
    console.log('[+] hooked ' + HMAC_MODULE + '!0x' + HMAC_OFFSET.toString(16) + ' @ ' + target);
    return true;
  } catch (e) { console.log('[-] HMAC native hook failed: ' + e); return false; }
}

// ---- anti-debug soft bypass -------------------------------------------------
function installAntiDebug() {
  try {
    var fgets = Module.getExportByName(null, 'fgets');
    Interceptor.attach(fgets, {
      onLeave: function (ret) {
        if (!ret.isNull()) {
          try {
            var line = ret.readUtf8String();
            if (line && line.indexOf('TracerPid:') >= 0) ret.writeUtf8String('TracerPid:\t0\n');
          } catch (e) {}
        }
      }
    });
    console.log('[+] TracerPid spoof (fgets) installed');
  } catch (e) { console.log('[-] fgets hook failed: ' + e); }
}

// ---- Java hooks -------------------------------------------------------------
function installJava() {
  Java.perform(function () {
    try {
      var Debug = Java.use('android.os.Debug');
      Debug.isDebuggerConnected.implementation = function () { return false; };
      console.log('[+] Debug.isDebuggerConnected -> false');
    } catch (e) {}

    try {
      var PB = Java.use('com.thingclips.sdk.network.pbbppqb');
      PB.bdpdqbp.overload('java.lang.String').implementation = function (canonical) {
        var out = this.bdpdqbp(canonical);
        console.log('\n[SIGN] canonical=' + JSON.stringify(canonical));
        console.log('[SIGN] sign     =' + JSON.stringify(out));
        return out;
      };
      console.log('[+] hooked pbbppqb.bdpdqbp(String)');
    } catch (e) { console.log('[-] pbbppqb hook failed: ' + e); }

    try {
      var SM = Java.use('com.thingclips.sdk.network.ThingApiSignManager');
      SM.generateSignatureSdk.overload('java.util.Map').implementation = function (map) {
        var dump = {};
        try { var it = map.keySet().iterator(); while (it.hasNext()) { var k = it.next(); dump[k.toString()] = String(map.get(k)); } } catch (e) {}
        var out = this.generateSignatureSdk(map);
        console.log('\n[PARAMS] ' + JSON.stringify(dump));
        console.log('[PARAMS->sign] ' + JSON.stringify(out));
        return out;
      };
      console.log('[+] hooked generateSignatureSdk(Map)');
    } catch (e) { console.log('[-] generateSignatureSdk hook failed: ' + e); }

    try {
      var SNA = Java.use('com.thingclips.smart.security.jni.SecureNativeApi');
      SNA.doCommandNative.implementation = function (ctx, cmd, inb, in2, z) {
        var ret = this.doCommandNative(ctx, cmd, inb, in2, z);
        try {
          var S = Java.use('java.lang.String');
          var inStr = inb ? S.$new(inb) : null;
          var in2Str = in2 ? S.$new(in2) : null;
          if (cmd === 0) console.log('\n[NATIVE0] init appSecret(in)=' + JSON.stringify(inStr ? inStr.toString() : null) + ' appId(in2)=' + JSON.stringify(in2Str ? in2Str.toString() : null));
          else console.log('\n[NATIVE' + cmd + '] in=' + JSON.stringify(inStr ? inStr.toString() : null) + ' ret=' + JSON.stringify(String(ret)));
        } catch (e) {}
        return ret;
      };
      console.log('[+] hooked SecureNativeApi.doCommandNative');
    } catch (e) { console.log('[-] doCommandNative hook failed: ' + e); }

    // plaintext postData body for every request (input to the md5+swap)
    try {
      var SM2 = Java.use('com.thingclips.sdk.network.ThingApiSignManager');
      SM2.postDataMD5Hex.overload('java.lang.String').implementation = function (body) {
        console.log('\n[POSTDATA] ' + JSON.stringify(body));
        return this.postDataMD5Hex(body);
      };
      console.log('[+] hooked postDataMD5Hex(String)');
    } catch (e) { console.log('[-] postDataMD5Hex hook failed: ' + e); }

    // plaintext responses (and the token.get RSA pubkey) via native decrypt
    try {
      var SNA2 = Java.use('com.thingclips.smart.security.jni.SecureNativeApi');
      SNA2.decryptResponseData.overload('java.lang.String', 'java.lang.String').implementation = function (a, b) {
        var out = this.decryptResponseData(a, b);
        console.log('\n[DECRESP] in=' + JSON.stringify(a) + ' key=' + JSON.stringify(b));
        console.log('[DECRESP] out=' + JSON.stringify(out));
        return out;
      };
      console.log('[+] hooked decryptResponseData');
    } catch (e) { console.log('[-] decryptResponseData hook failed: ' + e); }

    // request-body encryption + session-key derivation
    try {
      var SNA3 = Java.use('com.thingclips.smart.security.jni.SecureNativeApi');
      var B64 = Java.use('android.util.Base64');
      SNA3.encryptPostData.overload('java.lang.String', '[B').implementation = function (apiName, body) {
        var out = this.encryptPostData(apiName, body);
        var plain = '<?>'; try { plain = Java.use('java.lang.String').$new(body); } catch (e) {}
        var enc = '<?>'; try { enc = B64.encodeToString(out, 2); } catch (e) {}
        console.log('\n[ENCPOST] api=' + apiName + ' plain=' + JSON.stringify(plain));
        console.log('[ENCPOST] enc(b64)=' + JSON.stringify(enc));
        return out;
      };
      console.log('[+] hooked encryptPostData');
      ['genKey'].forEach(function () {});
      SNA3.genKey.overload('java.lang.String', 'java.lang.String', 'java.lang.String').implementation = function (a, b, c) {
        var out = this.genKey(a, b, c);
        console.log('\n[GENKEY] a=' + JSON.stringify(a) + ' b=' + JSON.stringify(b) + ' c=' + JSON.stringify(c) + ' -> ' + JSON.stringify(out));
        return out;
      };
      console.log('[+] hooked genKey');
      SNA3.getEncryptoKey.overload('java.lang.String', 'java.lang.String').implementation = function (a, b) {
        var out = this.getEncryptoKey(a, b);
        var h = ''; try { for (var i = 0; i < out.length; i++) h += ('0' + (out[i] & 0xff).toString(16)).slice(-2); } catch (e) {}
        console.log('\n[ENCKEY] a=' + JSON.stringify(a) + ' b=' + JSON.stringify(b) + ' -> ' + h);
        return out;
      };
      console.log('[+] hooked getEncryptoKey');
      SNA3.computeDigest.overload('java.lang.String', 'java.lang.String').implementation = function (a, b) {
        var out = this.computeDigest(a, b);
        console.log('\n[DIGEST] a=' + JSON.stringify(a) + ' b=' + JSON.stringify(b) + ' -> ' + JSON.stringify(out));
        return out;
      };
      console.log('[+] hooked computeDigest');
    } catch (e) { console.log('[-] crypto hooks failed: ' + e); }

    try {
      var SS = Java.use('com.thingclips.smart.android.base.ThingSmartSdk');
      ['setAppkey', 'setAppSecret'].forEach(function (m) {
        try { SS[m].implementation = function (v) { console.log('[APPINFO] ' + m + '=' + v); return this[m](v); }; } catch (e) {}
      });
      console.log('[+] hooked ThingSmartSdk.setAppkey/setAppSecret');
    } catch (e) {}

    setTimeout(function () {
      Java.perform(function () {
        try {
          var N = Java.use('com.thingclips.smart.android.network.ThingSmartNetWork');
          console.log('\n[APPINFO] mAppId=' + N.mAppId.value + ' mAppSecret=' + N.mAppSecret.value + ' mD=' + N.mD.value);
        } catch (e) { console.log('[-] ThingSmartNetWork read failed: ' + e); }
      });
    }, 9000);

    rpc.exports = {
      sign: function (canonical) {
        var r = null;
        Java.perform(function () {
          var PB = Java.use('com.thingclips.sdk.network.pbbppqb');
          r = PB.bdpdqbp().bdpdqbp(canonical);
        });
        return r;
      }
    };
  });
}

console.log('[*] hook_sign_plus loaded');
installAntiDebug();
installJava();
// libthing_security.so may load slightly after start; try now and retry.
if (!installNative()) {
  var tries = 0;
  var timer = setInterval(function () {
    tries++;
    if (installNative() || tries > 40) clearInterval(timer);
  }, 500);
}
