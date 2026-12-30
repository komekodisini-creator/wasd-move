#include <mod/amlmod.h>
#include <mod/logger.h>
#include <stdint.h>

MYMOD(net.contoh.wasdmove, WASDMove, 1.0, Contoh)

#define DEADZONE 30

static int16_t Digital(int16_t v) {
    if (v > DEADZONE) return 128;
    if (v < -DEADZONE) return -128;
    return 0;
}

DECL_HOOK(int16_t, WalkLR, void* pad) {
    return Digital(WalkLR(pad));
}

DECL_HOOK(int16_t, WalkUD, void* pad) {
    return Digital(WalkUD(pad));
}

ON_MOD_LOAD() {
    void* game = aml->GetLibHandle("libGTASA.so");
    if (!game) return;

    uintptr_t lr = aml->GetSym(game, "_ZN4CPad19GetPedWalkLeftRightEv");
    uintptr_t ud = aml->GetSym(game, "_ZN4CPad16GetPedWalkUpDownEv");

    if (lr) { HOOK(WalkLR, lr); }
    if (ud) { HOOK(WalkUD, ud); }
}
