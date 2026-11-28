'use strict';
Java.perform(function () {
  console.log('[*] hook_crypto loaded');
  function hex(b) { var s = ''; for (var i = 0; i < b.length; i++) s += ('0' + (b[i] & 0xff).toString(16)).slice(-2); return s; }
  function ascii(b) { try { return Java.use('java.lang.String').$new(b); } catch (e) { return '<bin>'; } }

  // AES/HMAC key material
  try {
    var SKS = Java.use('javax.crypto.spec.SecretKeySpec');
    SKS.$init.overload('[B', 'java.lang.String').implementation = function (k, alg) {
      try { console.log('\n[KEYSPEC] alg=' + alg + ' len=' + k.length + ' hex=' + hex(k) + ' ascii=' + JSON.stringify(ascii(k))); } catch (e) {}
      return this.$init(k, alg);
    };
    console.log('[+] hooked SecretKeySpec');
  } catch (e) { console.log('[-] SKS: ' + e); }

  // IvParameterSpec
  try {
    var IV = Java.use('javax.crypto.spec.IvParameterSpec');
    IV.$init.overload('[B').implementation = function (iv) {
      try { console.log('[IVSPEC] len=' + iv.length + ' hex=' + hex(iv)); } catch (e) {}
      return this.$init(iv);
    };
  } catch (e) {}

  // Cipher operations (capture plaintext<->ciphertext, algorithm, IV)
  try {
    var Cipher = Java.use('javax.crypto.Cipher');
    function logC(self, inp, out, which) {
      try {
        var alg = self.getAlgorithm(); var iv = self.getIV();
        var inA = ascii(inp);
        var mark = (inA && (inA.indexOf('username') >= 0 || inA.indexOf('countryCode') >= 0 || inA.indexOf('passwd') >= 0 || inA.indexOf('{') === 0)) ? '  <<< LOGIN BODY?' : '';
        console.log('\n[CIPHER:' + which + '] alg=' + alg + ' iv=' + (iv ? hex(iv) : 'null') + mark);
        console.log('[CIPHER] inLen=' + inp.length + ' in=' + JSON.stringify(inA));
        console.log('[CIPHER] inHex=' + hex(inp));
        console.log('[CIPHER] outLen=' + out.length + ' outHex=' + hex(out) + ' outAscii=' + JSON.stringify(ascii(out)));
      } catch (e) { console.log('[CIPHER] log err ' + e); }
    }
    // Track the last update() input per Cipher instance so no-arg doFinal() is visible.
    var lastUpdate = {};
    Cipher.update.overloads.forEach(function (ov) {
      try {
        ov.implementation = function () {
          var out = ov.apply(this, arguments);
          try { if (arguments.length && arguments[0]) lastUpdate[this.hashCode()] = arguments[0]; } catch (e) {}
          return out;
        };
      } catch (e) {}
    });
    Cipher.doFinal.overloads.forEach(function (ov) {
      try {
        ov.implementation = function () {
          var out = ov.apply(this, arguments);
          try {
            var inp = (arguments.length && arguments[0] && arguments[0].length !== undefined) ? arguments[0] : (lastUpdate[this.hashCode()] || null);
            var alg = this.getAlgorithm() || '';
            if (alg.indexOf('RSA') >= 0 || alg.indexOf('GCM') >= 0 || alg.indexOf('CBC') >= 0) {
              logC(this, inp || [], out || [], 'ov' + arguments.length + ':' + alg);
            }
          } catch (e) {}
          return out;
        };
      } catch (e) {}
    });
    console.log('[+] hooked Cipher.doFinal (all overloads) + update');
  } catch (e) { console.log('[-] Cipher: ' + e); }

  // the native key-derivation we already know fires
  try {
    var SNA = Java.use('com.thingclips.smart.security.jni.SecureNativeApi');
    SNA.getEncryptoKey.overload('java.lang.String', 'java.lang.String').implementation = function (a, b) {
      var out = this.getEncryptoKey(a, b);
      try { console.log('\n[ENCKEY] a=' + JSON.stringify(a) + ' b=' + JSON.stringify(b) + ' -> hex=' + hex(out) + ' ascii=' + JSON.stringify(ascii(out))); } catch (e) {}
      return out;
    };
    // log ALL native commands to spot an encrypt cmd
    SNA.doCommandNative.implementation = function (ctx, cmd, inb, in2, z) {
      var ret = this.doCommandNative(ctx, cmd, inb, in2, z);
      try {
        if (cmd !== 1) {
          var inStr = inb ? Java.use('java.lang.String').$new(inb) : null;
          console.log('\n[CMD' + cmd + '] inLen=' + (inb ? inb.length : 0) + ' in=' + JSON.stringify(inStr ? inStr.toString() : null) + ' retType=' + (ret ? ret.$className : 'null'));
        }
      } catch (e) {}
      return ret;
    };
    console.log('[+] hooked getEncryptoKey + doCommandNative(all)');
  } catch (e) { console.log('[-] SNA: ' + e); }

  // the canonical (carries requestId + postData hash) to correlate
  try {
    var PB = Java.use('com.thingclips.sdk.network.pbbppqb');
    PB.bdpdqbp.overload('java.lang.String').implementation = function (canonical) {
      var out = this.bdpdqbp(canonical);
      if (canonical && canonical.indexOf('token.get') >= 0 || canonical.indexOf('password.login') >= 0) {
        console.log('\n[SIGN] canonical=' + JSON.stringify(canonical));
      }
      return out;
    };
    console.log('[+] hooked pbbppqb.bdpdqbp');
  } catch (e) { console.log('[-] pbbppqb: ' + e); }
});
