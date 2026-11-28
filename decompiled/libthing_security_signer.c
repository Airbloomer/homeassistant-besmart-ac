openjdk version "25.0.5.1" 2026-11-17 LTS  
OpenJDK Runtime Environment Temurin-25.0.5.1+2 (build 25.0.5.1+2-LTS)  
OpenJDK 64-Bit Server VM Temurin-25.0.5.1+2 (build 25.0.5.1+2-LTS, mixed mode)  
INFO Using log config file: jar:file:/tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Framework/Generic/lib/Generic.jar\!/generic.log4j.xml (LoggingInitialization)   
INFO Using log file: /home/tac/.config/ghidra/ghidra_12.2_PUBLIC/application.log (LoggingInitialization)   
INFO Loading user preferences: /home/tac/.config/ghidra/ghidra_12.2_PUBLIC/preferences (Preferences)   
INFO Searching for classes... (ClassSearcher)   
INFO Class search complete (1000 ms) (ClassSearcher)   
INFO Initializing SSL Context (DefaultSSLContextInitializer)   
INFO Initializing Random Number Generator... (SecureRandomFactory)   
INFO Random Number Generator initialization complete: NativePRNGNonBlocking (SecureRandomFactory)   
INFO Loaded 120 trusted CA certificate(s) from /etc/ssl/certs/ca-certificates.crt (UnixSystemTrustKeyStoreUtil)   
INFO Loaded 120 trusted CA certificates from the OS trust store. (DefaultTrustManagerFactory)   
INFO Loaded 117 trusted CA certificates from the Java default trust store. (DefaultTrustManagerFactory)   
INFO Starting cache cleanup: /var/tmp/tac-ghidra/fscache2 (FileCacheMaintenanceDaemon)   
INFO Finished cache cleanup, estimated storage used: 0 (FileCacheMaintenanceDaemon)   
INFO Headless startup complete (1840 ms) (AnalyzeHeadless)   
INFO Class searcher loaded 60 extension points (19 false positives) (ClassSearcher)   
INFO HEADLESS Script Paths:  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/MicrosoftCodeAnalyzer/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Debug/Debugger-rmi-trace/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/Swift/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Processors/JVM/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/Base/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/SystemEmulation/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/BSim/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/BytePatterns/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/FileFormats/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Processors/8051/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/GnuDemangler/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/DecompilerDependent/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/VersionTracking/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/WildcardAssembler/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Processors/DATA/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/Decompiler/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/PDB/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/PyGhidra/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Debug/Debugger/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Features/FunctionID/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Processors/PIC/ghidra_scripts  
 /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghidra_12.2_PUBLIC/Ghidra/Processors/Atmel/ghidra_scripts (HeadlessAnalyzer)   
INFO HEADLESS: execution starts (HeadlessAnalyzer)   
INFO Creating temporary project: /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghproj/besmart (HeadlessAnalyzer)   
INFO Creating project: /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghproj/besmart (DefaultProject)   
INFO REPORT: Processing input files: (HeadlessAnalyzer)   
INFO project: /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/ghproj/besmart (HeadlessAnalyzer)   
INFO IMPORTING: file:///tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/native/lib/arm64-v8a/libthing_security.so (HeadlessAnalyzer)   
INFO Using Loader: Executable and Linking Format (ELF) (ProgramLoader)   
INFO Using Language/Compiler: AARCH64:LE:64:v8A:default (ProgramLoader)   
INFO Using Library Search Path: [., /bin, /lib, /lib64, /lib/x86_64-linux-gnu, /lib/aarch64-linux-gnu, /usr/bin, /usr/lib, /usr/X11R6/bin, /usr/X11R6/lib, /usr/java/packages/lib, /usr/lib64] (ProgramLoader)   
WARN EXTERNAL Data ELF Relocation with offset: at 00132f70 (External Location = _ZTVN10__cxxabiv120__si_class_type_infoE+0x10) (ElfRelocationHandler)   
INFO Additional info:  
Loading file:///tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/native/lib/arm64-v8a/libthing_security.so?MD5=a61ec0ba6a49b7d5c885bba94a6cabef...  
Setting block .data.rel.ro to read-only  
Setting block .fini_array to read-only  
Setting block .init_array to read-only  
Setting block .dynamic to read-only  
\------------------------------------------------  
  
Linking the External Programs of 'libthing_security.so' to imported libraries...  
 [libandroid.so] -> not found in project  
 [liblog.so] -> not found in project  
 [libthing_security_algorithm.so] -> not found in project  
 [libm.so] -> not found in project  
 [libc++_shared.so] -> not found in project  
 [libdl.so] -> not found in project  
 [libc.so] -> not found in project  
\------------------------------------------------  
  
Resolving External Symbols of [/libthing_security.so] - 91 unresolved symbols, no external libraries configured - skipping  
 (ProgramLoader)   
INFO IMPORTING: Loaded 0 additional files (HeadlessAnalyzer)   
INFO ANALYZING all memory and code: file:///tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/native/lib/arm64-v8a/libthing_security.so (HeadlessAnalyzer)   
INFO DWARF external debug information found: [BuildIdDebugInfo [buildId=[68, 78, -53, 79, 71, 58, 87, 93, -64, -44, 92, 68, -52, 35, 106, -104, 10, 105, -75, -114], objectType=DEBUGINFO, ]] (ExternalDebugFileSectionProvider)   
INFO Unable to find DWARF information, skipping DWARF analysis (DWARFAnalyzer)   
WARN Decompiling 0011d104: Unable to read bytes at ram:0013b350 (DecompileCallback)   
WARN Decompiling 0011ce58: Unable to read bytes at ram:0013b388 (DecompileCallback)   
WARN Decompiling 0011ce58: Unable to read bytes at ram:0013b390 (DecompileCallback)   
INFO Packed database cache: /var/tmp/tac-ghidra/packed-db-cache (PackedDatabaseCache)   
INFO Applied data type archive: generic_clib_64 (ApplyDataArchiveAnalyzer)   
WARN Unable to fully apply external demangled Address Table at 0013c1a8: std::bad_array_new_length::typeinfo (DemangledAddressTable)   
WARN Unable to fully apply external demangled Address Table at 0013c1c0: std::length_error::typeinfo (DemangledAddressTable)   
WARN Unable to fully apply external demangled Address Table at 0013c1e0: std::length_error::vtable (DemangledAddressTable)   
WARN Unable to fully apply external demangled Address Table at 0013c1f0: std::out_of_range::typeinfo (DemangledAddressTable)   
WARN Unable to fully apply external demangled Address Table at 0013c200: std::out_of_range::vtable (DemangledAddressTable)   
WARN Unable to fully apply external demangled Address Table at 0013c270: __cxxabiv1::__si_class_type_info::vtable (DemangledAddressTable)   
WARN Unable to fully apply external demangled Address Table at 0013c278: std::__ndk1::__shared_weak_count::typeinfo (DemangledAddressTable)   
INFO -----------------------------------------------------  
 AARCH64 ELF PLT Thunks 0.130 secs  
 ASCII Strings 0.251 secs  
 Apply Data Archives 0.457 secs  
 Basic Constant Reference Analyzer 0.996 secs  
 Call Convention ID 0.007 secs  
 Call-Fixup Installer 0.006 secs  
 Create Address Tables 0.045 secs  
 Create Address Tables - One Time 0.028 secs  
 Create Function 0.053 secs  
 DWARF 0.008 secs  
 Data Reference 0.072 secs  
 Decompiler Switch Analysis 2.188 secs  
 Demangler GNU 0.112 secs  
 Disassemble 0.147 secs  
 Disassemble Entry Points 0.509 secs  
 Embedded Media 0.005 secs  
 External Entry References 0.002 secs  
 Function ID 0.013 secs  
 Function Start Search 0.050 secs  
 Function Start Search After Code 0.029 secs  
 Function Start Search After Data 0.018 secs  
 Function Start Search delayed - One Time 0.016 secs  
 GCC Exception Handlers 0.694 secs  
 Non-Returning Functions - Discovered 0.034 secs  
 Non-Returning Functions - Known 0.003 secs  
 Reference 0.118 secs  
 Shared Return Calls 0.068 secs  
 Source Language Support 0.003 secs  
 Stack 0.764 secs  
 Subroutine References 0.038 secs  
 Subroutine References - One Time 0.000 secs  
 Variadic Function Signature Override 4.482 secs  
\-----------------------------------------------------  
 Total Time 11 secs  
\-----------------------------------------------------  
 (AutoAnalysisManager)   
INFO REPORT: Analysis succeeded for file: file:///tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/native/lib/arm64-v8a/libthing_security.so (HeadlessAnalyzer)   
INFO REPORT: Execute script: DecompileTargets.java '13ed8' '16408' '15ad0' '15720' '171f4' '17208' '1775c' '179f8' '16ae4' '16528' '172b0' (HeadlessAnalyzer)   
INFO SCRIPT: /tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/tools/DecompileTargets.java (HeadlessAnalyzer)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x13ed8 ghidra 00113ed8 ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */  
  
undefined8  
FUN_00113ed8(long *param_1,undefined8 param_2,undefined8 param_3,int param_4,undefined8 param_5,  
 undefined8 param_6,char param_7)  
  
