/* Run from an empty scratch directory. No real game save is used. */
#include "shiningsource/runtime.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

const char *ss_flash_get_path(void) { return "fixture.sav"; }

int main(void) {
    uint8_t active[0x4B0], flash[sizeof active];
    uint16_t tabs = 2, saved;
    memset(active, 0x31, sizeof active);
    assert(!ss_qol_stash() && !ss_qol_town_spawn());
    ss_qol_stash_load(active, sizeof active);
    ss_qol_stash_tabs_sync(&tabs);
    ss_qol_set_town_spawn(1);
    assert(!ss_qol_stash() && tabs == 2 && active[0] == 0x31);
    ss_qol_set_stash(1);
    ss_qol_keys(0);
    assert(tabs == 5 && active[0] == 0);
    active[0] = 0x77;
    memcpy(flash, active, sizeof flash);
    saved = tabs;
    ss_qol_stash_tabs_before_flash_save(&saved);
    ss_qol_stash_before_flash_save(flash, sizeof flash);
    assert(saved == 2 && flash[0] == 0x31 && active[0] == 0x77);
    ss_qol_set_stash(0);
    ss_qol_keys(0);
    assert(tabs == 2 && active[0] == 0x31);
    memset(active, 0x52, sizeof active);
    ss_qol_stash_load(active, sizeof active);
    ss_qol_set_stash(1);
    ss_qol_keys(0);
    assert(active[0] == 0x77);
    ss_qol_set_stash(0);
    ss_qol_keys(0);
    assert(active[0] == 0x52);
    puts("Stash and town toggles independent, personal inventories preserved");
    return 0;
}
