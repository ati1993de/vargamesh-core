// Copyright (c) 2026 VargaMesh developers
// Distributed under the MIT software license.
#ifndef BITCOIN_RPC_VMESH_RATE_LIMIT_H
#define BITCOIN_RPC_VMESH_RATE_LIMIT_H

#include <util/time.h>

#include <algorithm>
#include <cstddef>
#include <map>
#include <mutex>
#include <string>

class VMeshRpcRateLimiter
{
public:
    using Time = SteadyClock::time_point;

    // Set only before HTTP handlers start. Keys must be authenticated users.
    void Configure(int rate)
    {
        std::lock_guard lock(m_mutex);
        m_rate = rate;
        m_buckets.clear();
    }

    bool Consume(const std::string& user, size_t cost, Time now)
    {
        std::lock_guard lock(m_mutex);
        if (m_rate == 0) return true;
        const double capacity{2.0 * m_rate};
        if (cost > capacity) return false;
        auto it = m_buckets.find(user);
        if (it == m_buckets.end()) {
            // Do not evict live users and thereby reset their rate limits.
            if (m_buckets.size() >= 4096) return false;
            it = m_buckets.emplace(user, Bucket{capacity, now}).first;
        }
        auto& bucket = it->second;
        if (now > bucket.updated) {
            const double seconds = std::chrono::duration<double>(now - bucket.updated).count();
            bucket.tokens = std::min(capacity, bucket.tokens + seconds * m_rate);
            bucket.updated = now;
        }
        if (bucket.tokens < static_cast<double>(cost)) return false;
        bucket.tokens -= static_cast<double>(cost);
        return true;
    }

private:
    struct Bucket {
        double tokens;
        Time updated;
    };
    std::mutex m_mutex;
    int m_rate{0};
    std::map<std::string, Bucket> m_buckets;
};

#endif // BITCOIN_RPC_VMESH_RATE_LIMIT_H
