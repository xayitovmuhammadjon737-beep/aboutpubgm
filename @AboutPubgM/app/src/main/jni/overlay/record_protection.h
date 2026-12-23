#pragma once

#include <atomic>

namespace Overlay {
    class RecordProtection {
    public:
        static void SetEnabled(bool enabled) {
            s_requested.store(enabled);
        }

        static bool IsEnabled() {
            return s_requested.load();
        }

        static bool IsApplied() {
            return s_applied.load();
        }

        static void SetApplied(bool applied) {
            s_applied.store(applied);
        }

        static bool NeedsSync() {
            return s_requested.load() != s_applied.load();
        }

    private:
        inline static std::atomic<bool> s_requested{false};
        inline static std::atomic<bool> s_applied{false};
    };

}
