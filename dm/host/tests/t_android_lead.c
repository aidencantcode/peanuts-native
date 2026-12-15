// The early end of the game's fence wait (dm/gfx/vk_android/vka_lead.h; vka_exec.c DM_VK_SYNC_LEAD): the switch's values, the passes that fit the lead, the mark waited on
#include <stdio.h>
#include "../../gfx/vk_android/vka_lead.h"
static int fails;
#define CHECK(c, what) do { if (!(c)) { fails++; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, what); } } while (0)
int main(void) {
    CHECK(vka_lead_ms(0) == 0 && vka_lead_ms(-3) == 0, "off");
    CHECK(vka_lead_ms(1) == 4 && vka_lead_ms(2) == 2 && vka_lead_ms(12) == 12 && vka_lead_ms(99) == 12, "on, given and largest");
    // passes end at 0, 5, 10, 12, 13, 14 ms; a tick is 100 ns
    const uint64_t t[6] = {1000, 51000, 101000, 121000, 131000, 141000};
    CHECK(vka_lead_first(t, 6, 100, 4e6) == 2, "4 ms: the mark at 10 ms is the first one inside (its edge counts)");
    CHECK(vka_lead_first(t, 6, 100, 3.9e6) == 3, "3.9 ms: the mark at 12 ms");
    CHECK(vka_lead_first(t, 6, 100, 0.5e6) == 5, "a last pass longer than the lead: only the end");
    CHECK(vka_lead_first(t, 6, 100, 1e9) == 0, "a submission shorter than the lead: its first mark");
    CHECK(vka_lead_first(t, 1, 100, 4e6) == 0 && vka_lead_first(t, 0, 100, 4e6) == 0, "one mark or none");
    const uint64_t back[3] = {500, 900, 100};
    CHECK(vka_lead_first(back, 3, 100, 4e6) == 2, "marks out of order (a counter that wrapped): only the end");
    CHECK(vka_lead_mark_of(6, 3) == 2, "three passes before the end");
    CHECK(vka_lead_mark_of(6, 0) == -1 && vka_lead_mark_of(6, -1) == -1, "nothing fits, or nothing measured yet: the fence");
    CHECK(vka_lead_mark_of(3, 3) == -1 && vka_lead_mark_of(4, 3) == 0, "a submission with fewer marks than the lead took");
    if (fails) { printf("t_android_lead: %d failures\n", fails); return 1; }
    printf("t_android_lead: ok\n"); return 0;
}
