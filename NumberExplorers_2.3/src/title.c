#include "scene_internal.h"

/* Original Number Picnic title; only the release label follows the current game. */
void scene_title(App *a) {
    ui_panel(a, 345, 47, 590, 258, CREAM);
    ui_text(a, "369 PARTY", 640, 66, 68, PLUM, true);
    ui_round(a, 477, 166, 326, 39, 18, LAVENDER);
    ui_text(a, "NUMBER PICNIC", 640, 174, 20, PLUM, true);
    const int ids[] = {0, 4, 1, 5, 6, 7};
    for (int i = 0; i < 6; i++)
        ui_avatar(a, ids[i], 57 + i * 198, 342, 180, i == 0, true);
    ui_panel(a, 395, 570, 490, 80, CREAM);
    ui_text(a, "Press any key or click to start", 640, 594, 22, PLUM, true);
    ui_text(a, SAY(a, "버전 2.3", "VERSION 2.3"), 640, 671, 16, MUTED, true);
}
