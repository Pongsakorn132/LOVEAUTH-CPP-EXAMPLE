# LOVECHEATAUTH — Standalone C++20 SDK Example (Zero-Magic Protocol v3 + Zero-Python)

ตัวอย่างโปรเจกต์ C++20 แบบสำเร็จรูป (**Self-Contained, Zero-Python**) สำหรับเชื่อมต่อกับระบบ **LOVECHEATAUTH** — แค่มี Visual Studio (2022/2026) ก็ Build ได้ทันทีโดยไม่ต้องติดตั้ง Python, OpenSSL, libcurl หรือ vcpkg

---

## โครงสร้างไฟล์

```text
cpp-example/
├── include/
│   ├── LoveAuth.h              # Public SDK Header (MSVC auto-link + LoveAuth::offset API)
│   └── vmp_markers.h           # ตัวช่วย LOVE_PROTECTED_FN / VMProtect markers
├── lib/
│   └── LoveAuth.lib            # Static Library ล่าสุด (Release x64, Production Locked)
├── resources/
│   ├── manifest.json           # รายการไฟล์ Resource ที่จะเข้ารหัสฝัง RCDATA (เช่น #101)
│   └── payload_config.json     # ตัวอย่าง payload ที่จะถูกเข้ารหัสก่อนฝังลง .exe
├── tools/
│   ├── LoveAuthPack.exe        # เครื่องมือ Native C++ เข้ารหัส RCDATA (Zero-Magic v3 .dat) — Offline 100%
│   └── LoveAuthVmpGen.exe      # เครื่องมือ Native C++ สร้าง .vmp จากไฟล์ .map — Offline 100%
├── src/
│   └── main.cpp                # ตัวอย่างครบ: Init, Login, if (LoveAuth::offset), LoadResource, GetFile, Rekey
├── LoveAuthExample.sln         # โปรเจกต์ Visual Studio (Release | x64)
├── LoveAuthExample.vcxproj     # Auto Pre-Build (LoveAuthPack) + /MAP + Post-Build (LoveAuthVmpGen)
├── CMakeLists.txt              # Auto Zero-Python Pipeline สำหรับ CMake (x64 C++20)
└── build.bat                   # สคริปต์ Build คลิกเดียวด้วย MSVC (ไม่ต้องมี CMake หรือ Python)
```

---

## วิธีตั้งค่าก่อน Build

1. เข้า Dashboard (ธีม Obsidian `#09090b`) -> เลือก Application ของคุณ -> กดปุ่ม **`Copy C++ Init`**
2. เปิด [src/main.cpp](src/main.cpp) แล้วนำค่า `app_id`, `app_secret`, `version`, `api` มาวางใน `HIDE_STR(...)`:

```cpp
config.app_id                 = HIDE_STR("YOUR_APP_ID");
config.app_secret             = HIDE_STR("YOUR_APP_SECRET");
config.version                = HIDE_STR("1.0");
config.api                    = HIDE_STR("https://auth.lovecheat.qd.je");
```

> หมายเหตุ: `LoveAuth.lib` ในโปรเจกต์นี้บังคับ **HTTPS พอร์ต `443` + SPKI Pinning + Anti-Localhost** ในระดับไบนารี สำหรับการทดสอบบน `http://127.0.0.1:8080` ในเครื่องพัฒนา ให้ใช้โปรเจกต์พัฒนาในเครื่องแยก (`cpp-dev/` จาก repo หลัก) แทน

---

## วิธี Build (ไม่ต้องมี Python — อัตโนมัติทุกวิธี)

เมื่อ Build ไม่ว่าด้วยวิธีไหน ระบบจะทำให้ครบ 4 ขั้นตอนอัตโนมัติ:
1. เข้ารหัสไฟล์ใน `resources/manifest.json` ด้วย `LoveAuthPack.exe` เป็น **Zero-Magic RCDATA** (`.dat`, ไม่มี ASCII magic) -> ออก `resources/rx_key.local`
2. ฝัง Resource (`RT_RCDATA #101`) ลงใน `LoveAuthExample.exe`
3. คอมไพล์โค้ด C++20 ออก `LoveAuthExample.exe` + `LoveAuthExample.map`
4. สร้าง `LoveAuthExample.exe.vmp` อัตโนมัติผ่าน `LoveAuthVmpGen.exe` (และถ้าเครื่องมี `VMProtect_Con.exe` จะสั่งแพ็กเป็น `LoveAuthExample_vmp.exe` ให้อัตโนมัติ)

### วิธีที่ 1: ดับเบิลคลิก `build.bat` (ง่ายที่สุด)
- รัน [build.bat](build.bat) ได้ทันที (ขอแค่มี Visual Studio 2022/2026 C++ Build Tools)

### วิธีที่ 2: เปิดใน Visual Studio (`LoveAuthExample.sln`)
1. เปิด **`LoveAuthExample.sln`**
2. เลือก Configuration ด้านบนเป็น **`Release`** และ Platform เป็น **`x64`**
3. กด **`Ctrl + Shift + B`** เพื่อ Build

