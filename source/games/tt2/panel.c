// Teen Titans 2: the Map page. See games/titans/map.h.
#define ONE_FILE                // a level is one room file
#define BASE   0x1BFB10         // the data block in the ROM
#define NFILE  98               // room files in its list
#define PLAYER 0x200E618        // pointer to the Titan being played
#define LEVEL_FILE 0x2007204    // pointer to the room file of the level
#define NEW_GAME(n) (!strcmp(n, "Level0"))
// 2 to 6, 18 to 22, 80 to 89 and 92 to 96 are the Titans' challenges, 7 to 14 the bosses, 30 to 73 the story
#define HAS_MAP(i) (((i) >= 2 && (i) <= 14) || ((i) >= 18 && (i) <= 22) || ((i) >= 30 && (i) <= 73) || ((i) >= 80 && (i) <= 89) || ((i) >= 92 && (i) <= 96))
#include <string.h>
static void place_name(const char *n, const char **a, const char **b);
#include "../titans/map.h"
// the names the game itself shows when a part begins
static const char *const names[NFILE] = {
    [7] = "The Doom Bomber", [8] = "The Chamber of Evil", [9] = "The Final Showdown", [10] = "Blast from the Past", [11] = "Titan Crusher",
    [12] = "Underground Rumble", [13] = "Mallah Mayhem", [14] = "Ape Assault", [30] = "Escape", [31] = "Rooftop Flight",
    [32] = "Rooftop Sabotage", [33] = "Street Assault", [34] = "Base Entrance", [35] = "Hidden Basement", [36] = "Return to Power",
    [37] = "Wall Crusher", [38] = "Ambush", [39] = "Fool's Calm", [40] = "Beneath the Streets", [41] = "Control Room",
    [42] = "Snaking Tunnels", [43] = "Raven's Lockup", [44] = "Long Passage", [45] = "Water Storage", [46] = "Enter the Docks",
    [47] = "Underground Storage", [48] = "Storage Hangar Tango", [49] = "Tug Boat Blues", [50] = "The Caged Beast", [51] = "Boat Workshop",
    [52] = "Urban Jungle", [53] = "Spider Monkey", [54] = "A Cut Above the Rest", [55] = "Warp to a Different Beat", [56] = "Lower Warehouse",
    [57] = "Warehouse Rooftops", [58] = "Down the Chimney", [59] = "The Spa of Immortality", [60] = "In Search of Justice", [61] = "Flight of Vengeance",
    [62] = "Final Pursuit", [63] = "Descent", [64] = "Brotherhood Cache", [65] = "Streets of Destruction", [66] = "Hidden Entrance",
    [67] = "Robin's Path", [68] = "Beast Boy's Path", [69] = "Raven's Path", [70] = "Cyborg's Path", [71] = "Starfire's Path",
    [72] = "Hall of Evil", [73] = "Unleash the Beast" };
static void place_name(const char *n, const char **a, const char **b) {
    static const char *const who[5] = { "BeastBoy", "Cyborg", "Raven", "Robin", "StarFire" }, *const full[5] = { "Beast Boy", "Cyborg", "Raven", "Robin", "Starfire" };
    static char s[16];
    if (names[level]) { *a = names[level]; return; }
    for (int i = 0; i < 5; i++) if (!strncmp(n, who[i], strlen(who[i]))) *b = full[i];
    snprintf(s, sizeof s, "Challenge %c", n[strlen(n) - 1]); *a = s;
}
const u8 panel_hue[3] = { 24, 148, 160 };       // the teal of the cover
