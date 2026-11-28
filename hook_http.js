'use strict';
Java.perform(function () {
  console.log('[*] hook_http loaded');
  var Buffer = null;
  try { Buffer = Java.use('okio.Buffer'); } catch (e) { console.log('[-] okio.Buffer: ' + e); }

  function dumpRequest(req, tag) {
    try {
      var url = req.url().toString();
      if (url.indexOf('api.json') < 0 && url.indexOf('tuya') < 0 && url.indexOf('a1.') < 0) return;
      var method = req.method();
      var headers = req.headers().toString();
      var body = '';
      try {
        var rb = req.body();
        if (rb && Buffer) { var b = Buffer.$new(); rb.writeTo(b); body = b.readUtf8(); }
      } catch (e) { body = '<body err ' + e + '>'; }
      console.log('\n[HTTPREQ:' + tag + '] ' + method + ' ' + url);
      console.log('[HTTPHDR]\n' + headers);
      console.log('[HTTPBODY] ' + body);
    } catch (e) { console.log('[HTTP] dump err ' + e); }
  }

  try {
    var Client = Java.use('okhttp3.OkHttpClient');
    Client.newCall.overload('okhttp3.Request').implementation = function (req) {
      dumpRequest(req, 'newCall');
      return this.newCall(req);
    };
    console.log('[+] hooked okhttp3.OkHttpClient.newCall');
  } catch (e) { console.log('[-] newCall hook failed: ' + e); }

  // response bodies (to see if plaintext or encrypted)
  try {
    var RealCall = Java.use('okhttp3.RealCall');
    RealCall.execute.implementation = function () {
      var resp = this.execute();
      try {
        var url = this.request().url().toString();
        if (url.indexOf('api.json') >= 0 || url.indexOf('a1.') >= 0) {
          var peek = resp.peekBody(1048576);
          console.log('\n[HTTPRESP] ' + resp.code() + ' ' + url);
          console.log('[HTTPRESPBODY] ' + peek.string());
        }
      } catch (e) { console.log('[HTTPRESP] err ' + e); }
      return resp;
    };
    console.log('[+] hooked okhttp3.RealCall.execute');
  } catch (e) { console.log('[-] RealCall.execute hook failed: ' + e); }
});
