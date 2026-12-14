/**
 * ============================================================================
 * LOVECHEATAUTH C++20 SDK - Standalone Example
 * ============================================================================
 * 1. Open Dashboard -> Select your App -> click "Copy C++ Init"
 * 2. Paste App ID and App Secret below inside HIDE_STR(...)
 * 3. Build Release x64 using:
 *      - build.bat (1-click)
 *      - LoveAuthExample.sln (Visual Studio, Release | x64)
 *      - CMakeLists.txt (CMake x64 Release)
 * ============================================================================
 */

#include "LoveAuth.h"
#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <windows.h>

namespace {
    // Compile-time literal obfuscation so your App ID / Secret / URL are never
    // stored as plain strings inside the compiled .exe
    template <size_t N, uint64_t Seed>
    struct HiddenLiteral {
        std::array<uint8_t, N> data{};
        consteval HiddenLiteral(const char(&s)[N]) noexcept {
            for (size_t i = 0; i < N; ++i) {
                uint64_t k = Seed + (i + 1) * 0x9E3779B97F4A7C15ULL;
                k = (k ^ (k >> 30)) * 0xBF58476D1CE4E5B9ULL;
                k ^= (k >> 31);
                data[i] = static_cast<uint8_t>(static_cast<uint8_t>(s[i]) ^ static_cast<uint8_t>(k & 0xFFU));
            }
        }
        std::string unlock() const {
            volatile uint64_t zb = 0;
            const uint64_t rtSeed = Seed ^ zb;
            volatile const uint8_t* vp = data.data();
            std::string out(N > 0 ? N - 1 : 0, '\0');
            for (size_t i = 0; i + 1 < N; ++i) {
                uint64_t k = rtSeed + (i + 1) * 0x9E3779B97F4A7C15ULL;
                k = (k ^ (k >> 30)) * 0xBF58476D1CE4E5B9ULL;
                k ^= (k >> 31);
                out[i] = static_cast<char>(vp[i] ^ static_cast<uint8_t>(k & 0xFFU));
            }
            return out;
        }
    };

    std::string Trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }
}

#define HIDE_STR(s) ([]() -> std::string { \
    static constexpr HiddenLiteral<sizeof(s), (0xA519E377ULL ^ (static_cast<uint64_t>(__LINE__) * 0x94D049BB133111EBULL) ^ (static_cast<uint64_t>(__COUNTER__ + 1) * 0xBF58476D1CE4E5B9ULL))> _h(s); \
    return _h.unlock(); \
}())

