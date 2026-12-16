#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

#if defined(_MSC_VER) && !defined(LOVE_AUTH_NO_AUTOLINK)
    #pragma comment(lib, "LoveAuth.lib")
    #pragma comment(lib, "winhttp.lib")
    #pragma comment(lib, "bcrypt.lib")
    #pragma comment(lib, "crypt32.lib")
    #pragma comment(lib, "user32.lib")
#endif

namespace LoveAuth {

    struct Config {
        std::string app_id;
        std::string app_secret;
        std::string version;
        std::string api;
        bool enforce_integrity = false;
        bool ignore_ssl_errors = false;
        bool enable_tls_pinning = true;
        std::vector<std::string> tls_pins;
        bool enable_watchdog = true;
        uint32_t watchdog_interval_ms = 2000;
        uint32_t heartbeat_interval_ms = 30000;
        bool auto_rekey = true;
        bool auto_terminate_on_tamper = true;
    };

    using TamperCallback = void(*)(const char* reason);

    struct UserInfo {
        std::string username;
        uint64_t expires_at = 0;
        uint64_t seconds_left = 0;
        int level = 0;
        std::string hwid;
    };

    class Client;
    class DataBuffer;

    class Offsets {
    public:
        explicit operator bool() const noexcept;
        bool operator()(const std::string& name) const noexcept;
        bool Ready() const noexcept;

        bool Sync(const std::string& prefix = "");
        bool Has(const std::string& name) const noexcept;
        uint64_t Get(const std::string& name, uint64_t fallback = 0) const noexcept;
        uint64_t operator[](const std::string& name) const noexcept;
        uintptr_t Address(const std::string& name, uintptr_t module_base) const noexcept;
        std::string Text(const std::string& name) const;
        size_t Count() const noexcept;

        bool LoadData(
            uint32_t id,
            const uint8_t* input,
            size_t len,
            DataBuffer& out,
            const std::string& key_name = "rx"
        ) const;
        bool LoadResource(
            uint32_t res_id,
            DataBuffer& out,
            const std::string& key_name = "rx"
        ) const;
        void Clear() noexcept;

        template <typename Fn>
        bool Invoke(Fn&& fn) const {
            if (!Ready()) return false;
            fn(*this);
            return true;
        }

        template <typename Fn>
        bool With(const std::string& name, Fn&& fn) const {
            if (!Ready() || !Has(name)) return false;
            const uint64_t val = Get(name, 0);
            if (val == 0) return false;
            fn(val);
            return true;
        }

    private:
        friend class Client;
        friend struct OffsetBootstrap;
        constexpr explicit Offsets(bool is_global) noexcept
            : m_owner(nullptr), m_global(is_global) {}
        void Bind(void* owner) noexcept { m_owner = owner; }

        void* m_owner = nullptr;
        bool m_global = false;
    };

    class DataBuffer {
    public:
        DataBuffer();
        ~DataBuffer();
        DataBuffer(const DataBuffer&) = delete;
        DataBuffer& operator=(const DataBuffer&) = delete;
        DataBuffer(DataBuffer&& other) noexcept;
        DataBuffer& operator=(DataBuffer&& other) noexcept;

        bool Empty() const noexcept;
        size_t Size() const noexcept;
        void Clear() noexcept;

        template <typename Fn>
        bool Access(Fn&& fn) const {
            std::vector<uint8_t> tmp;
            if (!CopyOut(tmp)) return false;
            fn(tmp.data(), tmp.size());
            ReleaseTemp(tmp);
            return true;
        }

    private:
        friend class Client;
        void Set(const uint8_t* data, size_t len);
        bool CopyOut(std::vector<uint8_t>& out) const;
        static void ReleaseTemp(std::vector<uint8_t>& buf) noexcept;

        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };

    struct FileResult {
        bool success = false;
        std::string message;
        std::string id;
        std::string name;
        uint32_t level = 0;
        size_t size = 0;
        std::string checksum;
        DataBuffer content;
        std::string download_url;

        explicit operator bool() const noexcept { return success; }
    };

    struct ProtectedPayload {
        bool success = false;
        std::string message;
        std::string name;
        std::string hash;
        std::string decryption_key;
        size_t size = 0;
        std::vector<uint8_t> data;

        explicit operator bool() const { return success; }
    };

    struct AuthResult {
        bool success = false;
        std::string message;
        UserInfo user;

        explicit operator bool() const { return success; }
    };

    struct SessionInfo {
        bool success = false;
        bool authed = false;
        std::string message;
        std::string session_token;
        uint64_t session_expires_at = 0;
        uint64_t session_time_left = 0;
        UserInfo user;