> หมายเหตุ: `LoveAuth.lib` คอมไพล์ด้วย **`Release | x64` (`/MD`)** กรุณาเลือก `Release | x64` เสมอ

### วิธีที่ 3: ใช้ CMake CLI
```powershell
set TrackFileAccess=false
cmake -B "%TEMP%\LoveAuthCppExBuild" -S . -A x64 "-DCMAKE_VS_GLOBALS=TrackFileAccess=false"
cmake --build "%TEMP%\LoveAuthCppExBuild" --config Release -- /p:TrackFileAccess=false
```

---

## การใช้งาน `if (LoveAuth::offset)` และ Encrypted RCDATA
```cpp
if (LoveAuth::offset) {
    uint64_t worldOffset = LoveAuth::offset["payload_offset"];
    uintptr_t worldAddr  = LoveAuth::offset.Address("payload_offset", moduleBase);

    LoveAuth::DataBuffer cfgBuf;
    if (LoveAuth::offset.LoadResource(101, cfgBuf, "rx")) {
        cfgBuf.Access([](const uint8_t* data, size_t len) {
            // ใช้งาน payload ที่ถอดรหัสเฉพาะตอนล็อกอินผ่านแล้ว
        });
        cfgBuf.Clear();
    }
}
```
> ให้นำค่า Key จากไฟล์ `resources/rx_key.local` (ที่สร้างตอน Build) และค่า offset ต่าง ๆ ไปกรอกในหน้า **Dashboard -> Server Variables** โดยเปิด **`Authed Only = YES`** และตั้งค่า **`Min Level`** ให้เหมาะกับระดับ License ของผู้ใช้ (เซิร์ฟเวอร์จะส่งให้เฉพาะ Session ที่ยืนยันตัวตนผ่านและมี `sub_level >= min_level` เท่านั้น)

---

## ฟีเจอร์ความปลอดภัยที่มีในตัว SDK & API v3
- **Zero-Magic Pure Binary Protocol v3.1 (`/api/v1/bin`):** ไม่มี ASCII magic (`LCAB`/`LCAF`/`LCRB`) บนสายสื่อสารหรือไฟล์; ใช้ ECDH P-256 + L1 S-box/PRNG + AES-256-GCM AEAD + RSA-PSS (SHA-256) Trailer Signature + Anti-Replay + ตรวจเวลา `±60s` + Blinded `OP_ERROR` (API JSON เก่าถูกปิดด้วย HTTP `426` โดยค่าเริ่มต้น และรองรับ HTTP `429 Retry-After` + `X-Request-Id` ผ่าน `LoveAuth::GetRetryAfterSeconds()` / `LoveAuth::GetLastRequestId()`)
- **WinHTTP Direct + Strict SSL/TLS 1.2/1.3 SPKI Pinning & Anti-Localhost:** บังคับ HTTPS พอร์ต `443` ผ่าน WinHTTP (`WINHTTP_ACCESS_TYPE_NO_PROXY`, ไม่ใช้ system proxy, ปิด redirect), ตรวจ `CERT_CHAIN_POLICY_SSL` + SPKI SHA-256 pinning, และบล็อก `localhost` / `127.0.0.0/8` / `[::1]` / Private IP / ไฟล์ `hosts` hijack
- **Server-Bound `LoveAuth::offset` Vault & Lease-Wrapped CDN Payloads:** เก็บ offset ด้วย `HashAsciiRt` + `VirtualLock` พร้อม `min_level` gating จากเซิร์ฟเวอร์; ไฟล์ขนาดใหญ่บน R2/CDN จะไม่ส่ง plaintext `decryption_key` แต่ส่ง `wrapped_key` ผูก `leaseKey` ให้ `LoveAuth::GetFile()` ถอดเปิด Zero-Magic container เข้า Masked RAM
- **Single Active Session & Watchdog:** เมื่อบัญชีมีการล็อกอินซ้อน Session เก่าจะถูกตัด (`401`) ทันที และ Session ที่หยุดอัปเดตเกิน Idle Timeout (ค่าเริ่มต้น `180s`) จะหมดอายุอัตโนมัติ
- **VMProtect Integration (`LoveAuthVmpGen.exe`):** จัดระดับ `ULTRA` / `VIRT` / `MUTATE` อัตโนมัติจากไฟล์ `.map`

> **สำคัญก่อนส่งมอบให้ลูกค้า:** ห้ามส่งโฟลเดอร์ `tools/`, `resources/rx_key.local`, ไฟล์ `.map`, ไฟล์ `.vmp`, หรือโฟลเดอร์ `cpp-dev/` ให้ผู้ใช้ปลายทาง — ส่งเฉพาะไบนารีที่แพ็กเสร็จแล้ว (`LoveAuthExample_vmp.exe`) เท่านั้น

---

## Links & Support
- **Gateway & Docs:** https://auth.lovecheat.qd.je/docs
- **Official Website:** https://lovecheatkub.rzxhub.com/
- **Discord Community:** https://discord.gg/8yyRKuN3qD
