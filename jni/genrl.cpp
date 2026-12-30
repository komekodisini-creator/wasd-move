#include <mod/amlmod.h>
#include <stdint.h>

MYMOD(net.contoh.genrlfix, GenrlFix, 1.0, Contoh)

static bool muted[64];
static int shots[64];
static int ready = 0;
static void* (*FindPlayerPed)(int);

// API buat Lua
extern "C" __attribute__((visibility("default"))) int genrl_ready() { return ready; }
extern "C" __attribute__((visibility("default"))) void genrl_mute(int w, int on) {
    if (w >= 0 && w < 64) muted[w] = on != 0;
}
extern "C" __attribute__((visibility("default"))) int genrl_shots(int w) {
    return (w >= 0 && w < 64) ? shots[w] : 0;
}

DECL_HOOKv(WeaponFire, void* self, int weapon, void* entity, int event) {
    // cuma tembakan player sendiri, suara orang lain tetap asli
    if (weapon >= 0 && weapon < 64 && entity && entity == FindPlayerPed(0)) {
        shots[weapon]++;
        if (muted[weapon]) return;
    }
    WeaponFire(self, weapon, entity, event);
}

ON_MOD_LOAD() {
    void* game = aml->GetLibHandle("libGTASA.so");
    if (!game) return;
    FindPlayerPed = (void* (*)(int))aml->GetSym(game, "_Z13FindPlayerPedi");
    uintptr_t fire = aml->GetSym(game, "_ZN20CAEWeaponAudioEntity10WeaponFireE11eWeaponTypeP9CPhysicali");
    if (FindPlayerPed && fire) {
        HOOK(WeaponFire, fire);
        ready = 1;
    }
}
