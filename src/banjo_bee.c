#include "modding.h"
#include "functions.h"
#include "variables.h"
#include "recomputils.h"
#include "recompconfig.h"

#define MESSAGE_DURATION 60

bool BeeFlyToggle = FALSE;
char BeeBanjoOn[64] = "BEE BANJO: ON";
char BeeBanjoOff[64] = "BEE BANJO: OFF";
int messageTimer = 0; 

// Hooks a function to initate the Bee Fly toggle
RECOMP_HOOK ("func_80295C14") void OnPlayerUpdate(void) {
    if (bakey_pressed(BUTTON_D_DOWN)) {
        if(BeeFlyToggle == FALSE) {
            coMusicPlayer_playMusic(COMUSIC_2B_DING_B, 28000);
            BeeFlyToggle = TRUE;
        } else {
            coMusicPlayer_playMusic(COMUSIC_2C_BUZZER, 28000);
            BeeFlyToggle = FALSE;
        }
        messageTimer = MESSAGE_DURATION;
    } 

    if (messageTimer > 0) {
        if (BeeFlyToggle == TRUE) {
            print_dialog_w_bg(20, DEFAULT_FRAMEBUFFER_HEIGHT - 160, (u8*)BeeBanjoOn);
        } else {
            print_dialog_w_bg(20, DEFAULT_FRAMEBUFFER_HEIGHT - 160, (u8*)BeeBanjoOff);
        }

        messageTimer--;
    }

    if (player_getTransformation() == TRANSFORM_1_BANJO && bs_getPrevState() == BS_BEE_FLY) {
        bs_setState(BS_WALK);
    }
}

// Hooks a function to intiate the Bee flying ability if active.
RECOMP_HOOK ("bsjump_update") void PlayerJumping(void) {
    if (player_getTransformation() == TRANSFORM_1_BANJO && BeeFlyToggle == TRUE) {
        bs_setState(BS_BEE_FLY);
    }
}
