'use strict';
/*
 * Device-list dumper for BeSMART (logged-in app). Run on the emulator with a logged-in
 * session (or after injecting a valid sid). Open the device/home screen in the app to
 * trigger the device-list call; this dumps the DECRYPTED response so we can read each
 * device's localKey / devId / productKey / ip — then control them via LocalTuya/tinytuya.
 *
 * Strategy (robust to obfuscation): hook javax.crypto.Cipher.doFinal and print any
 * AES-GCM plaintext that looks like device data (contains localKey/gwId/devId). This
 * catches the device list the moment the SDK decrypts it, regardless of which Tuya
 * class does the networking. Also hooks the native decrypt + getEncryptoKey as backup.
 */
function hx(b) { var s = ''; for (var i = 0; i < b.length; i++) s += ('0' + (b[i] & 0xff).toString(16)).slice(-2); return s; }
function ascii(b) { try { return Java.use('java.lang.String').$new(b); } catch (e) { return null; } }

Java.perform(function () {
  console.log('[*] hook_devices loaded — open the device screen in the app');
  var DEV_MARKERS = ['localKey', 'local_key', 'gwId', 'devId', 'productKey', 'productId', 'uuid'];

  function looksLikeDevice(s) { return s && DEV_MARKERS.some(function (m) { return s.indexOf(m) >= 0; }); }

  try {
    var Cipher = Java.use('javax.crypto.Cipher');
    function logOut(self, out, which) {
      try {
        var alg = self.getAlgorithm() || '';
        if (alg.indexOf('AES') < 0) return;
        var s = ascii(out);
        if (looksLikeDevice(s)) {
          console.log('\n[DEVICES:' + which + '] alg=' + alg);
          console.log(s);
        }
      } catch (e) {}
    }
    Cipher.doFinal.overloads.forEach(function (ov) {
      try {
        ov.implementation = function () {
          var out = ov.apply(this, arguments);
          try { if (out && out.length !== undefined) logOut(this, out, 'doFinal' + arguments.length); } catch (e) {}
          return out;
        };
      } catch (e) {}
    });
    console.log('[+] hooked Cipher.doFinal (device-plaintext filter)');
  } catch (e) { console.log('[-] Cipher: ' + e); }

  // backup: native response decrypt (if this build uses it)
  try {
    var SNA = Java.use('com.thingclips.smart.security.jni.SecureNativeApi');
    SNA.decryptResponseData.overload('java.lang.String', 'java.lang.String').implementation = function (a, b) {
      var out = this.decryptResponseData(a, b);
      try { if (looksLikeDevice(String(out))) console.log('\n[DEVICES:native]\n' + out); } catch (e) {}
      return out;
    };
    console.log('[+] hooked decryptResponseData');
  } catch (e) {}

  // backup: dump DeviceBean getters if the SDK deserializes to objects
  ['com.thingclips.smart.sdk.bean.DeviceBean', 'com.thingclips.smart.android.device.bean.DeviceBean'].forEach(function (cn) {
    try {
      var DB = Java.use(cn);
      ['getDevId', 'getLocalKey', 'getProductId', 'getIp', 'getName'].forEach(function (g) {
        if (DB[g]) {
          DB[g].implementation = function () {
            var v = this[g]();
            // only log localKey presence once per device via devId
            if (g === 'getLocalKey') console.log('[DEVICEBEAN] localKey=' + v);
            return v;
          };
        }
      });
      console.log('[+] hooked ' + cn);
    } catch (e) {}
  });
});
