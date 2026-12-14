# LOVECHEATAUTH — Standalone C++20 SDK Example

ตัวอย่างโปรเจกต์ C++20 แบบสำเร็จรูป (**Self-Contained**) สำหรับเชื่อมต่อกับระบบ **LOVECHEATAUTH** — สามารถดาวน์โหลดโฟลเดอร์ `cpp-example` นี้หรือนำไปขึ้น GitHub แยกเป็น Repository ให้ลูกค้า/นักพัฒนาโหลดไป Build ได้ทันทีโดยไม่ต้องพึ่งไลบรารีภายนอก (No OpenSSL / No libcurl / No vcpkg DLLs)

---

## โครงสร้างไฟล์

```text
cpp-example/
├── include/LoveAuth.h       # Public SDK Header (MSVC auto-link ready)
├── lib/LoveAuth.lib         # Static Library (Release x64, Windows Native CNG + WinINet)
├── src/main.cpp             # โค้ดตัวอย่างครบ: Init, License/Login/Register, Vars, Payload, Watchdog
├── LoveAuthExample.sln      # โปรเจกต์ Visual Studio (Release | x64)
├── LoveAuthExample.vcxproj  # Visual Studio Project Config
├── CMakeLists.txt           # สำหรับผู้ใช้ CMake (x64 C++20)
└── build.bat                # สคริปต์ Build คลิกเดียวด้วย MSVC (ไม่ต้องมี CMake)
```

---

## วิธีตั้งค่าก่อน Build

1. เข้า Dashboard -> เลือก Application ของคุณ -> กดปุ่ม **`Copy C++ Init`**
2. เปิด [src/main.cpp](src/main.cpp) แล้วนำค่า `app_id`, `app_secret`, `version`, `api` มาวางใน `HIDE_STR(...)`:

```cpp
config.app_id     = HIDE_STR("YOUR_APP_ID");
config.app_secret = HIDE_STR("YOUR_APP_SECRET");
config.version    = HIDE_STR("1.0");
config.api        = HIDE_STR("https://auth.lovecheat.qd.je");
```

---

## วิธี Build (เลือกวิธีที่สะดวกได้เลย)

### วิธีที่ 1: ดับเบิลคลิก `build.bat` (ง่ายที่สุด)
- รัน `build.bat` ได้ทันที (ขอแค่มี Visual Studio 2022/2026 C++ Build Tools ไม่จำเป็นต้องลง CMake)
- จะได้ไฟล์ **`LoveAuthExample.exe`** ในโฟลเดอร์นี้พร้อมรันทันที

### วิธีที่ 2: เปิดใน Visual Studio (`LoveAuthExample.sln`)
1. เปิด **`LoveAuthExample.sln`**
2. เลือก Configuration ด้านบนเป็น **`Release`** และ Platform เป็น **`x64`**
3. กด **`Ctrl + Shift + B`** เพื่อ Build

> หมายเหตุ: `LoveAuth.lib` คอมไพล์ด้วย **`Release | x64` (`/MD`)** กรุณาเลือก `Release | x64` เสมอ

### วิธีที่ 3: ใช้ CMake CLI
```powershell
cmake -B build -S . -A x64
cmake --build build --config Release
```

---

## ฟีเจอร์ความปลอดภัยที่มีในตัว SDK (Protocol v2.2)
- **Strict Protocol v2.2 (ECDH P-256 + `client_proof` HMAC + AES-256-GCM AEAD + RSA-2048):** พิสูจน์ `app_secret` ตั้งแต่ `/api/v1/init` ผูก AAD `app_id|nonce|hwid`, ±60s timestamp window, single-use nonce, monotonic `seq`, `req_action`/`app_id` binding และ detached RSA `auth_proof` / `vars_proof` (`vars_hash`)
- **DPAPI RAM Sealing (`CryptProtectMemory`):** เข้ารหัส session key และ `secret_hash` ในหน่วยความจำ และล้าง `app_secret` ทันทีหลัง init
- **TLS SPKI + Hostname Pinning:** ตรวจ `CertVerifyCertificateChainPolicy` + Public Key Pinning พร้อมบังคับ `INTERNET_OPEN_TYPE_DIRECT` ป้องกัน Fiddler / Charles / mitmproxy / WinINet system proxy
- **Native Anti-Debug, IAT Guard & Watchdog:** PEB Export Hashing, Direct Syscall, HWBP/Debug flags detection, Inline + Win11 IAT Hook detection, `GetTextSectionHash()`, `Heartbeat()` single-active-session kill-switch และ Forward-Secret ECDH `RekeySession()` อัตโนมัติ (จำกัด 100 ครั้ง/เซสชัน)

---

## Links & Support
- **Gateway & Docs:** https://auth.lovecheat.qd.je/docs
- **Official Website:** https://lovecheatkub.rzxhub.com/
- **Discord Community:** https://discord.gg/8yyRKuN3qD
