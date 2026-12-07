// Copyright (c) 2026 VargaMesh developers
// Distributed under the MIT software license.

#ifndef BITCOIN_RPC_AUXPOW_TEMPLATE_CACHE_H
#define BITCOIN_RPC_AUXPOW_TEMPLATE_CACHE_H

#include <primitives/block.h>
#include <util/time.h>

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <map>
#include <utility>

/** RPC-only cache. The caller must serialize access and supply the active tip.
 *  The byte budget counts serialized templates, not exact heap usage.
 */
class AuxpowTemplateCache
{
public:
    using Time = SteadyClock::time_point;

    explicit AuxpowTemplateCache(size_t count_limit = 128,
                                 size_t byte_limit = 64 * 1024 * 1024)
        : m_count_limit{count_limit}, m_byte_limit{byte_limit}
    {
        assert(count_limit > 0);
    }

    bool Store(const uint256& hash, const CBlock& block, const uint256& tip,
               Time now, size_t bytes)
    {
        Prune(tip, now);
        if (block.hashPrevBlock != tip || bytes > m_byte_limit) return false;

        // Reissuing the same job must not evict an unrelated job.
        Erase(hash);
        while (m_entries.size() >= m_count_limit ||
               bytes > m_byte_limit - m_bytes) {
            const auto oldest = std::min_element(m_entries.begin(), m_entries.end(),
                [](const auto& a, const auto& b) {
                    return a.second.created < b.second.created;
                });
            Erase(oldest->first);
        }

        m_entries.emplace(hash, Entry{block, now, bytes});
        m_bytes += bytes;
        return true;
    }

    const CBlock* Find(const uint256& hash, const uint256& tip, Time now)
    {
        // Looking up a job at full capacity must never evict a live job.
        Prune(tip, now);
        const auto it = m_entries.find(hash);
        return it == m_entries.end() ? nullptr : &it->second.block;
    }

    void Erase(const uint256& hash)
    {
        const auto it = m_entries.find(hash);
        if (it == m_entries.end()) return;
        m_bytes -= it->second.bytes;
        m_entries.erase(it);
    }

private:
    struct Entry {
        CBlock block;
        Time created;
        size_t bytes;
    };

    void Prune(const uint256& tip, Time now)
    {
        for (auto it = m_entries.begin(); it != m_entries.end();) {
            if (it->second.block.hashPrevBlock != tip ||
                now - it->second.created >= std::chrono::minutes{15}) {
                m_bytes -= it->second.bytes;
                it = m_entries.erase(it);
            } else {
                ++it;
            }
        }
    }

    const size_t m_count_limit;
    const size_t m_byte_limit;
    size_t m_bytes{0};
    std::map<uint256, Entry> m_entries;
};

#endif // BITCOIN_RPC_AUXPOW_TEMPLATE_CACHE_H
