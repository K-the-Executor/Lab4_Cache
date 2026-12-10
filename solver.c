/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;
    int s = 0;
    int E = 0;
    int write_allocate;
    int policy = POLICY_RANDOM;
    int capacity[10];
    int candidate_s;
    int max_capacity;
    int low;
    int high;
    int middle;
    int fits;
    int i;
    int repetition;
    int lru_count = 0;
    int fifo_count = 0;
    int hit0;
    int hit1;
    uint32_t stride;
    uint32_t addr;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    for (candidate_s = 1; candidate_s <= 9; candidate_s++) {
        max_capacity = 16 << (9 - candidate_s);
        low = 0;
        high = max_capacity + 1;
        stride = 1u << (b + candidate_s);

        while (high - low > 1) {
            middle = low + (high - low) / 2;
            cache_flush();
            for (i = 0; i < middle; i++) {
                addr = (uint32_t)i * stride;
                cache_load(addr);
            }

            fits = 1;
            for (i = 0; i < middle; i++) {
                addr = (uint32_t)i * stride;
                if (!cache_load(addr)) {
                    fits = 0;
                    break;
                }
            }

            if (fits)
                low = middle;
            else
                high = middle;
        }
        capacity[candidate_s] = low;
    }

    s = 9;
    for (candidate_s = 1; candidate_s < 9; candidate_s++) {
        if (capacity[candidate_s] == capacity[candidate_s + 1]) {
            s = candidate_s;
            break;
        }
    }
    E = capacity[s];

    if (E > 1) {
        stride = 1u << (b + s);
        for (repetition = 0; repetition < 8; repetition++) {
            cache_flush();
            for (i = 0; i < E; i++)
                cache_load((uint32_t)i * stride);
            cache_load(0);
            cache_load((uint32_t)E * stride);
            hit0 = cache_load(0);

            cache_flush();
            for (i = 0; i < E; i++)
                cache_load((uint32_t)i * stride);
            cache_load(0);
            cache_load((uint32_t)E * stride);
            hit1 = cache_load(stride);

            if (hit0 && !hit1)
                lru_count++;
            if (!hit0 && hit1)
                fifo_count++;
        }

        if (lru_count == 8)
            policy = POLICY_LRU;
        else if (fifo_count == 8)
            policy = POLICY_FIFO;
    }

    report(b, s, E, policy, write_allocate);
}
