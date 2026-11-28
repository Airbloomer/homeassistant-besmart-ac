'use strict';
var MOD = 'libthing_security_algorithm.so';
function hx(p, n) { if (n <= 0) return ''; var b = new Uint8Array(p.readByteArray(n)); var s = ''; for (var i = 0; i < b.length; i++) s += ('0' + b[i].toString(16)).slice(-2); return s; }

function install() {
  var m = Process.findModuleByName(MOD);
  if (!m) return false;
  try {
    var ulen = new NativeFunction(Module.getExportByName(MOD, 'mp_int_unsigned_len'), 'int', ['pointer']);
    var tou = new NativeFunction(Module.getExportByName(MOD, 'mp_int_to_unsigned'), 'int', ['pointer', 'pointer', 'int']);
    function dumpBase(base, mod, expStr) {
      var lb = ulen(base); var bb = Memory.alloc(lb < 1 ? 1 : lb); tou(base, bb, lb);
      var lm = ulen(mod); var bm = Memory.alloc(lm < 1 ? 1 : lm); tou(mod, bm, lm);
      console.log('\n[RSA] exp=' + expStr + ' modBytes=' + lm);
      console.log('[RSA] paddedBase=' + hx(bb, lb));
    }
    // full mp_int exponent variant
    Interceptor.attach(Module.getExportByName(MOD, 'mp_int_exptmod'), {
      onEnter: function (a) {
        try {
          var le = ulen(a[1]); var be = Memory.alloc(le < 1 ? 1 : le); tou(a[1], be, le);
          var ehex = hx(be, le);
          if (ehex.indexOf('10001') >= 0) dumpBase(a[0], a[2], ehex);
        } catch (e) {}
      }
    });
    // integer-exponent variant: mp_int_exptmod_evalue(a, value, m, c)
    ['mp_int_exptmod_evalue', 'mp_int_exptmod_bvalue'].forEach(function (fn) {
      try {
        Interceptor.attach(Module.getExportByName(MOD, fn), {
          onEnter: function (a) {
            try {
              var e = a[1].toInt32();
              console.log('[RSA?] ' + fn + ' exp=' + e);
              if (e === 65537 || e === 3 || e === 17) dumpBase(a[0], a[2], String(e));
            } catch (ex) {}
          }
        });
        console.log('[+] hooked ' + fn);
      } catch (ex) { console.log('[-] ' + fn + ': ' + ex); }
    });
    console.log('[+] hooked exptmod family @ ' + MOD);
    return true;
  } catch (e) { console.log('[-] rsa hook failed: ' + e); return false; }
}
console.log('[*] rsa native hook loaded');
if (!install()) { var n = 0; var t = setInterval(function () { n++; if (install() || n > 60) clearInterval(t); }, 500); }