int main() {
    SetConsoleTitleA(HIDE_STR("LOVECHEATAUTH C++ Example").c_str());
    std::cout << HIDE_STR("==================================================\n");
    std::cout << HIDE_STR("  LOVECHEATAUTH C++20 SDK Example (Protocol v2.2)\n");
    std::cout << HIDE_STR("==================================================\n");

    // 1. Run Anti-Debug & Evasion Checks
    auto sec = LoveAuth::RunSecurityChecksDetailed();
    if (!sec) {
        std::cout << HIDE_STR("[!] ") << sec.message << "\n";
        for (const auto& item : sec.findings) {
            std::cout << HIDE_STR("    - ") << item << "\n";
        }
        return 1;
    }

    // 2. Configure SDK (replace values with "Copy C++ Init" from Dashboard)
    LoveAuth::Config config;
    config.app_id                 = HIDE_STR("YOUR_APP_ID");
    config.app_secret             = HIDE_STR("YOUR_APP_SECRET");
    config.version                = HIDE_STR("1.0");
    config.api                    = HIDE_STR("https://auth.lovecheat.qd.je");
    config.enforce_integrity      = false; // Set true + fill App Hash in Dashboard
    config.enable_tls_pinning     = true;  // Blocks Fiddler / mitmproxy / forged CAs
    config.enable_watchdog        = true;  // Background integrity + session heartbeat

    std::cout << HIDE_STR("[*] Connecting to Auth Gateway...\n");
    if (!LoveAuth::Init(config)) {
        if (LoveAuth::IsMaintenance()) {
            std::cout << HIDE_STR("[!] Maintenance: ") << LoveAuth::GetLastError() << "\n";
        } else if (LoveAuth::IsUpdateRequired()) {
            std::cout << HIDE_STR("[!] Update required -> v") << LoveAuth::GetLatestVersion()
                      << HIDE_STR(" | ") << LoveAuth::GetDownloadUrl() << "\n";
        } else {
            std::cout << HIDE_STR("[!] Init failed: ") << LoveAuth::GetLastError() << "\n";
        }
        return 1;
    }
    std::cout << HIDE_STR("[+] Connected! HWID: ") << LoveAuth::GetHWID().substr(0, 16) << "...\n\n";

    // 3. Authenticate User
    std::cout << HIDE_STR("[1] License Key\n[2] Login (Username + Password)\n[3] Register (User + Pass + Key)\nSelect: ");
    std::string choiceStr;
    std::getline(std::cin, choiceStr);
    choiceStr = Trim(choiceStr);

    LoveAuth::AuthResult auth;
    if (choiceStr == "2") {
        std::string user, pass;
        std::cout << HIDE_STR("Username: ");
        std::getline(std::cin, user);
        std::cout << HIDE_STR("Password: ");
        std::getline(std::cin, pass);
        auth = LoveAuth::Login(Trim(user), Trim(pass));
    } else if (choiceStr == "3") {
        std::string user, pass, key;
        std::cout << HIDE_STR("Username: ");
        std::getline(std::cin, user);
        std::cout << HIDE_STR("Password: ");
        std::getline(std::cin, pass);
        std::cout << HIDE_STR("License Key: ");
        std::getline(std::cin, key);
        auth = LoveAuth::Register(Trim(user), Trim(pass), Trim(key));
    } else {
        std::string key;
        std::cout << HIDE_STR("License Key: ");
        std::getline(std::cin, key);
        auth = LoveAuth::LicenseLogin(Trim(key));
    }

    if (!auth || auth.auth_proof.empty()) {
        std::cout << HIDE_STR("\n[-] Authentication failed: ") << auth.message << "\n";
        LoveAuth::Shutdown();
        return 1;
    }

    std::cout << HIDE_STR("\n[+] Authenticated successfully!\n");
    std::cout << HIDE_STR("    User / Key  : ") << auth.user.username << "\n";
    std::cout << HIDE_STR("    Access Tier : Level ") << auth.user.level << "\n";
    std::cout << HIDE_STR("    Time Left   : ") << LoveAuth::GetFormattedTimeLeft() << "\n";

    // 4. Fetch Encrypted Server Variables (only accessible when authed)
    auto vars = LoveAuth::GetAllVariables();
    if (!vars.empty()) {
        std::cout << HIDE_STR("[+] Synced ") << vars.size() << HIDE_STR(" server variable(s).\n");
    }

    // 5. Fetch Protected Binary Payload directly into RAM (zero disk write)
    // auto payload = LoveAuth::FetchProtectedPayload("your_file_id");
    // if (payload) {
    //     std::cout << "[+] Payload bytes in RAM: " << payload.size << "\n";
    // }

    // 6. Verify Protocol v2.2 Heartbeat, Detached RSA auth_proof, ECDH Rekey & Watchdog Health
    auto hb = LoveAuth::Heartbeat();
    if (hb && hb.authed && !hb.auth_proof.empty() && LoveAuth::IsWatchdogHealthy()) {
        if (LoveAuth::RekeySession()) {
            std::cout << HIDE_STR("[+] Forward-secret session key rotated via ECDH P-256.\n");
        }
        LoveAuth::Log(HIDE_STR("Client started cleanly (Protocol v2.2)"));
        std::cout << HIDE_STR("[+] Session, RSA Proof & Watchdog healthy. Application unlocked!\n");
    }

    // Put your main application logic here...

    LoveAuth::Shutdown();
    return 0;
}