{  
 ulong uVar1;  
 bool bVar2;  
 long *plVar3;  
 undefined *puVar4;  
 undefined1 *puVar5;  
 byte bVar6;  
 byte bVar7;  
 long lVar8;  
 ulong uVar9;  
 int iVar10;  
 uint uVar11;  
 ulong uVar12;  
 long *plVar13;  
 long lVar14;  
 void *pvVar15;  
 void *pvVar16;  
 void *__dest;  
 size_t sVar17;  
 void *pvVar18;  
 byte *pbVar19;  
 undefined8 uVar20;  
 int iVar21;  
 undefined8 uVar22;  
 ulong *puVar23;  
 ulong *puVar24;  
 char *pcVar25;  
 long lVar26;  
 ulong *puVar27;  
 int iVar28;  
 ulong local_1c0;  
 ulong uStack_1b8;  
 void *local_1b0;  
 ulong local_1a0;  
 ulong uStack_198;  
 void *local_190;  
 ulong local_180;  
 ulong uStack_178;  
 undefined *local_170;  
 ulong *local_160;  
 ulong *puStack_158;  
 ulong *local_150;  
 ulong *local_140;  
 ulong *puStack_138;  
 ulong *local_130;  
 long *local_128;  
 long *local_120;  
 void *local_118;  
 ulong *local_110;  
 ulong *puStack_108;  
 ulong *local_100;  
 int local_f4;  
 ulong local_f0;  
 ulong uStack_e8;  
 undefined *local_e0;  
 undefined8 uStack_d8;  
 undefined8 local_d0;  
 undefined8 uStack_c8;  
 undefined8 uStack_c0;  
 undefined8 uStack_b8;  
 ulong local_b0;  
 ulong uStack_a8;  
 void *local_a0;  
 undefined6 local_88;  
 undefined2 uStack_82;  
 undefined6 uStack_80;  
 long local_78;  
   
lVar8 = tpidr_el0;  
 local_78 = *(long *)(lVar8 + 0x28);  
 uVar12 = FUN_00129de0(1,&DAT_001390b8);  
 if ((uVar12 & 1) == 0) {  
 local_110 = (ulong *)0x0;  
 puStack_108 = (ulong *)0x0;  
 local_100 = (ulong *)0x0;  
 /* try { // try from 00113f3c to 00113f43 has its CatchHandler @ 00115180 */  
 plVar13 = operator_new(0xa0);  
 plVar3 = plVar13 + 3;  
 plVar13[1] = 0;  
 plVar13[2] = 0;  
 *plVar13 = (long)&PTR_LAB_00132f48;  
 /* try { // try from 00113f68 to 00113f77 has its CatchHandler @ 0011516c */  
 FUN_001199ac(plVar3,param_1,param_3,param_7 \!= '\\0');  
 local_f0 = 0;  
 uStack_e8 = 0;  
 local_e0 = (undefined *)0x0;  
 /* try { // try from 00113f84 to 00113f8f has its CatchHandler @ 00115188 */  
 local_128 = plVar3;  
 local_120 = plVar13;  
 iVar10 = FUN_0011a030(plVar3,&local_f0);  
 if (iVar10 == 0) {  
 uVar12 = local_f0 >> 1 & 0x7f;  
 if ((local_f0 & 1) \!= 0) {  
 uVar12 = uStack_e8;  
 }  
 if (uVar12 == 0) {  
 lVar26 = 0;  
 iVar21 = -5;  
 }  
 else {  
 puVar4 = (undefined *)((ulong)&local_f0 | 1);  
 if ((local_f0 & 1) \!= 0) {  
 puVar4 = local_e0;  
 }  
 /* try { // try from 0011410c to 0011410f has its CatchHandler @ 00115188 */  
 lVar26 = FUN_001126d8(puVar4);  
 if (lVar26 == 0) {  
 iVar21 = -1;  
 }  
 else {  
 /* try { // try from 00114118 to 0011412b has its CatchHandler @ 00115018 */  
 FUN_00112760(lVar26,"securityOpen");  
 iVar10 = FUN_00112814();  
 iVar21 = 1;  
 if (iVar10 == 0) {  
 iVar21 = 2;  
 }  
 else {  
 /* try { // try from 0011413c to 0011414b has its CatchHandler @ 00114f50 */  
 uVar20 = FUN_00112760(lVar26,&DAT_00108f3e);  
 /* try { // try from 0011414c to 00114153 has its CatchHandler @ 00114f4c */  
 iVar10 = FUN_00112714();  
 if (iVar10 < 1) {  
 iVar21 = 1;  
 }  
 else {  
 iVar28 = 0;  
 do {  
 /* try { // try from 00114180 to 0011418b has its CatchHandler @ 00115164 */  
 FUN_00112730(uVar20,iVar28);  
 /* try { // try from 0011418c to 0011418f has its CatchHandler @ 00115168 */  
 pcVar25 = (char *)FUN_00111fc0();  
 if (pcVar25 == (char *)0x0) break;  
 sVar17 = strlen(pcVar25);  
 if (0xffffffffffffffef < sVar17) goto LAB_00114e58;  
 if (sVar17 < 0x17) {  
 local_b0 = CONCAT71(local_b0._1_7_,(char)((int)sVar17 << 1));  
 pvVar15 = (void *)((ulong)&local_b0 | 1);  
 if (sVar17 \!= 0) goto LAB_00114220;  
 }  
 else {  
 uVar12 = (sVar17 | 0xf) + 1;  
 /* try { // try from 001141ec to 001141f3 has its CatchHandler @ 001150bc */  
 pvVar15 = operator_new(uVar12);  
 local_b0 = uVar12 | 1;  
 uStack_a8 = sVar17;  
 local_a0 = pvVar15;  
LAB_00114220:  
 memmove(pvVar15,pcVar25,sVar17);  
 }  
 puVar23 = puStack_108;  
 *(undefined1 *)((long)pvVar15 + sVar17) = 0;  
 if (puStack_108 < local_100) {  
 if ((local_b0 & 1) == 0) {  
 puVar23 = puStack_108 + 3;  
 puStack_108[2] = (ulong)local_a0;  
 puStack_108[1] = uStack_a8;  
 *puStack_108 = local_b0;  
 }  
 else {  
 /* try { // try from 0011427c to 00114283 has its CatchHandler @ 00114fd0 */  
 FUN_001172b0(puStack_108,local_a0,uStack_a8);  
 puVar23 = puVar23 + 3;  
 }  
 }  
 else {  
 /* try { // try from 00114264 to 0011426f has its CatchHandler @ 001150c0 */  
 puVar23 = (ulong *)FUN_00116c58(&local_110,&local_b0);  
 }  
 puStack_108 = puVar23;  
 if ((local_b0 & 1) \!= 0) {  
 operator_delete(local_a0);  
 }  
 iVar28 = iVar28 + 1;  
 } while (iVar10 \!= iVar28);  
 }  
 }  
 }  
 }  
 }  
 else {  
 lVar26 = 0;  
 iVar21 = 2;  
 if (iVar10 \!= -2) {  
 iVar21 = iVar10;  
 }  
 }  
 if ((local_f0 & 1) \!= 0) {  
 operator_delete(local_e0);  
 }  
 plVar3 = local_120;  
 if ((local_120 \!= (long *)0x0) &&  
 (lVar14 = FUN_0012a4d0(0xffffffffffffffff,local_120 + 1), lVar14 == 0)) {  
 (**(code **)(*plVar3 + 0x10))(plVar3);  
 std::__ndk1::__shared_weak_count::__release_weak();  
 }  
 if (lVar26 \!= 0) {  
 /* try { // try from 00113fd0 to 00113fd7 has its CatchHandler @ 00115118 */  
 FUN_00111fe0(lVar26);  
 }  
 if (iVar21 == 2) {  
 bVar2 = true;  
 }  
 else {  
 /* try { // try from 00113fe8 to 00113ff7 has its CatchHandler @ 00115108 */  
 FUN_00116528(&local_f0,param_1,param_3);  
 uVar12 = local_f0 >> 1 & 0x7f;  
 if ((local_f0 & 1) \!= 0) {  
 uVar12 = uStack_e8;  
 }  
 if (uVar12 \!= 0) {  
 std::__ndk1::basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 ::operator=((basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 *)&DAT_00139088,(basic_string *)&local_f0);  
 }  
 puVar23 = puStack_108;  
 if (local_110 == puStack_108) {  
 bVar2 = false;  
 }  
 else {  
 puVar24 = local_110;  
 do {  
 puVar27 = puVar24 + 3;  
 if ((*puVar24 & 1) == 0) {  
 local_a0 = (void *)puVar24[2];  
 uStack_a8 = puVar24[1];  
 local_b0 = *puVar24;  
 }  
 else {  
 /* try { // try from 0011407c to 00114083 has its CatchHandler @ 001151a8 */  
 FUN_001172b0(&local_b0,puVar24[2],puVar24[1]);  
 }  
 pvVar16 = local_a0;  
 uVar1 = local_b0;  
 uVar12 = local_b0 >> 1 & 0x7f;  
 pvVar15 = (void *)((ulong)&local_b0 | 1);  
 if ((local_b0 & 1) \!= 0) {  
 uVar12 = uStack_a8;  
 pvVar15 = local_a0;  
 }  
 puVar4 = (undefined *)((ulong)&local_f0 | 1);  
 uVar9 = local_f0 >> 1 & 0x7f;  
 if ((local_f0 & 1) \!= 0) {  
 puVar4 = local_e0;  
 uVar9 = uStack_e8;  
 }  
 sVar17 = uVar12;  
 if (uVar9 <= uVar12) {  
 sVar17 = uVar9;  
 }  
 iVar10 = memcmp(puVar4,pvVar15,sVar17);  
 bVar2 = uVar12 == uVar9 && iVar10 == 0;  
 if ((uVar1 & 1) \!= 0) {  
 operator_delete(pvVar16);  
 }  
 puVar24 = puVar27;  
 } while (puVar27 \!= puVar23 && (uVar12 \!= uVar9 || iVar10 \!= 0));  
 }  
 if ((local_f0 & 1) \!= 0) {  
 operator_delete(local_e0);  
 }  
 }  
 puVar23 = local_110;  
 if (local_110 \!= (ulong *)0x0) {  
 if (puStack_108 \!= local_110) {  
 puVar24 = puStack_108;  
 do {  
 puVar27 = puVar24 + -3;  
 if ((*puVar27 & 1) \!= 0) {  
 operator_delete((void *)puVar24[-1]);  
 }  
 puVar24 = puVar27;  
 } while (puVar27 \!= puVar23);  
 }  
 puStack_108 = puVar23;  
 operator_delete(local_110);  
 }  
 if (iVar21 == 1) {  
 if (\!bVar2) goto LAB_00114344;  
 }  
 else {  
 if (-1 < iVar21) goto LAB_00114428;  
LAB_00114344:  
 lVar26 = (**(code **)(*param_1 + 0x30))  
 (param_1,"com/thingclips/smart/security/jni/JNICLibrary");  
 if ((lVar26 \!= 0) &&  
 (lVar14 = (**(code **)(*param_1 + 0x388))(param_1,lVar26,"checkStatus",&DAT_00108c97),  
 lVar14 \!= 0)) {  
 FUN_00116f70(param_1,lVar26,lVar14,0xffffffff);  
 }  
 pthread_create((pthread_t *)&DAT_001390c0,(pthread_attr_t *)0x0,FUN_00113d34,(void *)0x0);  
 }  
 bVar2 = (bool)(bVar2 ^ 1);  
 if (iVar21 \!= 1) {  
 bVar2 = true;  
 }  
 if (((\!bVar2) &&  
 (lVar26 = (**(code **)(*param_1 + 0x30))  
 (param_1,"com/thingclips/smart/security/jni/JNICLibrary"), lVar26 \!= 0))  
 && (lVar14 = (**(code **)(*param_1 + 0x388))(param_1,lVar26,"checkStatus",&DAT_00108c97),  
 lVar14 \!= 0)) {  
 FUN_00116f70(param_1,lVar26,lVar14,0);  
 }  
 }  
LAB_00114428:  
 if (param_4 == 2) {  
 local_f0 = 0;  
 uStack_e8 = 0;  
 local_e0 = (undefined *)0x0;  
 /* try { // try from 00114510 to 00114523 has its CatchHandler @ 00115110 */  
 pvVar15 = (void *)(**(code **)(*param_1 + 0x5c0))(param_1,param_5,0);  
 if (pvVar15 == (void *)0x0) goto LAB_00114dfc;  
 /* try { // try from 00114534 to 0011453f has its CatchHandler @ 00115078 */  
 uVar11 = (**(code **)(*param_1 + 0x558))(param_1,param_5);  
 if (0xffffffef < uVar11) {  
LAB_00114e90:  
 if (*(long *)(lVar8 + 0x28) \!= local_78) goto LAB_001151f4;  
 /* try { // try from 00114ea4 to 00114eab has its CatchHandler @ 001150f4 */  
 FUN_001171f4(&local_b0);  
LAB_00114eac:  
 if (*(long *)(lVar8 + 0x28) \!= local_78) goto LAB_001151f4;  
 FUN_00117208(&DAT_00139040);  
LAB_00114ecc:  
 if (*(long *)(lVar8 + 0x28) \!= local_78) goto LAB_001151f4;  
 /* try { // try from 00114ee0 to 00114ee7 has its CatchHandler @ 00114f6c */  
 FUN_001171f4(&local_140);  
LAB_00114ee8:  
 if (*(long *)(lVar8 + 0x28) == local_78) {  
 uVar20 = FUN_00117208(&DAT_00139040);  
 /* catch() { ... } // from try @ 00114b38 with catch @ 00114fe8  
 catch() { ... } // from try @ 00114d54 with catch @ 00114fe8 */  
 /* catch() { ... } // from try @ 00114b50 with catch @ 00114f08 */  
 if (((ulong)local_128 & 1) \!= 0) {  
 operator_delete(local_118);  
 }  
 if (((ulong)local_110 & 1) \!= 0) {  
 operator_delete(local_100);  
 }  
 if (*(long *)(lVar8 + 0x28) == local_78) {  
 /* WARNING: Subroutine does not return */  
 FUN_0012a634(uVar20);  
 }  
 }  
 goto LAB_001151f4;  
 }  
 uVar12 = (ulong)(int)uVar11;  
 if (uVar11 < 0x17) {  
 pvVar16 = (void *)((ulong)&local_b0 | 1);  
 local_b0 = CONCAT71(local_b0._1_7_,(char)(uVar11 << 1));  
 if (uVar11 \!= 0) goto LAB_0011480c;  
 }  
 else {  
 uVar1 = (uVar12 | 0xf) + 1;  
 /* try { // try from 001147f4 to 001147fb has its CatchHandler @ 001150f4 */  
 pvVar16 = operator_new(uVar1);  
 local_b0 = uVar1 | 1;  
 uStack_a8 = uVar12;  
 local_a0 = pvVar16;  
LAB_0011480c:  
 memmove(pvVar16,pvVar15,uVar12);  
 }  
 uVar1 = local_b0;  
 *(undefined1 *)((long)pvVar16 + uVar12) = 0;  
 if ((local_b0 & 1) == 0) {  
 uStack_1b8 = uStack_a8;  
 local_1c0 = local_b0;  
 local_1b0 = local_a0;  
 }  
 else {  
 /* try { // try from 00114844 to 0011484b has its CatchHandler @ 00114fbc */  
 FUN_001172b0(&local_1c0,local_a0,uStack_a8);  
 }  
 /* try { // try from 00114850 to 0011485b has its CatchHandler @ 00115038 */  
 FUN_00113474(&local_1c0,&local_f0);  
 if ((local_1c0 & 1) \!= 0) {  
 operator_delete(local_1b0);  
 }  
 puVar4 = (undefined *)((ulong)&local_f0 | 1);  
 if ((local_f0 & 1) \!= 0) {  
 puVar4 = local_e0;  
 }  
 /* try { // try from 0011488c to 00114893 has its CatchHandler @ 0011501c */  
 uVar20 = (**(code **)(*param_1 + 0x538))(param_1,puVar4);  
 if ((uVar1 & 1) \!= 0) {  
 operator_delete(local_a0);  
 }  
 if ((local_f0 & 1) \!= 0) {  
 operator_delete(local_e0);  
 }  
 }  
 else if (param_4 == 1) {  
 pvVar15 = (void *)(**(code **)(*param_1 + 0x5c0))(param_1,param_5,0);  
 uVar20 = 0;  
 if (pvVar15 \!= (void *)0x0) {  
 uVar11 = (**(code **)(*param_1 + 0x558))(param_1,param_5);  
 if (0xffffffef < uVar11) {  
LAB_00114e74:  
 if (*(long *)(lVar8 + 0x28) \!= local_78) goto LAB_001151f4;  
 FUN_001171f4(&local_110);  
 goto LAB_00114e90;  
 }  
 puVar23 = (ulong *)(long)(int)uVar11;  
 if (uVar11 < 0x17) {  
 puVar24 = (ulong *)((ulong)&local_110 | 1);  
 local_110 = (ulong *)CONCAT71(local_110._1_7_,(char)(uVar11 << 1));  
 if (uVar11 \!= 0) goto LAB_00114588;  
 }  
 else {  
 puVar24 = operator_new(((ulong)puVar23 | 0xf) + 1);  
 local_110 = (ulong *)(((ulong)puVar23 | 0xf) + 2);  
 puStack_108 = puVar23;  
 local_100 = puVar24;  
LAB_00114588:  
 memmove(puVar24,pvVar15,(size_t)puVar23);  
 }  
 puVar27 = local_110;  
 *(byte *)((long)puVar24 + (long)puVar23) = 0;  
 if (DAT_00139040 == DAT_00139048) {  
 uVar20 = 0;  
 }  
 else {  
 if (((ulong)local_110 & 1) == 0) {  
 puStack_158 = puStack_108;  
 local_160 = local_110;  
 local_150 = local_100;  
 }  
 else {  
 /* try { // try from 001148e4 to 001148eb has its CatchHandler @ 00114f64 */  
 FUN_001172b0(&local_160,local_100,puStack_108);  
 }  
 if ((_DAT_00139058 & 1) == 0) {  
 uStack_178 = DAT_00139060;  
 local_180 = _DAT_00139058;  
 local_170 = DAT_00139068;  
 }  
 else {  
 /* try { // try from 00114920 to 00114927 has its CatchHandler @ 00114f54 */  
 FUN_001172b0(&local_180,DAT_00139068,DAT_00139060);  
 }  
 if (DAT_00139048 == DAT_00139040) goto LAB_00114eac;  
 if ((*DAT_00139040 & 1) == 0) {  
 local_190 = (void *)DAT_00139040[2];  
 uStack_198 = DAT_00139040[1];  
 local_1a0 = *DAT_00139040;  
 }  
 else {  
 /* try { // try from 00114954 to 0011495b has its CatchHandler @ 00114ff8 */  
 FUN_001172b0(&local_1a0,DAT_00139040[2],DAT_00139040[1]);  
 }  
 /* try { // try from 0011495c to 001149ab has its CatchHandler @ 0011507c */  
 uVar20 = FUN_0011775c(6);  
 uVar12 = CONCAT62(uRam000000000013907a,DAT_00139072._6_2_);  
 if ((DAT_00139070 & 1) == 0) {  
 uVar12 = (ulong)(DAT_00139070 >> 1);  
 puVar5 = &DAT_00139071;  
 }  
 else {  
 puVar5 = DAT_00139080;  
 }  
 puVar23 = (ulong *)((ulong)local_160 >> 1 & 0x7f);  
 puVar24 = (ulong *)((ulong)&local_160 | 1);  
 if (((ulong)local_160 & 1) \!= 0) {  
 puVar23 = puStack_158;  
 puVar24 = local_150;  
 }  
 FUN_001179f8(uVar20,puVar5,uVar12,puVar24,puVar23,&local_b0);  
 if ((local_1a0 & 1) \!= 0) {  
 operator_delete(local_190);  
 }  
 if ((local_180 & 1) \!= 0) {  
 operator_delete(local_170);  
 }  
 if (((ulong)local_160 & 1) \!= 0) {  
 operator_delete(local_150);  
 }  
 lVar26 = 0;  
 uStack_e8 = 0;  
 local_f0 = 0;  
 uStack_d8 = 0;  
 local_e0 = (undefined *)0x0;  
 uStack_c8 = 0;  
 local_d0 = 0;  
 uStack_b8 = 0;  
 uStack_c0 = 0;  
 puVar23 = &local_b0;  
 do {  
 /* try { // try from 001149f0 to 001149ff has its CatchHandler @ 001151c8 */  
 FUN_00116ae4((long)&local_f0 + lVar26,0xffffffffffffffff,&DAT_001090ea,(char)*puVar23);  
 lVar26 = lVar26 + 2;  
 puVar23 = (ulong *)((long)puVar23 + 1);  
 } while (lVar26 \!= 0x40);  
 /* try { // try from 00114a18 to 00114a1f has its CatchHandler @ 00114fc4 */  
 uVar20 = (**(code **)(*param_1 + 0x538))(param_1,&local_f0);  
 }  
 if (((ulong)puVar27 & 1) \!= 0) {  
 operator_delete(local_100);  
 }  
 (**(code **)(*param_1 + 0x600))(param_1,param_5,pvVar15,1);  
 }  
 }  
 else {  
 if (param_4 \!= 0) goto LAB_00114dfc;  
 pvVar15 = (void *)(**(code **)(*param_1 + 0x5c0))(param_1,param_5,0);  
 uVar20 = 0;  
 if (pvVar15 == (void *)0x0) goto LAB_00114e00;  
 uVar11 = (**(code **)(*param_1 + 0x558))(param_1,param_5);  
 if (0xffffffef < uVar11) goto LAB_00114e74;  
 puVar23 = (ulong *)(long)(int)uVar11;  
 if (uVar11 < 0x17) {  
 puVar24 = (ulong *)((ulong)&local_110 | 1);  
 local_110 = (ulong *)CONCAT71(local_110._1_7_,(char)(uVar11 << 1));  
 if (uVar11 \!= 0) goto LAB_001145e8;  
 }  
 else {  
 puVar24 = operator_new(((ulong)puVar23 | 0xf) + 1);  
 local_110 = (ulong *)(((ulong)puVar23 | 0xf) + 2);  
 puStack_108 = puVar23;  
 local_100 = puVar24;  
LAB_001145e8:  
 memmove(puVar24,pvVar15,(size_t)puVar23);  
 }  
 *(byte *)((long)puVar24 + (long)puVar23) = 0;  
 /* try { // try from 00114604 to 00114613 has its CatchHandler @ 00115068 */  
 pvVar16 = (void *)(**(code **)(*param_1 + 0x5c0))(param_1,param_6,0);  
 if (pvVar16 \!= (void *)0x0) {  
 /* try { // try from 00114624 to 0011462f has its CatchHandler @ 00114fcc */  
 iVar10 = (**(code **)(*param_1 + 0x558))(param_1,param_6);  
 __dest = calloc((long)(iVar10 + 1),1);  
 memcpy(__dest,pvVar16,(long)iVar10);  
 /* try { // try from 00114660 to 0011466f has its CatchHandler @ 00114fc8 */  
 FUN_00113b5c(&local_128,param_1,param_3,param_7 \!= '\\0');  
 plVar3 = (long *)(ulong)((byte)local_128 >> 1);  
 if (((ulong)local_128 & 1) \!= 0) {  
 plVar3 = local_120;  
 }  
 if (plVar3 \!= (long *)0x0) {  
 puStack_138 = (ulong *)0x0;  
 local_130 = (ulong *)0x0;  
 local_140 = (ulong *)0x0;  
 pvVar18 = (void *)((ulong)&local_128 | 1);  
 if (((ulong)local_128 & 1) \!= 0) {  
 pvVar18 = local_118;  
 }  
 /* try { // try from 001146a4 to 001146b3 has its CatchHandler @ 00114f70 */  
 iVar10 = read_keys_from_content(__dest,&local_88,&local_f4,pvVar18);  
 if (iVar10 == 0) {  
 if (0 < local_f4) {  
 lVar26 = 0;  
 do {  
 pcVar25 = *(char **)(CONCAT26(uStack_82,local_88) + lVar26 * 8);  
 sVar17 = strlen(pcVar25);  
 if (0xffffffffffffffef < sVar17) {  
 if (*(long *)(lVar8 + 0x28) == local_78) {  
 /* try { // try from 00114e50 to 00114e57 has its CatchHandler @ 00115124 */  
 FUN_001171f4(&local_b0);  
LAB_00114e58:  
 if (*(long *)(lVar8 + 0x28) \!= local_78) goto LAB_001151f4;  
 /* try { // try from 00114e6c to 00114e73 has its CatchHandler @ 00115120 */  
 FUN_001171f4(&local_b0);  
 goto LAB_00114e74;  
 }  
 goto LAB_001151f4;  
 }  
 if (sVar17 < 0x17) {  
 local_b0 = CONCAT71(local_b0._1_7_,(char)((int)sVar17 << 1));  
 pvVar18 = (void *)((ulong)&local_b0 | 1);  
 if (sVar17 \!= 0) goto LAB_00114748;  
 }  
 else {  
 uVar12 = (sVar17 | 0xf) + 1;  
 /* try { // try from 0011472c to 00114733 has its CatchHandler @ 001150ec */  
 pvVar18 = operator_new(uVar12);  
 local_b0 = uVar12 | 1;  
 uStack_a8 = sVar17;  
 local_a0 = pvVar18;  
LAB_00114748:  
 memmove(pvVar18,pcVar25,sVar17);  
 }  
 *(undefined1 *)((long)pvVar18 + sVar17) = 0;  
 /* try { // try from 0011475c to 00114767 has its CatchHandler @ 0011512c */  
 FUN_00113150(&local_f0,&local_b0);  
 if ((local_b0 & 1) \!= 0) {  
 operator_delete(local_a0);  
 }  
 puVar23 = puStack_138;  
 if (puStack_138 < local_130) {  
 if ((local_f0 & 1) == 0) {  
 puVar23 = puStack_138 + 3;  
 puStack_138[2] = (ulong)local_e0;  
 puStack_138[1] = uStack_e8;  
 *puStack_138 = local_f0;  
 }  
 else {  
 /* try { // try from 001147bc to 001147c3 has its CatchHandler @ 00114fdc */  
 FUN_001172b0(puStack_138,local_e0,uStack_e8);  
 puVar23 = puVar23 + 3;  
 }  
 }  
 else {  
 /* try { // try from 001147a8 to 001147b3 has its CatchHandler @ 001150d8 */  
 puVar23 = (ulong *)FUN_00116c58(&local_140,&local_f0);  
 }  
 puStack_138 = puVar23;  
 free(*(void **)(CONCAT26(uStack_82,local_88) + lVar26 * 8));  
 if ((local_f0 & 1) \!= 0) {  
 operator_delete(local_e0);  
 }  
 lVar26 = lVar26 + 1;  
 } while (lVar26 < local_f4);  
 }  
 free((void *)CONCAT26(uStack_82,local_88));  
 }  
 puVar23 = DAT_00139040;  
 if (DAT_00139040 \!= (ulong *)0x0) {  
 if (DAT_00139048 \!= DAT_00139040) {  
 puVar24 = DAT_00139048;  
 do {  
 puVar27 = puVar24 + -3;  
 if ((*puVar27 & 1) \!= 0) {  
 operator_delete((void *)puVar24[-1]);  
 }  
 puVar24 = puVar27;  
 } while (puVar27 \!= puVar23);  
 }  
 DAT_00139048 = puVar23;  
 operator_delete(DAT_00139040);  
 }  
 DAT_00139048 = puStack_138;  
 DAT_00139040 = local_140;  
 DAT_00139050 = local_130;  
 uVar12 = (ulong)(DAT_00139088 >> 1);  
 if ((DAT_00139088 & 1) \!= 0) {  
 uVar12 = DAT_00139090;  
 }  
 if (uVar12 == 0) {  
 /* try { // try from 00114b50 to 00114b5f has its CatchHandler @ 00114f08 */  
 FUN_00116528(&local_f0,param_1,param_3);  
 if ((_DAT_00139058 & 1) \!= 0) {  
 operator_delete(DAT_00139068);  
 }  
 DAT_00139060 = uStack_e8;  
 _DAT_00139058 = local_f0;  
 DAT_00139068 = local_e0;  
 }  
 else {  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::operator=  
 ((basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 *)&DAT_00139058,(basic_string *)&DAT_00139088);  
 }  
 bVar6 = DAT_001390a0;  
 if (DAT_00139040 \!= DAT_00139048) {  
 sVar17 = (ulong)(DAT_001390a0 >> 1);  
 if ((DAT_001390a0 & 1) \!= 0) {  
 sVar17 = DAT_001390a8;  
 }  
 puVar23 = (ulong *)(sVar17 + 1);  
 if ((ulong *)0xffffffffffffffef < puVar23) goto LAB_00114ecc;  
 if (puVar23 < (ulong *)0x17) {  
 puStack_138 = (ulong *)0x0;  
 puVar24 = (ulong *)((ulong)&local_140 | 1);  
 local_130 = (ulong *)0x0;  
 local_140 = (ulong *)(ulong)(byte)((int)puVar23 << 1);  
 if (sVar17 \!= 0) goto LAB_00114c08;  
 }  
 else {  
 uVar12 = ((ulong)puVar23 | 0xf) + 1;  
 /* try { // try from 00114bf0 to 00114bf7 has its CatchHandler @ 00114f6c */  
 puVar24 = operator_new(uVar12);  
 local_140 = (ulong *)(uVar12 | 1);  
 puStack_138 = puVar23;  
 local_130 = puVar24;  
LAB_00114c08:  
 puVar4 = &DAT_001390a1;  
 if ((bVar6 & 1) \!= 0) {  
 puVar4 = DAT_001390b0;  
 }  
 memmove(puVar24,puVar4,sVar17);  
 }  
 puVar4 = DAT_00139068;  
 uVar12 = _DAT_00139058;  
 ((byte *)((long)puVar24 + sVar17))[0] = 0x5f;  
 ((byte *)((long)puVar24 + sVar17))[1] = 0;  
 if ((uVar12 & 1) == 0) {  
 puVar4 = &DAT_00139059;  
 }  
 /* try { // try from 00114c48 to 00114c4f has its CatchHandler @ 00114f3c */  
 puVar23 = (ulong *)std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 ::append((char *)&local_140,(ulong)puVar4);  
 local_a0 = (void *)puVar23[2];  
 uStack_a8 = puVar23[1];  
 local_b0 = *puVar23;  
 puVar23[1] = 0;  
 puVar23[2] = 0;  
 *puVar23 = 0;  
 /* try { // try from 00114c6c to 00114c7b has its CatchHandler @ 00114f0c */  
 puVar23 = (ulong *)std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 ::append((char *)&local_b0);  
 local_e0 = (undefined *)puVar23[2];  
 uStack_e8 = puVar23[1];  
 local_f0 = *puVar23;  
 puVar23[1] = 0;  
 puVar23[2] = 0;  
 *puVar23 = 0;  
 if (DAT_00139048 \!= DAT_00139040) {  
 pbVar19 = (byte *)DAT_00139040[2];  
 if ((*DAT_00139040 & 1) == 0) {  
 pbVar19 = (byte *)((long)DAT_00139040 + 1);  
 }  
 /* try { // try from 00114cbc to 00114cc3 has its CatchHandler @ 00114f78 */  
 pbVar19 = (byte *)std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 ::append((char *)&local_f0,(ulong)pbVar19);  
 bVar6 = *pbVar19;  
 uVar20 = *(undefined8 *)(pbVar19 + 8);  
 puVar5 = *(undefined1 **)(pbVar19 + 0x10);  
 bVar7 = pbVar19[1];  
 uVar22 = *(undefined8 *)(pbVar19 + 2);  
 pbVar19[8] = 0;  
 pbVar19[9] = 0;  
 pbVar19[10] = 0;  
 pbVar19[0xb] = 0;  
 pbVar19[0xc] = 0;  
 pbVar19[0xd] = 0;  
 pbVar19[0xe] = 0;  
 pbVar19[0xf] = 0;  
 pbVar19[0x10] = 0;  
 pbVar19[0x11] = 0;  
 pbVar19[0x12] = 0;  
 pbVar19[0x13] = 0;  
 pbVar19[0x14] = 0;  
 pbVar19[0x15] = 0;  
 pbVar19[0x16] = 0;  
 pbVar19[0x17] = 0;  
 pbVar19[0] = 0;  
 pbVar19[1] = 0;  
 pbVar19[2] = 0;  
 pbVar19[3] = 0;  
 pbVar19[4] = 0;  
 pbVar19[5] = 0;  
 pbVar19[6] = 0;  
 pbVar19[7] = 0;  
 local_88 = (undefined6)uVar22;  
 uStack_82 = (undefined2)uVar20;  
 uStack_80 = (undefined6)((ulong)uVar20 >> 0x10);  
 if ((DAT_00139070 & 1) \!= 0) {  
 operator_delete(DAT_00139080);  
 }  
 DAT_00139072._0_6_ = local_88;  
 DAT_00139072._6_2_ = uStack_82;  
 uRam000000000013907a = uStack_80;  
 DAT_00139070 = bVar6;  
 DAT_00139071 = bVar7;  
 DAT_00139080 = puVar5;  
 if ((local_f0 & 1) \!= 0) {  
 operator_delete(local_e0);  
 }  
 if ((local_b0 & 1) \!= 0) {  
 operator_delete(local_a0);  
 }  
 if (((ulong)local_140 & 1) \!= 0) {  
 operator_delete(local_130);  
 }  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::append  
 ((char *)&DAT_00139070);  
 puVar23 = (ulong *)((ulong)&local_110 | 1);  
 if (((ulong)local_110 & 1) \!= 0) {  
 puVar23 = local_100;  
 }  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::append  
 ((char *)&DAT_00139070,(ulong)puVar23);  
 goto LAB_00114d94;  
 }  
 goto LAB_00114ee8;  
 }  
LAB_00114d94:  
 free(__dest);  
 }  
 if (((byte)local_128 & 1) \!= 0) {  
 operator_delete(local_118);  
 }  
 }  
 if (((ulong)local_110 & 1) \!= 0) {  
 operator_delete(local_100);  
 }  
 (**(code **)(*param_1 + 0x600))(param_1,param_5,pvVar15,1);  
 if (pvVar16 \!= (void *)0x0) {  
 (**(code **)(*param_1 + 0x600))(param_1,param_6,pvVar16,1);  
 }  
LAB_00114dfc:  
 uVar20 = 0;  
 }  
LAB_00114e00:  
 if (*(long *)(lVar8 + 0x28) == local_78) {  
 return uVar20;  
 }  
LAB_001151f4:  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail();  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x16408 ghidra 00116408 ===== */ (GhidraScript)   
INFO Function FUN_00116408 (ConsoleTaskMonitor)   
INFO DecompileTargets.java>   
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */  
  
undefined8 FUN_00116408(undefined8 param_1,undefined8 param_2,undefined8 param_3)  
  
{  
 long lVar1;  
 undefined8 uVar2;  
 undefined8 uVar3;  
 undefined8 uVar4;  
 undefined8 uVar5;  
 undefined8 *puVar6;  
 undefined1 auStack_c0 [120];  
 undefined8 *puStack_48;  
 undefined4 uStack_40;  
 long lStack_38;  
   
lVar1 = tpidr_el0;  
 lStack_38 = *(long *)(lVar1 + 0x28);  
 FUN_001199ac(auStack_c0,param_1,param_3,0);  
 /* try { // try from 00116438 to 0011643f has its CatchHandler @ 001164f0 */  
 FUN_001199d8(auStack_c0);  
 /* try { // try from 00116440 to 00116447 has its CatchHandler @ 001164e8 */  
 puVar6 = operator_new(0xd0);  
 uVar5 = _UNK_001082af;  
 uVar4 = _DAT_001082a7;  
 uVar3 = _UNK_0010829f;  
 uVar2 = _DAT_00108297;  
 *(undefined4 *)(puVar6 + 0x18) = 0x6e786c4c;  
 *(undefined1 *)((long)puVar6 + 0xc4) = 0;  
 puVar6[0x11] = uVar3;  
 puVar6[0x10] = uVar2;  
 puVar6[0x13] = uVar5;  
 puVar6[0x12] = uVar4;  
 uVar4 = s_8L7tn5Mxe9mZvtkfLlxn_001082c7._8_8_;  
 uVar3 = s_8L7tn5Mxe9mZvtkfLlxn_001082c7._0_8_;  
 uVar2 = _DAT_001082b7;  
 uStack_40 = 0xc4;  
 puVar6[0x15] = _UNK_001082bf;  
 puVar6[0x14] = uVar2;  
 puVar6[0x17] = uVar4;  
 puVar6[0x16] = uVar3;  
 uVar4 = _UNK_0010826f;  
 uVar3 = _DAT_00108267;  
 uVar2 = _DAT_00108257;  
 puVar6[9] = _UNK_0010825f;  
 puVar6[8] = uVar2;  
 puVar6[0xb] = uVar4;  
 puVar6[10] = uVar3;  
 uVar4 = _UNK_0010828f;  
 uVar3 = _DAT_00108287;  
 uVar2 = _DAT_00108277;  
 puVar6[0xd] = _UNK_0010827f;  
 puVar6[0xc] = uVar2;  
 puVar6[0xf] = uVar4;  
 puVar6[0xe] = uVar3;  
 uVar4 = _UNK_0010822f;  
 uVar3 = _DAT_00108227;  
 uVar2 = _DAT_00108217;  
 puVar6[1] = _UNK_0010821f;  
 *puVar6 = uVar2;  
 puVar6[3] = uVar4;  
 puVar6[2] = uVar3;  
 uVar4 = _UNK_0010824f;  
 uVar3 = _DAT_00108247;  
 uVar2 = _DAT_00108237;  
 puVar6[5] = _UNK_0010823f;  
 puVar6[4] = uVar2;  
 puVar6[7] = uVar4;  
 puVar6[6] = uVar3;  
 puStack_48 = puVar6;  
 /* try { // try from 001164a0 to 001164af has its CatchHandler @ 001164f8 */  
 FUN_00119cf0(auStack_c0);  
 FUN_00119f4c(auStack_c0);  
 operator_delete(puVar6);  
 FUN_00119ec4(auStack_c0);  
 if (*(long *)(lVar1 + 0x28) \!= lStack_38) {  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail();  
 }  
 return 0;  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x15ad0 ghidra 00115ad0 ===== */ (GhidraScript)   
INFO Function FUN_00115ad0 (ConsoleTaskMonitor)   
INFO DecompileTargets.java>   
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */  
  
undefined8 FUN_00115ad0(long *param_1,undefined8 param_2,long param_3,long param_4)  
  
{  
 ulong uVar1;  
 long lVar2;  
 undefined1 *puVar3;  
 char *__s;  
 long lVar4;  
 size_t __n;  
 undefined8 uVar5;  
 void *pvVar6;  
 ulong uStack_d0;  
 size_t sStack_c8;  
 void *pvStack_c0;  
 ulong uStack_b0;  
 undefined8 uStack_a8;  
 void *pvStack_a0;  
 ulong uStack_98;  
 size_t sStack_90;  
 void *pvStack_88;  
 ulong uStack_80;  
 undefined8 uStack_78;  
 void *pvStack_70;  
 long lStack_68;  
   
lVar2 = tpidr_el0;  
 lStack_68 = *(long *)(lVar2 + 0x28);  
 if ((param_4 == 0) ||  
 (__s = (char *)(**(code **)(*param_1 + 0x548))(param_1,param_4,0), __s == (char *)0x0)) {  
 uVar5 = 0;  
 }  
 else {  
 uStack_80 = 0;  
 uStack_78 = 0;  
 pvStack_70 = (void *)0x0;  
 if (param_3 == 0) {  
 lVar4 = 0;  
 }  
 else {  
 /* try { // try from 00115b3c to 00115ba7 has its CatchHandler @ 00115dd0 */  
 lVar4 = (**(code **)(*param_1 + 0x548))(param_1,param_3,0);  
 if (lVar4 \!= 0) {  
 std::__ndk1::basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 ::assign((char *)&uStack_80);  
 std::__ndk1::basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 ::append((char *)&uStack_80);  
 }  
 }  
 puVar3 = DAT_00139080;  
 if ((DAT_00139070 & 1) == 0) {  
 puVar3 = &DAT_00139071;  
 }  
 std::__ndk1::basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::  
 append((char *)&uStack_80,(ulong)puVar3);  
 __n = strlen(__s);  
 if (0xffffffffffffffef < __n) {  
 if (*(long *)(lVar2 + 0x28) == lStack_68) {  
 /* try { // try from 00115d90 to 00115d97 has its CatchHandler @ 00115dc8 */  
 uVar5 = FUN_001171f4(&uStack_98);  
 /* catch() { ... } // from try @ 00115c8c with catch @ 00115d98 */  
 if ((uStack_d0 & 1) \!= 0) {  
 operator_delete(pvStack_c0);  
 }  
 if ((uStack_b0 & 1) \!= 0) {  
 operator_delete(pvStack_a0);  
 }  
 if ((uStack_98 & 1) \!= 0) {  
 operator_delete(pvStack_88);  
 }  
 if ((uStack_80 & 1) \!= 0) {  
 operator_delete(pvStack_70);  
 }  
 if (*(long *)(lVar2 + 0x28) == lStack_68) {  
 /* WARNING: Subroutine does not return */  
 FUN_0012a634(uVar5);  
 }  
 }  
 goto LAB_00115e24;  
 }  
 if (__n < 0x17) {  
 pvVar6 = (void *)((ulong)&uStack_98 | 1);  
 uStack_98 = CONCAT71(uStack_98._1_7_,(char)((int)__n << 1));  
 if (__n \!= 0) goto LAB_00115bfc;  
 }  
 else {  
 uVar1 = (__n | 0xf) + 1;  
 /* try { // try from 00115be4 to 00115beb has its CatchHandler @ 00115dc8 */  
 pvVar6 = operator_new(uVar1);  
 uStack_98 = uVar1 | 1;  
 sStack_90 = __n;  
 pvStack_88 = pvVar6;  
LAB_00115bfc:  
 memmove(pvVar6,__s,__n);  
 }  
 *(undefined1 *)((long)pvVar6 + __n) = 0;  
 /* try { // try from 00115c10 to 00115c27 has its CatchHandler @ 00115dc0 */  
 std::__ndk1::operator+("||",(basic_string *)&uStack_80);  
 pvVar6 = (void *)((ulong)&uStack_b0 | 1);  
 if ((uStack_b0 & 1) \!= 0) {  
 pvVar6 = pvStack_a0;  
 }  
 /* try { // try from 00115c44 to 00115c4b has its CatchHandler @ 00115db0 */  
 std::__ndk1::basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::  
 append((char *)&uStack_98,(ulong)pvVar6);  
 if (((byte)uStack_b0 & 1) \!= 0) {  
 operator_delete(pvStack_a0);  
 }  
 uStack_b0 = 0;  
 uStack_a8 = 0;  
 pvStack_a0 = (void *)0x0;  
 if ((uStack_98 & 1) == 0) {  
 sStack_c8 = sStack_90;  
 uStack_d0 = uStack_98;  
 pvStack_c0 = pvStack_88;  
 }  
 else {  
 /* try { // try from 00115c84 to 00115c8b has its CatchHandler @ 00115dd8 */  
 FUN_001172b0(&uStack_d0,pvStack_88,sStack_90);  
 }  
 /* try { // try from 00115c8c to 00115c97 has its CatchHandler @ 00115d98 */  
 FUN_00113318(&uStack_d0,&uStack_b0);  
 if ((uStack_d0 & 1) \!= 0) {  
 operator_delete(pvStack_c0);  
 }  
 /* try { // try from 00115cb0 to 00115d03 has its CatchHandler @ 00115dd8 */  
 (**(code **)(*param_1 + 0x550))(param_1,param_4,__s);  
 if (lVar4 \!= 0) {  
 (**(code **)(*param_1 + 0x550))(param_1,param_3,lVar4);  
 }  
 pvVar6 = (void *)((ulong)&uStack_b0 | 1);  
 if ((uStack_b0 & 1) \!= 0) {  
 pvVar6 = pvStack_a0;  
 }  
 uVar5 = (**(code **)(*param_1 + 0x538))(param_1,pvVar6);  
 if ((uStack_b0 & 1) \!= 0) {  
 operator_delete(pvStack_a0);  
 }  
 if ((uStack_98 & 1) \!= 0) {  
 operator_delete(pvStack_88);  
 }  
 if ((uStack_80 & 1) \!= 0) {  
 operator_delete(pvStack_70);  
 }  
 }  
 if (*(long *)(lVar2 + 0x28) == lStack_68) {  
 return uVar5;  
 }  
LAB_00115e24:  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail();  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x15720 ghidra 00115720 ===== */ (GhidraScript)   
INFO Function FUN_00115720 (ConsoleTaskMonitor)   
INFO DecompileTargets.java>   
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */  
  
void FUN_00115720(long *param_1,undefined8 param_2,long param_3,long param_4,long param_5)  
  
{  
 long lVar1;  
 undefined1 *puVar2;  
 void *pvVar3;  
 long lVar4;  
 long lVar5;  
 long lVar6;  
 long lVar7;  
 ulong *puVar8;  
 undefined8 uVar9;  
 undefined8 uVar10;  
 ulong uVar11;  
 ulong uStack_e8;  
 ulong uStack_e0;  
 void *pvStack_d8;  
 ulong uStack_d0;  
 ulong uStack_c8;  
 void *pvStack_c0;  
 undefined8 uStack_b8;  
 undefined8 uStack_b0;  
 undefined8 uStack_a8;  
 undefined8 uStack_a0;  
 undefined8 uStack_98;  
 ulong auStack_90 [2];  
 void *pvStack_80;  
 undefined8 uStack_78;  
 long lStack_68;  
   
lVar1 = tpidr_el0;  
 lStack_68 = *(long *)(lVar1 + 0x28);  
 if (param_3 == 0) {  
 uVar9 = 0;  
 }  
 else {  
 lVar4 = (**(code **)(*param_1 + 0x548))(param_1,param_3,0);  
 uVar9 = 0;  
 if (lVar4 \!= 0) {  
 uStack_e8 = 0;  
 uStack_e0 = 0;  
 pvStack_d8 = (void *)0x0;  
 if (param_5 == 0) {  
 lVar5 = 0;  
 }  
 else {  
 /* try { // try from 00115790 to 001157fb has its CatchHandler @ 00115a7c */  
 lVar5 = (**(code **)(*param_1 + 0x548))(param_1,param_5,0);  
 if (lVar5 \!= 0) {  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::assign  
 ((char *)&uStack_e8);  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::append  
 ((char *)&uStack_e8);  
 }  
 }  
 puVar2 = DAT_00139080;  
 if ((DAT_00139070 & 1) == 0) {  
 puVar2 = &DAT_00139071;  
 }  
 std::__ndk1::basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::  
 append((char *)&uStack_e8,(ulong)puVar2);  
 if (param_4 == 0) {  
 lVar6 = 0;  
 }  
 else {  
 /* try { // try from 0011580c to 0011582f has its CatchHandler @ 00115a78 */  
 lVar6 = (**(code **)(*param_1 + 0x548))(param_1,param_4,0);  
 if ((lVar6 \!= 0) && (lVar7 = __strlen_chk(lVar6,0xffffffffffffffff), lVar7 \!= 0)) {  
 auStack_90[0] = 0;  
 auStack_90[1] = 0;  
 pvStack_80 = (void *)0x0;  
 /* try { // try from 0011583c to 00115847 has its CatchHandler @ 00115a74 */  
 lVar7 = __strlen_chk(lVar6,0xffffffffffffffff);  
 if (lVar7 \!= 0) {  
 uVar11 = lVar7 - 1;  
 if (0xe < uVar11) {  
 uVar11 = 0xf;  
 }  
 lVar7 = uVar11 + 1;  
 do {  
 /* try { // try from 00115870 to 00115877 has its CatchHandler @ 00115a88 */  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::  
 push_back((char)auStack_90);  
 lVar7 = lVar7 + -1;  
 } while (lVar7 \!= 0);  
 }  
 /* try { // try from 00115880 to 00115893 has its CatchHandler @ 00115a64 */  
 puVar8 = (ulong *)std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>  
 ::insert((ulong)auStack_90,(char *)0x0);  
 pvStack_c0 = (void *)puVar8[2];  
 uStack_c8 = puVar8[1];  
 uStack_d0 = *puVar8;  
 puVar8[1] = 0;  
 puVar8[2] = 0;  
 *puVar8 = 0;  
 pvVar3 = (void *)((ulong)&uStack_d0 | 1);  
 if ((uStack_d0 & 1) \!= 0) {  
 pvVar3 = pvStack_c0;  
 }  
 /* try { // try from 001158cc to 001158d3 has its CatchHandler @ 00115a4c */  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::append  
 ((char *)&uStack_e8,(ulong)pvVar3);  
 if ((uStack_d0 & 1) \!= 0) {  
 operator_delete(pvStack_c0);  
 }  
 if ((auStack_90[0] & 1) \!= 0) {  
 operator_delete(pvStack_80);  
 }  
 }  
 }  
 auStack_90[1] = 0;  
 auStack_90[0] = 0;  
 uStack_78 = 0;  
 pvStack_80 = (void *)0x0;  
 /* try { // try from 00115908 to 00115957 has its CatchHandler @ 00115a80 */  
 uVar9 = FUN_0011775c(6);  
 uVar10 = __strlen_chk(lVar4,0xffffffffffffffff);  
 uVar11 = uStack_e8 >> 1 & 0x7f;  
 pvVar3 = (void *)((ulong)&uStack_e8 | 1);  
 if ((uStack_e8 & 1) \!= 0) {  
 uVar11 = uStack_e0;  
 pvVar3 = pvStack_d8;  
 }  
 FUN_001179f8(uVar9,lVar4,uVar10,pvVar3,uVar11,auStack_90);  
 lVar7 = 0;  
 puVar8 = &uStack_d0;  
 uStack_c8 = 0;  
 uStack_d0 = 0;  
 uStack_b8 = 0;  
 pvStack_c0 = (void *)0x0;  
 uStack_a8 = 0;  
 uStack_b0 = 0;  
 uStack_98 = 0;  
 uStack_a0 = 0;  
 do {  
 /* try { // try from 00115978 to 00115987 has its CatchHandler @ 00115aa0 */  
 FUN_00116ae4(puVar8,0xffffffffffffffff,&DAT_001090ea,  
 *(undefined1 *)((long)auStack_90 + lVar7));  
 lVar7 = lVar7 + 1;  
 puVar8 = (ulong *)((long)puVar8 + 2);  
 } while (lVar7 \!= 0x20);  
 pvStack_c0 = (void *)((ulong)pvStack_c0 & 0xffffffffffffff00);  
 /* try { // try from 001159a4 to 001159ff has its CatchHandler @ 00115a84 */  
 (**(code **)(*param_1 + 0x550))(param_1,param_3,lVar4);  
 if (lVar5 \!= 0) {  
 (**(code **)(*param_1 + 0x550))(param_1,param_5,lVar5);  
 }  
 if (lVar6 \!= 0) {  
 (**(code **)(*param_1 + 0x550))(param_1,param_4,lVar6);  
 }  
 uVar9 = (**(code **)(*param_1 + 0x538))(param_1,&uStack_d0);  
 if ((uStack_e8 & 1) \!= 0) {  
 operator_delete(pvStack_d8);  
 }  
 }  
 }  
 if (*(long *)(lVar1 + 0x28) \!= lStack_68) {  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail(uVar9);  
 }  
 return;  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x171f4 ghidra 001171f4 ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
void FUN_001171f4(void)  
  
{  
 /* WARNING: Subroutine does not return */  
 FUN_00116ef0("basic_string");  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x17208 ghidra 00117208 ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
void FUN_00117208(void)  
  
{  
 /* WARNING: Subroutine does not return */  
 FUN_0011721c("vector");  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x1775c ghidra 0011775c ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
undefined * FUN_0011775c(int param_1)  
  
{  
 undefined *puVar1;  
 undefined *puVar2;  
   
puVar1 = PTR_DAT_00134390;  
 if (param_1 \!= 6) {  
 puVar1 = (undefined *)0x0;  
 }  
 puVar2 = PTR_DAT_00134398;  
 if (param_1 \!= 5) {  
 puVar2 = puVar1;  
 }  
 return puVar2;  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x179f8 ghidra 001179f8 ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
void FUN_001179f8(long param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,  
 undefined8 param_5,undefined8 param_6)  
  
{  
 int iVar1;  
 long lVar2;  
 void *pvVar3;  
 long lVar4;  
 ulong uVar5;  
 long local_90;  
 long local_88;  
 void *local_80;  
 undefined1 auStack_78 [32];  
 long local_58;  
   
lVar2 = tpidr_el0;  
 local_58 = *(long *)(lVar2 + 0x28);  
 if (param_1 == 0) {  
LAB_00117b94:  
 uVar5 = 0xffffaf00;  
 goto LAB_00117b98;  
 }  
 lVar4 = (**(code **)(param_1 + 0x38))();  
 local_88 = lVar4;  
 if (lVar4 \!= 0) {  
 local_80 = calloc(2,(long)*(int *)(param_1 + 0x14));  
 if (local_80 \!= (void *)0x0) {  
 local_90 = param_1;  
 uVar5 = FUN_00117780(&local_90,param_2,param_3);  
 if ((int)uVar5 == 0) {  
 if (local_90 == 0) goto LAB_00117b94;  
 if (local_80 \!= (void *)0x0) {  
 uVar5 = (**(code **)(local_90 + 0x20))(local_88,param_4,param_5);  
 pvVar3 = local_80;  
 if ((int)uVar5 == 0) {  
 if ((local_90 == 0) || (local_80 == (void *)0x0)) {  
 uVar5 = 0xffffaf00;  
 }  
 else {  
 iVar1 = *(int *)(local_90 + 0x14);  
 uVar5 = (**(code **)(local_90 + 0x28))(local_88,auStack_78);  
 if ((int)uVar5 == 0) {  
 uVar5 = (**(code **)(local_90 + 0x18))(local_88);  
 if ((int)uVar5 == 0) {  
 uVar5 = (**(code **)(local_90 + 0x20))  
 (local_88,(long)pvVar3 + (long)iVar1,  
 (long)*(int *)(local_90 + 0x14));  
 if ((int)uVar5 == 0) {  
 uVar5 = (**(code **)(local_90 + 0x20))  
 (local_88,auStack_78,(long)*(int *)(local_90 + 0x10));  
 if ((int)uVar5 == 0) {  
 uVar5 = (**(code **)(local_90 + 0x28))(local_88,param_6);  
 }  
 }  
 }  
 }  
 }  
 }  
 goto LAB_00117a80;  
 }  
 uVar5 = 0xffffaf00;  
 }  
 else {  
LAB_00117a80:  
 if (local_90 == 0) goto LAB_00117b98;  
 }  
 uVar5 = uVar5 & 0xffffffff;  
 if (local_88 \!= 0) {  
 (**(code **)(local_90 + 0x40))();  
 }  
 if (local_80 \!= (void *)0x0) {  
 FUN_00117c60(local_80,(long)*(int *)(local_90 + 0x14) << 1);  
 free(local_80);  
 }  
 FUN_00117c60(&local_90,0x18);  
 goto LAB_00117b98;  
 }  
 (**(code **)(param_1 + 0x40))(lVar4);  
 }  
 uVar5 = 0xffffae80;  
LAB_00117b98:  
 if (*(long *)(lVar2 + 0x28) \!= local_58) {  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail(uVar5);  
 }  
 return;  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x16ae4 ghidra 00116ae4 ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
void FUN_00116ae4(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,  
 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)  
  
{  
 long lVar1;  
 long lVar2;  
 undefined1 auStack_a0 [8];  
 undefined8 local_98;  
 undefined8 uStack_90;  
 undefined8 local_88;  
 undefined8 uStack_80;  
 undefined8 local_78;  
 undefined1 *local_70;  
 undefined1 **ppuStack_68;  
 undefined1 *puStack_60;  
 undefined8 uStack_58;  
   
lVar1 = tpidr_el0;  
 lVar2 = *(long *)(lVar1 + 0x28);  
 ppuStack_68 = &local_70;  
 puStack_60 = auStack_a0;  
 uStack_58 = 0xffffff80ffffffd8;  
 local_98 = param_4;  
 uStack_90 = param_5;  
 local_88 = param_6;  
 uStack_80 = param_7;  
 local_78 = param_8;  
 local_70 = (undefined1 *)register0x00000008;  
 __vsprintf_chk(param_1,0,param_2,param_3,&local_70);  
 if (*(long *)(lVar1 + 0x28) \!= lVar2) {  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail();  
 }  
 return;  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x16528 ghidra 00116528 ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */  
  
void FUN_00116528(char *param_1,long *param_2,undefined8 param_3)  
  
{  
 long lVar1;  
 undefined4 uVar2;  
 long lVar3;  
 long lVar4;  
 long lVar5;  
 long lVar6;  
 long lVar7;  
 undefined8 uVar8;  
 long lVar9;  
 ulong uVar10;  
 ulong local_a0;  
 undefined8 uStack_98;  
 void *local_90;  
 undefined8 uStack_88;  
 undefined8 local_80;  
 undefined8 uStack_78;  
 undefined8 uStack_70;  
 undefined8 uStack_68;  
 undefined1 local_60;  
 long local_58;  
   
lVar1 = tpidr_el0;  
 local_58 = *(long *)(lVar1 + 0x28);  
 lVar9 = *param_2;  
 param_1[0] = '\\0';  
 param_1[1] = '\\0';  
 lVar9 = (**(code **)(lVar9 + 0xf8))();  
 if ((((lVar9 \!= 0) &&  
 (lVar3 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar9,s_getPackageManager_00138a08,  
 s___Landroid_content_pm_PackageMan_00138a1a), lVar3 \!= 0)) &&  
 (lVar3 = FUN_00113ac0(param_2,param_3,lVar3), lVar3 \!= 0)) &&  
 ((lVar9 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar9,s_getPackageName_00138a40,s___Ljava_lang_String__00138a4f),  
 lVar9 \!= 0 && (lVar9 = FUN_00113ac0(param_2,param_3,lVar9), lVar9 \!= 0)))) {  
 FUN_001139cc(&local_a0,param_2,lVar9);  
 if ((_DAT_001390a0 & 1) \!= 0) {  
 operator_delete(DAT_001390b0);  
 }  
 DAT_001390a8 = uStack_98;  
 _DAT_001390a0 = local_a0;  
 DAT_001390b0 = local_90;  
 lVar4 = (**(code **)(*param_2 + 0xf8))(param_2,lVar3);  
 if (((lVar4 \!= 0) &&  
 (lVar4 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar4,s_getPackageInfo_00138a64,  
 s__Ljava_lang_String_I_Landroid_co_00138a73), lVar4 \!= 0)) &&  
 ((lVar9 = FUN_00113ac0(param_2,lVar3,lVar4,lVar9,0x40), lVar9 \!= 0 &&  
 (((lVar3 = (**(code **)(*param_2 + 0xf8))(param_2,lVar9), lVar3 \!= 0 &&  
 (lVar3 = (**(code **)(*param_2 + 0x2f0))  
 (param_2,lVar3,s_signatures_00138aa9,  
 s__Landroid_content_pm_Signature__00138ab4), lVar3 \!= 0)) &&  
 (lVar9 = (**(code **)(*param_2 + 0x2f8))(param_2,lVar9,lVar3), lVar9 \!= 0)))))) {  
 (**(code **)(*param_2 + 0x558))(param_2,lVar9);  
 lVar9 = (**(code **)(*param_2 + 0x568))(param_2,lVar9,0);  
 if (((((lVar9 \!= 0) && (lVar3 = (**(code **)(*param_2 + 0xf8))(param_2,lVar9), lVar3 \!= 0)) &&  
 ((lVar3 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar3,s_toByteArray_00138ad4,&DAT_00138ae0), lVar3 \!= 0 &&  
 ((((lVar9 = FUN_00113ac0(param_2,lVar9,lVar3), lVar9 \!= 0 &&  
 (lVar3 = (**(code **)(*param_2 + 0x30))  
 (param_2,s_java_security_cert_X509Certifica_00138ae5), lVar3 \!= 0)  
 ) && ((lVar4 = (**(code **)(*param_2 + 0x30))  
 (param_2,s_java_security_cert_CertificateFa_00138b08),  
 lVar4 \!= 0 &&  
 (((lVar5 = (**(code **)(*param_2 + 0x388))  
 (param_2,lVar4,s_getInstance_00138b2e,  
 s__Ljava_lang_String__Ljava_securi_00138b3a), lVar5 \!= 0  
 && (lVar6 = (**(code **)(*param_2 + 0x538))(param_2,&DAT_00138b76),  
 lVar6 \!= 0)) &&  
 (lVar5 = FUN_0011700c(param_2,lVar4,lVar5,lVar6), lVar5 \!= 0)))))) &&  
 ((lVar4 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar4,s_generateCertificate_00138b7b,  
 s__Ljava_io_InputStream__Ljava_sec_00138b8f), lVar4 \!= 0 &&  
 (lVar6 = (**(code **)(*param_2 + 0x30))  
 (param_2,s_java_io_ByteArrayInputStream_00138bc7), lVar6 \!= 0))))))  
 )) && (lVar7 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar6,s_<init>_00138be4,s___B_V_00138beb), lVar7 \!= 0))  
 && (((lVar9 = FUN_001170a8(param_2,lVar6,lVar7,lVar9), lVar9 \!= 0 &&  
 (lVar9 = FUN_00113ac0(param_2,lVar5,lVar4,lVar9), lVar9 \!= 0)) &&  
 ((lVar3 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar3,s_getEncoded_00138bf1,&DAT_00138ae0), lVar3 \!= 0 &&  
 (((lVar9 = FUN_00113ac0(param_2,lVar9,lVar3), lVar9 \!= 0 &&  
 (lVar3 = (**(code **)(*param_2 + 0x30))  
 (param_2,s_java_security_MessageDigest_00138bfc), lVar3 \!= 0)) &&  
 (lVar4 = (**(code **)(*param_2 + 0x388))  
 (param_2,lVar3,s_getInstance_00138b2e,  
 s__Ljava_lang_String__Ljava_securi_00138c18), lVar4 \!= 0))))))))  
 {  
 uVar8 = (**(code **)(*param_2 + 0x538))(param_2,s_SHA256_00138c4a);  
 lVar4 = FUN_0011700c(param_2,lVar3,lVar4,uVar8);  
 if (((lVar4 \!= 0) &&  
 (lVar3 = (**(code **)(*param_2 + 0x108))  
 (param_2,lVar3,s_digest_00138c51,s___B__B_00138c58), lVar3 \!= 0)) &&  
 (lVar9 = FUN_00113ac0(param_2,lVar4,lVar3,lVar9), lVar9 \!= 0)) {  
 uVar8 = (**(code **)(*param_2 + 0x5c0))(param_2,lVar9,0);  
 uVar2 = (**(code **)(*param_2 + 0x558))(param_2,lVar9);  
 local_60 = 0;  
 uStack_98 = 0;  
 local_a0 = 0;  
 uStack_88 = 0;  
 local_90 = (void *)0x0;  
 uStack_78 = 0;  
 local_80 = 0;  
 uStack_68 = 0;  
 uStack_70 = 0;  
 FUN_00117144(uVar8,uVar2,&local_a0);  
 uVar10 = 0;  
 do {  
 /* try { // try from 00116a44 to 00116a63 has its CatchHandler @ 00116ab4 */  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::  
 push_back((char)param_1);  
 if ((uVar10 \!= 0x3f) && ((uVar10 & 1) \!= 0)) {  
 std::__ndk1::  
 basic_string<char,std::__ndk1::char_traits<char>,std::__ndk1::allocator<char>>::append  
 (param_1);  
 }  
 uVar10 = uVar10 + 1;  
 } while (uVar10 \!= 0x40);  
 /* try { // try from 00116a70 to 00116a83 has its CatchHandler @ 00116ab0 */  
 (**(code **)(*param_2 + 0x600))(param_2,lVar9,uVar8,0);  
 }  
 }  
 }  
 }  
 if (*(long *)(lVar1 + 0x28) \!= local_58) {  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail();  
 }  
 return;  
}  
  
 (GhidraScript)   
INFO DecompileTargets.java>   
/* ===== file_vaddr 0x172b0 ghidra 001172b0 ===== */ (GhidraScript)   
INFO DecompileTargets.java>   
void * FUN_001172b0(long *param_1,void *param_2,ulong param_3)  
  
{  
 pthread_key_t __key;  
 long lVar1;  
 char cVar2;  
 __pid_t __pid;  
 int iVar3;  
 void *pvVar4;  
 undefined8 *puVar5;  
 pthread_key_t *ppVar6;  
 long lVar7;  
 long lVar8;  
 FILE *__stream;  
 char *pcVar9;  
 __thread_struct *this;  
 undefined8 local_188;  
 char *local_180;  
 undefined8 local_178;  
 long *local_170;  
 long local_168;  
 char local_160;  
 char acStack_15e [90];  
 char acStack_104 [100];  
 long local_a0;  
 undefined1 *local_90;  
 undefined8 uStack_88;  
   
if (param_3 < 0x17) {  
 pvVar4 = (void *)((long)param_1 + 1);  
 *(char *)param_1 = (char)((int)param_3 << 1);  
 }  
 else {  
 if (0xffffffffffffffef < param_3) {  
 puVar5 = (undefined8 *)FUN_001171f4(param_1);  
 uStack_88 = 0x117320;  
 lVar1 = tpidr_el0;  
 local_a0 = *(long *)(lVar1 + 0x28);  
 local_90 = acStack_104 + 0xd4;  
 /* try { // try from 00117358 to 0011738f has its CatchHandler @ 0011755c */  
 ppVar6 = (pthread_key_t *)std::__ndk1::__thread_local_data();  
 pvVar4 = (void *)*puVar5;  
 __key = *ppVar6;  
 *puVar5 = 0;  
 pthread_setspecific(__key,pvVar4);  
 __pid = getpid();  
 FUN_00116ae4(acStack_104,100,"/proc/%d/status",__pid);  
 do {  
 local_178 = 0;  
 local_170 = (long *)0x0;  
 local_180 = "anti_debug";  
 local_188 = 0x10006;  
 iVar3 = (**(code **)(*(long *)puVar5[1] + 0x20))((long *)puVar5[1],&local_170,&local_188);  
 if (iVar3 == 0) {  
 lVar7 = (**(code **)(*local_170 + 0x30))(local_170,"android/os/Debug");  
 if ((lVar7 \!= 0) &&  
 (lVar8 = (**(code **)(*local_170 + 0x388))  
 (local_170,lVar7,"isDebuggerConnected",&DAT_001086c8), lVar8 \!= 0))  
 {  
 cVar2 = FUN_00117618(local_170,lVar7,lVar8);  
 if (cVar2 \!= '\\0') {  
 printf("%d");  
 kill(9,0);  
 if (*(long *)(lVar1 + 0x28) == local_a0) {  
 /* WARNING: Subroutine does not return */  
 exit(-1);  
 }  
 goto LAB_00117588;  
 }  
 __stream = fopen(acStack_104,"r");  
 do {  
 pcVar9 = fgets((char *)&local_168,100,__stream);  
 if (pcVar9 == (char *)0x0) goto LAB_001173d0;  
 } while (local_168 \!= 0x6950726563617254 || local_160 \!= 'd');  
 iVar3 = atoi(acStack_15e);  
 fclose(__stream);  
 if (iVar3 \!= 0) {  
 /* try { // try from 001174c0 to 0011755b has its CatchHandler @ 0011755c */  
 kill(__pid,9);  
 this = (__thread_struct *)*puVar5;  
 *puVar5 = 0;  
 if (this \!= (__thread_struct *)0x0) {  
 std::__ndk1::__thread_struct::\~__thread_struct(this);  
 operator_delete(this);  
 }  
 operator_delete(puVar5);  
 if (*(long *)(lVar1 + 0x28) == local_a0) {  
 return (void *)0x0;  
 }  
LAB_00117588:  
 /* WARNING: Subroutine does not return */  
 __stack_chk_fail();  
 }  
 }  
LAB_001173d0:  
 /* try { // try from 001173dc to 0011745f has its CatchHandler @ 00117560 */  
 (**(code **)(*(long *)puVar5[1] + 0x28))();  
 }  
 sleep(1);  
 } while( true );  
 }  
 pvVar4 = operator_new((param_3 | 0xf) + 1);  
 param_1[1] = param_3;  
 param_1[2] = (long)pvVar4;  
 *param_1 = (param_3 | 0xf) + 2;  
 }  
 pvVar4 = memmove(pvVar4,param_2,param_3 + 1);  
 return pvVar4;  
}  
  
 (GhidraScript)   
INFO ANALYZING changes made by post scripts: file:///tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/native/lib/arm64-v8a/libthing_security.so (HeadlessAnalyzer)   
INFO REPORT: Post-analysis succeeded for file: file:///tmp/claude-1000/-home-tac-acevo/23e226b8-844e-4c2e-860e-9a93890c193a/scratchpad/native/lib/arm64-v8a/libthing_security.so (HeadlessAnalyzer)   
INFO /libthing_security.so: file created (tac) (LocalFileSystem)   
INFO REPORT: Save succeeded for: /libthing_security.so (besmart:/libthing_security.so) (HeadlessAnalyzer)   
INFO REPORT: Import succeeded (HeadlessAnalyzer)   