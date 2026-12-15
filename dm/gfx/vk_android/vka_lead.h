// DM_VK_SYNC_LEAD (vka_exec.c): how early the game's wait for a submission may end, counted in the submission's last render passes. Every pass end writes a GPU timestamp and the
// submission's end writes the last one; the marks of a finished submission say how many of its last passes take the lead together. Tested by dm/host/tests/t_android_lead.c
#pragma once
#include <stdint.h>
static inline int vka_lead_ms(int v) { return v <= 0 ? 0 : v == 1 ? 4 : v > 12 ? 12 : v; }   // the switch's value: 1 = on, 4 ms; 2 to 12 = that many ms
// t[0..n-1]: a finished submission's marks in order. The first mark that lies within lead_ns of the last one
static inline int vka_lead_first(const uint64_t *t, int n, double ns_per_tick, double lead_ns) {
    if (n < 2) return n ? n - 1 : 0;
    int m = n - 1;
    while (m > 0 && t[n - 1] >= t[m - 1] && (double)(t[n - 1] - t[m - 1]) * ns_per_tick <= lead_ns) m--;
    return m;
}
// The mark a submission of n marks is waited on, tail marks before its end (-1: none, wait for its fence)
static inline int vka_lead_mark_of(int n, int tail) { return tail > 0 && n - 1 - tail >= 0 ? n - 1 - tail : -1; }
