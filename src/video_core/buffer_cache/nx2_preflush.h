// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace VideoCommon {

static inline void PreflushBump(std::atomic<std::uint64_t>& c) noexcept {
    c.fetch_add(1, std::memory_order_relaxed);
}

struct PreflushStats {
    std::atomic<std::uint64_t> preflush_hits{0};
    std::atomic<std::uint64_t> preflush_waits{0};
    std::atomic<std::uint64_t> preflush_stale{0};
    std::atomic<std::uint64_t> preflush_partial{0};
    std::atomic<std::uint64_t> preflush_cpu_dirty{0};
    std::atomic<std::uint64_t> preflush_lost_race{0};
    std::atomic<std::uint64_t> preflush_other_slice{0};
    std::atomic<std::uint64_t> preflush_dropped_disjoint{0};
    std::atomic<std::uint64_t> preflush_throttled{0};
    std::atomic<std::uint64_t> preflush_no_slot{0};
    std::atomic<std::uint64_t> preflush_record_skipped{0};
    std::atomic<std::uint64_t> preflush_cancelled_by_sync{0};
    std::atomic<std::uint64_t> pages_expired{0};
    std::atomic<std::uint64_t> promote_failed_pool_full{0};
    std::atomic<std::uint64_t> preflush_out_of_range{0};
    std::atomic<std::uint64_t> preflush_renderpass_ends{0};
    std::atomic<std::uint64_t> preflush_miss_not_yet_recorded{0};
    std::atomic<std::uint64_t> preflush_download_wait_ns{0};
    std::atomic<std::uint64_t> preflush_invalidations_by_delete{0};
    std::atomic<std::uint64_t> preflush_invalidations_by_write{0};
    std::atomic<std::uint64_t> preflush_invalidations_by_write_valid_dropped{0};
    std::atomic<std::uint64_t> preflush_verify_mismatch{0};
    std::atomic<std::uint64_t> preflush_try_consume_lock_held_ns{0};
};

struct PreflushStagingSlot {
    std::uint32_t write_epoch = 0;
    std::uint64_t signal_tick = 0;
    std::uint32_t offset = 0;
    std::uint32_t size = 0;
    std::uint32_t cpu_readers = 0;
    bool queued = false;
    bool valid = false;
};

struct PreflushHotPageState {
    std::uint32_t phys_page = 0;
    std::uint32_t write_epoch = 0;
    PreflushStagingSlot slots[2]{};
    std::uint8_t latest_slot = 0;
    std::uint64_t last_read_frame = 0;
};

struct PreflushQueuedCopy {
    std::uint32_t page = 0;
    std::uint8_t slot_idx = 0;
};

struct PreflushCandidate {
    std::uint32_t hits = 0;
    std::uint64_t first_frame = 0;
};

} // namespace VideoCommon