        explicit operator bool() const { return authed; }
    };

    struct HeartbeatInfo {
        bool success = false;
        bool active = false;
        bool authed = false;
        bool revoked = false;
        bool rekey_recommended = false;
        uint32_t rekey_count = 0;
        uint64_t server_time = 0;
        uint64_t session_time_left = 0;
        std::string message;
        UserInfo user;

        explicit operator bool() const { return success && active && !revoked; }
    };

    // Global API
    bool Init(const Config& config);
    bool Init(
        const std::string& app_id,
        const std::string& app_secret,
        const std::string& version = "",
        const std::string& api = "",
        bool enforce_integrity = false
    );

    AuthResult LicenseLogin(const std::string& license_key);
    AuthResult Login(const std::string& username, const std::string& password);
    AuthResult Register(const std::string& username, const std::string& password, const std::string& license_key);

    SessionInfo CheckSession();
    HeartbeatInfo Heartbeat();
    bool RekeySession();
    bool SyncOffsets(const std::string& prefix = "");
    std::string GetTextSectionHash();
    bool IsAuthed();
    bool Ping();

    std::string GetVariable(const std::string& var_key);
    std::map<std::string, std::string> GetAllVariables();
    std::vector<uint8_t> DownloadFile(const std::string& file_id);
    ProtectedPayload FetchProtectedPayload(const std::string& file_id);
    FileResult GetFile(const std::string& file_id);
    bool OpenPackage(
        const std::vector<uint8_t>& data,
        const std::string& key,
        DataBuffer& out,
        uint32_t* out_level = nullptr
    );
    bool Log(const std::string& message);
    bool RunSecurityChecks();

    UserInfo GetUser();
    std::string GetHWID();
    std::string GetSessionToken();
    std::string GetLastError();
    std::string GetLastRequestId();
    uint32_t GetRetryAfterSeconds();
    uint64_t GetSecondsLeft();
    std::string GetFormattedTimeLeft();

    std::string GetLatestVersion();
    std::string GetDownloadUrl();
    bool IsUpdateRequired();
    bool IsMaintenance();

    bool StartWatchdog();
    void StopWatchdog();
    bool IsWatchdogHealthy();
    void SetTamperCallback(TamperCallback cb);
    void Shutdown();

    extern Offsets offset;

    // Multi-instance Client
    class Client {
    public:
        Offsets offset;

        explicit Client(const Config& config);
        Client(
            const std::string& app_id,
            const std::string& app_secret,
            const std::string& version = "",
            const std::string& api = ""
        );
        ~Client();

        Client(const Client&) = delete;
        Client& operator=(const Client&) = delete;
        Client(Client&&) noexcept;
        Client& operator=(Client&&) noexcept;

        bool Initialize(bool enforce_integrity = false);
        AuthResult Register(const std::string& username, const std::string& password, const std::string& license_key);
        AuthResult Login(const std::string& username, const std::string& password);
        AuthResult LicenseOnly(const std::string& license_key);
        AuthResult LicenseLogin(const std::string& license_key);
        bool Ping();
        SessionInfo CheckSession();
        HeartbeatInfo Heartbeat();
        bool RekeySession();
        bool SyncOffsets(const std::string& prefix = "");
        std::string GetTextSectionHash() const;
        bool IsAuthed() const;

        std::string FetchVariable(const std::string& var_key);
        std::map<std::string, std::string> FetchAllVariables();
        std::vector<uint8_t> DownloadFile(const std::string& file_id);
        ProtectedPayload FetchProtectedPayload(const std::string& file_id);
        FileResult GetFile(const std::string& file_id);
        static bool OpenPackage(
            const std::vector<uint8_t>& data,
            const std::string& key,
            DataBuffer& out,
            uint32_t* out_level = nullptr
        );
        bool SendLog(const std::string& log_message);

        void SetIgnoreSslErrors(bool ignore);
        bool StartWatchdog();
        void StopWatchdog();
        bool IsWatchdogHealthy() const;
        void SetTamperCallback(TamperCallback cb);

        const std::string& GetHWID() const;
        const std::string& GetSessionToken() const;
        const AuthResult& GetLastResponse() const;
        const std::string& GetLastRequestId() const;
        uint32_t GetRetryAfterSeconds() const;
        UserInfo GetUser() const;
        uint64_t GetSecondsLeft() const;
        std::string GetFormattedTimeLeft() const;

        const std::string& GetLatestVersion() const;
        const std::string& GetDownloadUrl() const;
        bool IsUpdateRequired() const;
        bool IsMaintenance() const;

    private:
        friend struct OffsetBootstrap;
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

} // namespace LoveAuth
