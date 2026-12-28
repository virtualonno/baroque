/* Item definitions, indexed by class and then by the low byte of the key minus one. */
#include "baroque/brq_items.h"

/* The two text offsets select name and description in the menu bank.
 * First four weights: frequency by depth group. Last four: probability
 * of starting identified, with 256 meaning always. */
typedef struct BrqItemRates {
    Uint16 text[2];
    Uint16 weights[8];
} BrqItemRates;

typedef struct BrqTargetItem {
    BrqItemRates rates;
    Uint16 target;
} BrqTargetItem;

/* Class 0x01: 29 entries. */
BrqItemRates g_item0101 = { { 0x059c, 0x05a4 }, { 0, 18, 6, 1, 256, 250, 250, 250 } };
BrqLevelWeight g_item0101Levels[3] = { { 0, 8 }, { 0xfffe, 4 }, { 0xffff, 4 } };
Uint16 g_item0101Targets[8] = { 0, 0, 3, 15, 2, 0, 20, 0 };
BrqItemRates g_item0102 = { { 0x05b2, 0x05ba }, { 84, 25, 22, 10, 256, 256, 256, 256 } };
BrqLevelWeight g_item0102Levels[3] = { { 1, 3 }, { 0, 10 }, { 0xffff, 3 } };
Uint16 g_item0102Targets[8] = { 0, 0, 4, 10, 2, 0, 0, 0 };
BrqItemRates g_item0103 = { { 0x05c4, 0x05cc }, { 39, 13, 18, 23, 256, 254, 254, 254 } };
BrqLevelWeight g_item0103Levels[3] = { { 1, 2 }, { 0, 11 }, { 0xffff, 3 } };
Uint16 g_item0103Targets[8] = { 0, 0, 5, 15, 3, 0, 0, 0 };
BrqItemRates g_item0104 = { { 0x05da, 0x05e2 }, { 11, 2, 14, 25, 256, 254, 254, 254 } };
BrqLevelWeight g_item0104Levels[4] = { { 1, 2 }, { 0, 9 }, { 0xffff, 1 }, { 0xfffe, 4 } };
Uint16 g_item0104Targets[8] = { 0, 0, 6, 28, 3, 0, 0, 0 };
BrqItemRates g_item0105 = { { 0x06b8, 0x06c0 }, { 0, 19, 15, 3, 256, 254, 254, 254 } };
BrqLevelWeight g_item0105Levels[4] = { { 1, 3 }, { 0, 11 }, { 0xffff, 1 }, { 0xfffe, 1 } };
Uint16 g_item0105Targets[8] = { 1, 0, 4, 12, 2, 0, 2, 0 };
BrqItemRates g_item0106 = { { 0x06ce, 0x06d6 }, { 0, 19, 15, 5, 256, 254, 254, 254 } };
BrqLevelWeight g_item0106Levels[4] = { { 1, 3 }, { 0, 10 }, { 0xffff, 2 }, { 0xfffe, 1 } };
Uint16 g_item0106Targets[8] = { 2, 0, 4, 12, 2, 0, 2, 0 };
BrqItemRates g_item0107 = { { 0x06e4, 0x06ec }, { 0, 5, 10, 2, 256, 254, 254, 254 } };
BrqLevelWeight g_item0107Levels[4] = { { 1, 3 }, { 0, 10 }, { 0xffff, 2 }, { 0xfffe, 1 } };
Uint16 g_item0107Targets[8] = { 4, 0, 4, 12, 2, 0, 2, 0 };
BrqItemRates g_item0108 = { { 0x06fa, 0x0702 }, { 13, 16, 10, 6, 256, 250, 250, 250 } };
BrqLevelWeight g_item0108Levels[3] = { { 2, 1 }, { 1, 3 }, { 0, 12 } };
Uint16 g_item0108Targets[8] = { 0, 0, 4, 12, 3, 20, 0, 0 };
BrqItemRates g_item0109 = { { 0x0712, 0x071a }, { 18, 15, 10, 6, 256, 250, 250, 250 } };
BrqLevelWeight g_item0109Levels[3] = { { 2, 1 }, { 1, 3 }, { 0, 12 } };
Uint16 g_item0109Targets[8] = { 0, 0, 4, 12, 3, 20, 0, 0 };
BrqItemRates g_item010a = { { 0x072a, 0x0732 }, { 18, 15, 10, 6, 256, 250, 250, 250 } };
BrqLevelWeight g_item010aLevels[2] = { { 1, 3 }, { 0, 13 } };
Uint16 g_item010aTargets[8] = { 0, 0, 4, 12, 2, 3, 0, 0 };
BrqItemRates g_item010b = { { 0x073e, 0x0746 }, { 20, 15, 10, 6, 256, 250, 250, 250 } };
BrqLevelWeight g_item010bLevels[3] = { { 2, 1 }, { 1, 2 }, { 0, 13 } };
Uint16 g_item010bTargets[8] = { 0, 0, 3, 30, 4, 30, 0, 0 };
BrqItemRates g_item010c = { { 0x075c, 0x0764 }, { 0, 10, 10, 5, 256, 240, 230, 200 } };
BrqLevelWeight g_item010cLevels[2] = { { 0, 8 }, { 0xffff, 8 } };
Uint16 g_item010cTargets[8] = { 0, 0, 2, 0, 5, 0xffd8, 25, 0 };
BrqItemRates g_item010d = { { 0x060c, 0x0612 }, { 0, 2, 4, 10, 256, 180, 230, 230 } };
BrqLevelWeight g_item010dLevels[3] = { { 1, 2 }, { 0, 8 }, { 0xffff, 6 } };
Uint16 g_item010dTargets[8] = { 0, 0, 1, 10, 5, 0, 10, 0 };
BrqItemRates g_item010e = { { 0x062e, 0x0636 }, { 15, 1, 5, 10, 256, 180, 250, 250 } };
BrqLevelWeight g_item010eLevels[3] = { { 1, 4 }, { 0, 8 }, { 0xffff, 4 } };
Uint16 g_item010eTargets[8] = { 0, 0, 3, 0, 6, 0, 0, 0 };
BrqItemRates g_item010f = { { 0x064a, 0x0652 }, { 7, 1, 6, 10, 256, 180, 240, 220 } };
BrqLevelWeight g_item010fLevels[3] = { { 1, 5 }, { 0, 8 }, { 0xffff, 3 } };
Uint16 g_item010fTargets[8] = { 0, 0, 4, 1, 3, 0, 0, 0 };
BrqItemRates g_item0110 = { { 0x0666, 0x066e }, { 0, 1, 12, 15, 256, 180, 240, 210 } };
BrqLevelWeight g_item0110Levels[3] = { { 1, 8 }, { 0, 6 }, { 0xfffe, 2 } };
Uint16 g_item0110Targets[8] = { 0, 0, 4, 0, 2, 0, 5, 0 };
BrqItemRates g_item0111 = { { 0x068c, 0x0694 }, { 0, 2, 12, 15, 256, 180, 250, 220 } };
BrqLevelWeight g_item0111Levels[2] = { { 1, 3 }, { 0, 13 } };
Uint16 g_item0111Targets[8] = { 0, 0, 1, 0, 5, 0, 5, 0 };
BrqItemRates g_item0112 = { { 0x05f0, 0x05f6 }, { 0, 10, 3, 2, 256, 180, 220, 200 } };
BrqLevelWeight g_item0112Levels[4] = { { 7, 4 }, { 6, 7 }, { 5, 3 }, { 4, 2 } };
Uint16 g_item0112Targets[8] = { 0, 0, 0, 2, 0, 0, 10, 0 };
BrqItemRates g_item0113 = { { 0x0924, 0x092c }, { 0, 15, 12, 16, 256, 230, 230, 230 } };
BrqLevelWeight g_item0113Levels[2] = { { 1, 8 }, { 0, 8 } };
Uint16 g_item0113Targets[8] = { 0, 0, 1, 10, 1, 0, 25, 0 };
BrqItemRates g_item0114 = { { 0x08a6, 0x08ae }, { 0, 8, 10, 15, 256, 180, 220, 220 } };
BrqLevelWeight g_item0114Levels[3] = { { 1, 6 }, { 0, 7 }, { 0xffff, 3 } };
Uint16 g_item0114Targets[8] = { 0, 0, 4, 18, 3, 0, 20, 0 };
BrqItemRates g_item0115 = { { 0x07aa, 0x07b2 }, { 0, 1, 8, 12, 256, 180, 250, 220 } };
BrqLevelWeight g_item0115Levels[3] = { { 1, 6 }, { 0, 9 }, { 0xfffa, 1 } };
Uint16 g_item0115Targets[8] = { 1, 0, 9, 12, 0, 0, 5, 0 };
BrqItemRates g_item0116 = { { 0x0878, 0x0880 }, { 0, 5, 12, 17, 256, 180, 230, 210 } };
BrqLevelWeight g_item0116Levels[5] = {
    { 3, 4 }, { 1, 4 }, { 0, 4 }, { 0xfffe, 4 },
    { 0xfff8, 4 }
};
Uint16 g_item0116Targets[8] = { 0, 0, 15, 55, 3, 0, 22, 0 };
BrqItemRates g_item0117 = { { 0x077a, 0x0782 }, { 0, 12, 5, 3, 256, 180, 230, 210 } };
BrqLevelWeight g_item0117Levels[6] = {
    { 3, 2 }, { 2, 2 }, { 1, 4 }, { 0, 5 },
    { 0xffff, 2 }, { 0xfff9, 1 }
};
Uint16 g_item0117Targets[8] = { 0, 0, 13, 13, 4, 0, 20, 0 };
BrqItemRates g_item0118 = { { 0x07d6, 0x07de }, { 0, 10, 11, 15, 256, 180, 230, 210 } };
BrqLevelWeight g_item0118Levels[3] = { { 1, 3 }, { 0, 10 }, { 0xffff, 3 } };
Uint16 g_item0118Targets[8] = { 0, 0, 2, 30, 3, 0, 30, 0 };
BrqItemRates g_item0119 = { { 0x0806, 0x080e }, { 10, 3, 1, 5, 256, 150, 230, 250 } };
Uint16 g_item0119Targets[8] = { 0, 0, 0, 1, 3, 0, 0, 0 };
BrqItemRates g_item011a = { { 0x08ea, 0x08f2 }, { 10, 11, 2, 1, 256, 100, 150, 150 } };
BrqLevelWeight g_item011aLevels[9] = {
    { 7, 2 }, { 6, 2 }, { 5, 2 }, { 4, 2 },
    { 3, 2 }, { 2, 2 }, { 0, 2 }, { 0xffff, 1 },
    { 0xfffc, 1 }
};
Uint16 g_item011aTargets[8] = { 0, 0, 10, 99, 6, 0, 0, 0 };
BrqItemRates g_item011b = { { 0x0846, 0x084c }, { 0, 1, 2, 8, 256, 180, 240, 220 } };
BrqLevelWeight g_item011bLevels[5] = {
    { 2, 2 }, { 1, 4 }, { 0, 7 }, { 0xffff, 2 },
    { 0xfffd, 1 }
};
Uint16 g_item011bTargets[8] = { 256, 0, 5, 22, 3, 0, 10, 0 };
BrqItemRates g_item011c = { { 0x08ca, 0x08d2 }, { 5, 1, 1, 1, 256, 150, 200, 200 } };
BrqLevelWeight g_item011cLevels[3] = { { 2, 6 }, { 1, 6 }, { 0, 4 } };
Uint16 g_item011cTargets[8] = { 0, 0, 4, 25, 2, 0, 0, 0 };
BrqItemRates g_item011d = { { 0x0942, 0x094a }, { 6, 0, 0, 3, 256, 186, 206, 206 } };
BrqLevelWeight g_item011dLevels[1] = { { 0, 16 } };
Uint16 g_item011dTargets[8] = { 7, 0, 5, 5, 2, 0, 0, 0 };

BrqItemInfo g_brqWeapons[29] = {
    { g_item0101.text, g_item0101.weights, 62, g_item0101Levels, g_item0101Targets },
    { g_item0102.text, g_item0102.weights, 68, g_item0102Levels, g_item0102Targets },
    { g_item0103.text, g_item0103.weights, 73, g_item0103Levels, g_item0103Targets },
    { g_item0104.text, g_item0104.weights, 79, g_item0104Levels, g_item0104Targets },
    { g_item0105.text, g_item0105.weights, 82, g_item0105Levels, g_item0105Targets },
    { g_item0106.text, g_item0106.weights, 82, g_item0106Levels, g_item0106Targets },
    { g_item0107.text, g_item0107.weights, 82, g_item0107Levels, g_item0107Targets },
    { g_item0108.text, g_item0108.weights, 80, g_item0108Levels, g_item0108Targets },
    { g_item0109.text, g_item0109.weights, 80, g_item0109Levels, g_item0109Targets },
    { g_item010a.text, g_item010a.weights, 80, g_item010aLevels, g_item010aTargets },
    { g_item010b.text, g_item010b.weights, 80, g_item010bLevels, g_item010bTargets },
    { g_item010c.text, g_item010c.weights, 90, g_item010cLevels, g_item010cTargets },
    { g_item010d.text, g_item010d.weights, 90, g_item010dLevels, g_item010dTargets },
    { g_item010e.text, g_item010e.weights, 90, g_item010eLevels, g_item010eTargets },
    { g_item010f.text, g_item010f.weights, 90, g_item010fLevels, g_item010fTargets },
    { g_item0110.text, g_item0110.weights, 90, g_item0110Levels, g_item0110Targets },
    { g_item0111.text, g_item0111.weights, 90, g_item0111Levels, g_item0111Targets },
    { g_item0112.text, g_item0112.weights, 78, g_item0112Levels, g_item0112Targets },
    { g_item0113.text, g_item0113.weights, 80, g_item0113Levels, g_item0113Targets },
    { g_item0114.text, g_item0114.weights, 70, g_item0114Levels, g_item0114Targets },
    { g_item0115.text, g_item0115.weights, 80, g_item0115Levels, g_item0115Targets },
    { g_item0116.text, g_item0116.weights, 80, g_item0116Levels, g_item0116Targets },
    { g_item0117.text, g_item0117.weights, 90, g_item0117Levels, g_item0117Targets },
    { g_item0118.text, g_item0118.weights, 100, g_item0118Levels, g_item0118Targets },
    { g_item0119.text, g_item0119.weights, 100, NULL, g_item0119Targets },
    { g_item011a.text, g_item011a.weights, 88, g_item011aLevels, g_item011aTargets },
    { g_item011b.text, g_item011b.weights, 88, g_item011bLevels, g_item011bTargets },
    { g_item011c.text, g_item011c.weights, 88, g_item011cLevels, g_item011cTargets },
    { g_item011d.text, g_item011d.weights, 129, g_item011dLevels, g_item011dTargets }
};

/* Class 0x02: 1 entries. */
BrqItemRates g_item0201 = { { 0x0964, 0x096c }, { 256, 256, 256, 256, 256, 256, 256, 256 } };
BrqLevelWeight g_item0201Levels[1] = { { 5, 16 } };

BrqItemInfo g_brqClass02[1] = { { g_item0201.text, g_item0201.weights, 5, g_item0201Levels, NULL } };

/* Class 0x03: 19 entries. */
BrqItemRates g_item0301 = { { 0x0992, 0x099a }, { 54, 20, 4, 3, 256, 220, 240, 220 } };
BrqLevelWeight g_item0301Levels[2] = { { 1, 2 }, { 0, 14 } };
Uint16 g_item0301Targets[6] = { 0, 0, 1, 0, 30, 0 };
BrqItemRates g_item0302 = { { 0x09a2, 0x09aa }, { 58, 25, 23, 22, 256, 250, 250, 250 } };
BrqLevelWeight g_item0302Levels[3] = { { 1, 1 }, { 0, 11 }, { 0xffff, 4 } };
Uint16 g_item0302Targets[6] = { 0, 0, 2, 0, 10, 0 };
BrqItemRates g_item0303 = { { 0x09b4, 0x09be }, { 15, 13, 27, 28, 256, 220, 220, 210 } };
BrqLevelWeight g_item0303Levels[4] = { { 1, 1 }, { 0, 11 }, { 0xffff, 2 }, { 0xfffe, 2 } };
Uint16 g_item0303Targets[6] = { 0, 0, 4, 0, 5, 0 };
BrqItemRates g_item0304 = { { 0x09d2, 0x09dc }, { 0, 18, 22, 25, 256, 250, 250, 250 } };
BrqLevelWeight g_item0304Levels[3] = { { 1, 2 }, { 0, 12 }, { 0xffff, 2 } };
Uint16 g_item0304Targets[6] = { 1, 0, 2, 0, 5, 0 };
BrqItemRates g_item0305 = { { 0x09f0, 0x09fa }, { 0, 13, 15, 10, 256, 250, 250, 250 } };
BrqLevelWeight g_item0305Levels[3] = { { 1, 2 }, { 0, 12 }, { 0xffff, 2 } };
Uint16 g_item0305Targets[6] = { 2, 0, 2, 0, 5, 0 };
BrqItemRates g_item0306 = { { 0x0a0e, 0x0a18 }, { 0, 13, 23, 12, 256, 250, 250, 250 } };
BrqLevelWeight g_item0306Levels[3] = { { 1, 2 }, { 0, 12 }, { 0xffff, 2 } };
Uint16 g_item0306Targets[6] = { 4, 0, 2, 0, 5, 0 };
BrqItemRates g_item0307 = { { 0x0a2c, 0x0a36 }, { 26, 15, 18, 14, 256, 250, 250, 250 } };
BrqLevelWeight g_item0307Levels[3] = { { 2, 1 }, { 1, 2 }, { 0, 13 } };
Uint16 g_item0307Targets[6] = { 0, 0, 2, 25, 10, 0 };
BrqItemRates g_item0308 = { { 0x0a46, 0x0a50 }, { 26, 10, 16, 10, 256, 250, 240, 240 } };
BrqLevelWeight g_item0308Levels[3] = { { 2, 1 }, { 1, 2 }, { 0, 13 } };
Uint16 g_item0308Targets[6] = { 0, 0, 2, 25, 10, 0 };
BrqItemRates g_item0309 = { { 0x0a60, 0x0a6a }, { 20, 15, 18, 24, 256, 210, 250, 220 } };
BrqLevelWeight g_item0309Levels[3] = { { 2, 1 }, { 1, 2 }, { 0, 13 } };
Uint16 g_item0309Targets[6] = { 0, 0, 2, 3, 5, 0 };
BrqItemRates g_item030a = { { 0x0a78, 0x0a82 }, { 25, 25, 22, 21, 256, 250, 250, 250 } };
BrqLevelWeight g_item030aLevels[3] = { { 2, 1 }, { 1, 2 }, { 0, 13 } };
Uint16 g_item030aTargets[6] = { 0, 0, 2, 30, 5, 0 };
BrqItemRates g_item030b = { { 0x0a9a, 0x0aa4 }, { 0, 22, 18, 14, 256, 200, 240, 210 } };
BrqLevelWeight g_item030bLevels[2] = { { 1, 3 }, { 0, 13 } };
Uint16 g_item030bTargets[6] = { 0, 0, 3, 0xffe2, 30, 0 };
BrqItemRates g_item030c = { { 0x0abc, 0x0ac6 }, { 0, 17, 16, 25, 256, 200, 240, 210 } };
BrqLevelWeight g_item030cLevels[2] = { { 1, 3 }, { 0, 13 } };
Uint16 g_item030cTargets[6] = { 0, 0, 6, 0, 30, 0 };
BrqItemRates g_item030d = { { 0x0aee, 0x0af6 }, { 32, 25, 12, 8, 256, 200, 220, 210 } };
BrqLevelWeight g_item030dLevels[4] = { { 5, 8 }, { 4, 3 }, { 3, 3 }, { 2, 2 } };
Uint16 g_item030dTargets[6] = { 0, 0, 0, 0, 5, 0 };
BrqItemRates g_item030e = { { 0x0b12, 0x0b1c }, { 0, 8, 15, 16, 256, 200, 240, 240 } };
BrqLevelWeight g_item030eLevels[3] = { { 1, 3 }, { 0, 10 }, { 0xffff, 3 } };
Uint16 g_item030eTargets[6] = { 0, 0, 7, 0, 0, 0 };
BrqItemRates g_item030f = { { 0x0b3e, 0x0b48 }, { 0, 0, 1, 15, 256, 200, 230, 210 } };
Uint16 g_item030fTargets[6] = { 0, 0, 0, 0, 0, 0 };
BrqItemRates g_item0310 = { { 0x0b80, 0x0b8a }, { 0, 13, 2, 5, 256, 154, 154, 154 } };
BrqLevelWeight g_item0310Levels[1] = { { 0, 16 } };
Uint16 g_item0310Targets[6] = { 0, 0, 4, 0, 0, 0 };
BrqItemRates g_item0311 = { { 0x0bbc, 0x0bc4 }, { 0, 1, 1, 1, 256, 154, 154, 154 } };
BrqLevelWeight g_item0311Levels[1] = { { 0, 16 } };
Uint16 g_item0311Targets[6] = { 0x6d00, 0, 4, 0, 0, 0 };
BrqItemRates g_item0312 = { { 0x0bec, 0x0bf6 }, { 0, 3, 2, 2, 256, 104, 104, 104 } };
BrqLevelWeight g_item0312Levels[1] = { { 0, 16 } };
Uint16 g_item0312Targets[6] = { 0, 0, 9, 0, 0, 0 };
BrqItemRates g_item0313 = { { 0x0c2a, 0x0c34 }, { 0, 0, 1, 1, 256, 224, 224, 204 } };
BrqLevelWeight g_item0313Levels[1] = { { 0, 16 } };
Uint16 g_item0313Targets[6] = { 7, 0, 3, 0, 0, 0 };

BrqItemInfo g_brqArmor[19] = {
    { g_item0301.text, g_item0301.weights, 35, g_item0301Levels, g_item0301Targets },
    { g_item0302.text, g_item0302.weights, 40, g_item0302Levels, g_item0302Targets },
    { g_item0303.text, g_item0303.weights, 45, g_item0303Levels, g_item0303Targets },
    { g_item0304.text, g_item0304.weights, 50, g_item0304Levels, g_item0304Targets },
    { g_item0305.text, g_item0305.weights, 50, g_item0305Levels, g_item0305Targets },
    { g_item0306.text, g_item0306.weights, 50, g_item0306Levels, g_item0306Targets },
    { g_item0307.text, g_item0307.weights, 63, g_item0307Levels, g_item0307Targets },
    { g_item0308.text, g_item0308.weights, 49, g_item0308Levels, g_item0308Targets },
    { g_item0309.text, g_item0309.weights, 72, g_item0309Levels, g_item0309Targets },
    { g_item030a.text, g_item030a.weights, 66, g_item030aLevels, g_item030aTargets },
    { g_item030b.text, g_item030b.weights, 55, g_item030bLevels, g_item030bTargets },
    { g_item030c.text, g_item030c.weights, 55, g_item030cLevels, g_item030cTargets },
    { g_item030d.text, g_item030d.weights, 55, g_item030dLevels, g_item030dTargets },
    { g_item030e.text, g_item030e.weights, 85, g_item030eLevels, g_item030eTargets },
    { g_item030f.text, g_item030f.weights, 75, NULL, g_item030fTargets },
    { g_item0310.text, g_item0310.weights, 155, g_item0310Levels, g_item0310Targets },
    { g_item0311.text, g_item0311.weights, 99, g_item0311Levels, g_item0311Targets },
    { g_item0312.text, g_item0312.weights, 99, g_item0312Levels, g_item0312Targets },
    { g_item0313.text, g_item0313.weights, 129, g_item0313Levels, g_item0313Targets }
};

/* Class 0x04: 14 entries. */
BrqItemRates g_item0401 = { { 0x0c5e, 0x0c68 }, { 58, 32, 21, 34, 256, 240, 240, 240 } };
Uint16 g_item0401Targets[4] = { 0, 0, 5, 0 };
BrqItemRates g_item0402 = { { 0x0c7c, 0x0c86 }, { 48, 30, 28, 32, 256, 250, 250, 250 } };
BrqLevelWeight g_item0402Levels[3] = { { 4, 3 }, { 3, 6 }, { 2, 7 } };
Uint16 g_item0402Targets[4] = { 0, 0, 5, 0 };
BrqItemRates g_item0403 = { { 0x0c96, 0x0ca0 }, { 38, 15, 18, 15, 256, 240, 240, 240 } };
BrqLevelWeight g_item0403Levels[2] = { { 4, 1 }, { 3, 15 } };
Uint16 g_item0403Targets[4] = { 0, 0, 5, 0 };
BrqItemRates g_item0404 = { { 0x0cb0, 0x0cba }, { 58, 30, 30, 30, 256, 250, 250, 240 } };
BrqLevelWeight g_item0404Levels[2] = { { 30, 8 }, { 25, 8 } };
Uint16 g_item0404Targets[4] = { 0, 0, 5, 0 };
BrqItemRates g_item0405 = { { 0x0cd2, 0x0cdc }, { 24, 17, 23, 30, 256, 200, 190, 180 } };
BrqLevelWeight g_item0405Levels[2] = { { 2, 4 }, { 1, 12 } };
Uint16 g_item0405Targets[4] = { 0, 0, 5, 0 };
BrqItemRates g_item0406 = { { 0x0d08, 0x0d12 }, { 30, 33, 23, 27, 256, 250, 60, 70 } };
Uint16 g_item0406Targets[4] = { 0, 0, 30, 0 };
BrqItemRates g_item0407 = { { 0x0d30, 0x0d38 }, { 0, 0, 0, 0, 256, 240, 240, 240 } };
BrqLevelWeight g_item0407Levels[8] = {
    { 18, 1 }, { 16, 2 }, { 14, 2 }, { 12, 3 },
    { 10, 3 }, { 8, 2 }, { 5, 2 }, { 3, 1 }
};
Uint16 g_item0407Targets[4] = { 256, 0, 25, 0 };
BrqItemRates g_item0408 = { { 0x0d44, 0x0d4e }, { 0, 22, 21, 25, 256, 240, 240, 240 } };
BrqLevelWeight g_item0408Levels[8] = {
    { 18, 1 }, { 16, 2 }, { 14, 2 }, { 12, 3 },
    { 10, 3 }, { 8, 2 }, { 5, 2 }, { 3, 1 }
};
Uint16 g_item0408Targets[4] = { 0x2200, 0, 25, 0 };
BrqItemRates g_item0409 = { { 0x0d6a, 0x0d74 }, { 0, 30, 32, 25, 256, 240, 240, 240 } };
BrqLevelWeight g_item0409Levels[8] = {
    { 18, 1 }, { 16, 2 }, { 14, 2 }, { 12, 3 },
    { 10, 3 }, { 8, 2 }, { 5, 2 }, { 3, 1 }
};
Uint16 g_item0409Targets[4] = { 0x0500, 0, 25, 0 };
BrqItemRates g_item040a = { { 0x0d8c, 0x0d96 }, { 0, 32, 32, 20, 256, 240, 240, 240 } };
BrqLevelWeight g_item040aLevels[8] = {
    { 18, 1 }, { 16, 2 }, { 14, 2 }, { 12, 3 },
    { 10, 3 }, { 8, 2 }, { 5, 2 }, { 3, 1 }
};
Uint16 g_item040aTargets[4] = { 0x2800, 0, 25, 0 };
BrqItemRates g_item040b = { { 0x0dd4, 0x0dde }, { 0, 2, 3, 4, 256, 140, 140, 140 } };
BrqLevelWeight g_item040bLevels[8] = {
    { 18, 1 }, { 16, 2 }, { 14, 2 }, { 12, 3 },
    { 10, 3 }, { 8, 2 }, { 5, 2 }, { 3, 1 }
};
Uint16 g_item040bTargets[4] = { 0x6f00, 0, 5, 0 };
BrqItemRates g_item040c = { { 0x0e06, 0x0e10 }, { 0, 3, 13, 5, 256, 154, 154, 154 } };
Uint16 g_item040cTargets[4] = { 0, 0, 10, 0 };
BrqItemRates g_item040d = { { 0x0e3e, 0x0e48 }, { 0, 10, 12, 9, 256, 254, 254, 254 } };
Uint16 g_item040dTargets[4] = { 0, 0, 0, 0 };
BrqItemRates g_item040e = { { 0x0e76, 0x0e80 }, { 0, 0, 0, 0, 256, 254, 254, 254 } };
Uint16 g_item040eTargets[4] = { 0, 2, 0, 0 };

BrqItemInfo g_brqAccessories[14] = {
    { g_item0401.text, g_item0401.weights, 50, NULL, g_item0401Targets },
    { g_item0402.text, g_item0402.weights, 50, g_item0402Levels, g_item0402Targets },
    { g_item0403.text, g_item0403.weights, 50, g_item0403Levels, g_item0403Targets },
    { g_item0404.text, g_item0404.weights, 50, g_item0404Levels, g_item0404Targets },
    { g_item0405.text, g_item0405.weights, 50, g_item0405Levels, g_item0405Targets },
    { g_item0406.text, g_item0406.weights, 50, NULL, g_item0406Targets },
    { g_item0407.text, g_item0407.weights, 50, g_item0407Levels, g_item0407Targets },
    { g_item0408.text, g_item0408.weights, 50, g_item0408Levels, g_item0408Targets },
    { g_item0409.text, g_item0409.weights, 50, g_item0409Levels, g_item0409Targets },
    { g_item040a.text, g_item040a.weights, 50, g_item040aLevels, g_item040aTargets },
    { g_item040b.text, g_item040b.weights, 50, g_item040bLevels, g_item040bTargets },
    { g_item040c.text, g_item040c.weights, 156, NULL, g_item040cTargets },
    { g_item040d.text, g_item040d.weights, 58, NULL, g_item040dTargets },
    { g_item040e.text, g_item040e.weights, 95, NULL, g_item040eTargets }
};

/* Class 0x05: 3 entries. */
BrqItemRates g_item0501 = { { 0x0eaa, 0x0eb2 }, { 210, 192, 141, 68, 256, 240, 230, 220 } };
BrqLevelWeight g_item0501Levels[2] = { { 0, 15 }, { 0x1000, 1 } };
Uint16 g_item0501Targets[2] = { 30, 10 };
BrqItemRates g_item0502 = { { 0x0ed4, 0x0edc }, { 36, 59, 100, 168, 256, 240, 230, 210 } };
BrqLevelWeight g_item0502Levels[2] = { { 0, 14 }, { 0x1000, 2 } };
Uint16 g_item0502Targets[2] = { 999, 25 };
BrqItemRates g_item0503 = { { 0x0efe, 0x0f06 }, { 10, 5, 15, 20, 256, 250, 230, 200 } };
BrqLevelWeight g_item0503Levels[2] = { { 0, 16 }, { 0x1000, 0 } };
Uint16 g_item0503Targets[2] = { 999, 0 };

BrqItemInfo g_brqClass05[3] = {
    { g_item0501.text, g_item0501.weights, 50, g_item0501Levels, g_item0501Targets },
    { g_item0502.text, g_item0502.weights, 65, g_item0502Levels, g_item0502Targets },
    { g_item0503.text, g_item0503.weights, 80, g_item0503Levels, g_item0503Targets }
};

/* Class 0x06: 4 entries. */
BrqItemRates g_item0601 = { { 0x0f30, 0x0f38 }, { 196, 120, 55, 20, 256, 210, 220, 230 } };
BrqLevelWeight g_item0601Levels[2] = { { 0, 14 }, { 0x1000, 2 } };
Uint16 g_item0601Targets[2] = { 30, 8 };
BrqItemRates g_item0602 = { { 0x0f5a, 0x0f62 }, { 35, 80, 105, 66, 256, 230, 220, 210 } };
BrqLevelWeight g_item0602Levels[2] = { { 0, 15 }, { 0x1000, 1 } };
Uint16 g_item0602Targets[2] = { 99, 12 };
BrqItemRates g_item0603 = { { 0x0f84, 0x0f8c }, { 15, 51, 86, 150, 256, 230, 220, 210 } };
BrqLevelWeight g_item0603Levels[2] = { { 0, 14 }, { 0x1000, 2 } };
Uint16 g_item0603Targets[2] = { 999, 25 };
BrqItemRates g_item0604 = { { 0x0fae, 0x0fb4 }, { 10, 5, 10, 20, 256, 250, 230, 200 } };
BrqLevelWeight g_item0604Levels[2] = { { 0, 16 }, { 0x1000, 0 } };
Uint16 g_item0604Targets[2] = { 999, 0 };

BrqItemInfo g_brqClass06[4] = {
    { g_item0601.text, g_item0601.weights, 40, g_item0601Levels, g_item0601Targets },
    { g_item0602.text, g_item0602.weights, 60, g_item0602Levels, g_item0602Targets },
    { g_item0603.text, g_item0603.weights, 999, g_item0603Levels, g_item0603Targets },
    { g_item0604.text, g_item0604.weights, 999, g_item0604Levels, g_item0604Targets }
};

/* Class 0x07: 27 entries. */
BrqItemRates g_item0701 = { { 0x0fe6, 0x0fec }, { 10, 1, 4, 6, 256, 100, 38, 38 } };
Uint16 g_item0701Targets[2] = { 16, 55 };
BrqItemRates g_item0702 = { { 0x1000, 0x1008 }, { 30, 20, 20, 16, 256, 240, 240, 240 } };
BrqLevelWeight g_item0702Levels[6] = {
    { 10, 1 }, { 50, 3 }, { 70, 3 }, { 100, 3 },
    { 200, 1 }, { 999, 5 }
};
BrqItemRates g_item0703 = { { 0x1030, 0x1038 }, { 30, 10, 15, 25, 256, 240, 240, 240 } };
BrqLevelWeight g_item0703Levels[3] = { { 0x0812, 10 }, { 0x0405, 5 }, { 0x0703, 1 } };
Uint16 g_item0703Targets[2] = { 1, 70 };
BrqItemRates g_item0704 = { { 0x1062, 0x106a }, { 0, 22, 18, 10, 256, 230, 230, 230 } };
BrqLevelWeight g_item0704Levels[4] = { { 0x0910, 4 }, { 0x0c16, 4 }, { 0x0c17, 4 }, { 275, 4 } };
BrqItemRates g_item0705 = { { 0x1082, 0x108a }, { 10, 24, 3, 0, 256, 240, 240, 240 } };
BrqLevelWeight g_item0705Levels[6] = {
    { 0x0b12, 2 }, { 0x0b13, 2 }, { 0x0a19, 2 }, { 0x0711, 2 },
    { 0x0c12, 4 }, { 0x0915, 4 }
};
BrqItemRates g_item0706 = { { 0x10bc, 0x10c4 }, { 15, 5, 8, 10, 256, 220, 220, 220 } };
BrqItemRates g_item0707 = { { 0x10e4, 0x10ee }, { 0, 6, 13, 13, 256, 220, 220, 220 } };
BrqItemRates g_item0708 = { { 0x1146, 0x114e }, { 35, 23, 2, 1, 256, 240, 240, 240 } };
BrqLevelWeight g_item0708Levels[8] = {
    { 258, 6 }, { 770, 3 }, { 0x0501, 1 }, { 0x0601, 1 },
    { 0x0802, 1 }, { 0x0907, 1 }, { 0x0b0b, 2 }, { 0x0d16, 1 }
};
Uint16 g_item0708Targets[2] = { 1, 48 };
BrqItemRates g_item0709 = { { 0x1174, 0x117a }, { 0, 1, 14, 16, 256, 230, 230, 230 } };
BrqLevelWeight g_item0709Levels[3] = { { 0x0603, 4 }, { 0x0602, 10 }, { 0x0601, 2 } };
Uint16 g_item0709Targets[2] = { 1, 53 };
BrqItemRates g_item070a = { { 0x119a, 0x11a0 }, { 0, 1, 12, 24, 256, 240, 240, 240 } };
BrqLevelWeight g_item070aLevels[7] = {
    { 0x070a, 1 }, { 0x0718, 3 }, { 0x0702, 2 }, { 0x0703, 2 },
    { 0x0704, 3 }, { 0x0709, 2 }, { 0x0719, 3 }
};
Uint16 g_item070aTargets[2] = { 2, 50 };
BrqItemRates g_item070b = { { 0x11c0, 0x11c8 }, { 0, 2, 13, 1, 256, 200, 200, 200 } };
BrqLevelWeight g_item070bLevels[4] = { { 261, 4 }, { 277, 4 }, { 772, 4 }, { 0x0b05, 4 } };
Uint16 g_item070bTargets[2] = { 3, 50 };
BrqItemRates g_item070c = { { 0x11fc, 0x1204 }, { 0, 3, 12, 14, 256, 240, 240, 240 } };
BrqLevelWeight g_item070cLevels[2] = { { 0x0a17, 6 }, { 0x0816, 10 } };
Uint16 g_item070cTargets[2] = { 2, 57 };
BrqItemRates g_item070d = { { 0x1236, 0x123e }, { 40, 28, 8, 4, 256, 236, 236, 236 } };
BrqLevelWeight g_item070dLevels[1] = { { 282, 16 } };
Uint16 g_item070dTargets[2] = { 3, 55 };
BrqItemRates g_item070e = { { 0x1266, 0x126e }, { 35, 20, 8, 4, 256, 250, 250, 250 } };
BrqLevelWeight g_item070eLevels[1] = { { 786, 16 } };
Uint16 g_item070eTargets[2] = { 3, 55 };
BrqItemRates g_item070f = { { 0x1296, 0x129e }, { 21, 5, 10, 10, 256, 250, 250, 250 } };
BrqLevelWeight g_item070fLevels[1] = { { 0x040d, 16 } };
Uint16 g_item070fTargets[2] = { 3, 55 };
BrqItemRates g_item0710 = { { 0x12c8, 0x12d0 }, { 30, 12, 10, 7, 256, 220, 220, 220 } };
BrqItemRates g_item0711 = { { 0x1308, 0x1312 }, { 0, 30, 2, 1, 256, 240, 240, 240 } };
BrqLevelWeight g_item0711Levels[8] = {
    { 771, 2 }, { 772, 2 }, { 770, 2 }, { 273, 2 },
    { 282, 2 }, { 276, 2 }, { 277, 2 }, { 0x040c, 2 }
};
BrqItemRates g_item0712 = { { 0x134a, 0x1352 }, { 0, 8, 20, 20, 256, 240, 240, 240 } };
BrqLevelWeight g_item0712Levels[10] = {
    { 0x0b01, 3 }, { 0x0b05, 2 }, { 0x0b06, 2 }, { 0x0b0d, 1 },
    { 0x0b0c, 1 }, { 0x0b0f, 1 }, { 0x0b10, 1 }, { 0x0b12, 2 },
    { 0x0b13, 1 }, { 0x0b04, 2 }
};
BrqItemRates g_item0713 = { { 0x1390, 0x1398 }, { 0, 2, 4, 10, 256, 240, 240, 240 } };
BrqLevelWeight g_item0713Levels[4] = { { 267, 4 }, { 271, 4 }, { 266, 4 }, { 260, 4 } };
BrqItemRates g_item0714 = { { 0x13be, 0x13c6 }, { 0, 2, 8, 8, 256, 240, 240, 240 } };
BrqLevelWeight g_item0714Levels[4] = { { 0x0809, 1 }, { 0x080a, 1 }, { 0x080b, 6 }, { 0x080c, 8 } };
BrqItemRates g_item0715 = { { 0x13ea, 0x13f2 }, { 0, 2, 9, 12, 256, 50, 50, 50 } };
Uint16 g_item0715Targets[2] = { 10, 45 };
BrqItemRates g_item0716 = { { 0x1432, 0x1438 }, { 0, 2, 6, 8, 256, 240, 240, 240 } };
BrqItemRates g_item0717 = { { 0x146c, 0x1474 }, { 0, 3, 6, 10, 256, 240, 240, 240 } };
BrqItemRates g_item0718 = { { 0x1498, 0x14a2 }, { 0, 3, 6, 7, 256, 250, 230, 220 } };
BrqLevelWeight g_item0718Levels[2] = { { 284, 8 }, { 785, 8 } };
Uint16 g_item0718Targets[2] = { 12, 65 };
BrqItemRates g_item0719 = { { 0x14d6, 0x14de }, { 0, 11, 8, 1, 256, 250, 250, 250 } };
BrqItemRates g_item071a = { { 0x1528, 0x1530 }, { 0, 0, 0, 0, 256, 250, 250, 250 } };
BrqLevelWeight g_item071aLevels[3] = { { 10, 6 }, { 11, 4 }, { 12, 6 } };
BrqItemRates g_item071b = { { 0x155c, 0x1564 }, { 0, 10, 17, 18, 256, 250, 250, 250 } };
BrqLevelWeight g_item071bLevels[3] = { { 0x0807, 10 }, { 0x0809, 4 }, { 0x080a, 2 } };
Uint16 g_item071bTargets[2] = { 2, 55 };

BrqItemInfo g_brqClass07[27] = {
    { g_item0701.text, g_item0701.weights, 121, NULL, g_item0701Targets },
    { g_item0702.text, g_item0702.weights, 99, g_item0702Levels, NULL },
    { g_item0703.text, g_item0703.weights, 75, g_item0703Levels, g_item0703Targets },
    { g_item0704.text, g_item0704.weights, 75, g_item0704Levels, NULL },
    { g_item0705.text, g_item0705.weights, 75, g_item0705Levels, NULL },
    { g_item0706.text, g_item0706.weights, 75, NULL, NULL },
    { g_item0707.text, g_item0707.weights, 75, NULL, NULL },
    { g_item0708.text, g_item0708.weights, 75, g_item0708Levels, g_item0708Targets },
    { g_item0709.text, g_item0709.weights, 75, g_item0709Levels, g_item0709Targets },
    { g_item070a.text, g_item070a.weights, 75, g_item070aLevels, g_item070aTargets },
    { g_item070b.text, g_item070b.weights, 75, g_item070bLevels, g_item070bTargets },
    { g_item070c.text, g_item070c.weights, 75, g_item070cLevels, g_item070cTargets },
    { g_item070d.text, g_item070d.weights, 75, g_item070dLevels, g_item070dTargets },
    { g_item070e.text, g_item070e.weights, 75, g_item070eLevels, g_item070eTargets },
    { g_item070f.text, g_item070f.weights, 75, g_item070fLevels, g_item070fTargets },
    { g_item0710.text, g_item0710.weights, 75, NULL, NULL },
    { g_item0711.text, g_item0711.weights, 75, g_item0711Levels, NULL },
    { g_item0712.text, g_item0712.weights, 75, g_item0712Levels, NULL },
    { g_item0713.text, g_item0713.weights, 75, g_item0713Levels, NULL },
    { g_item0714.text, g_item0714.weights, 75, g_item0714Levels, NULL },
    { g_item0715.text, g_item0715.weights, 128, NULL, g_item0715Targets },
    { g_item0716.text, g_item0716.weights, 119, NULL, NULL },
    { g_item0717.text, g_item0717.weights, 139, NULL, NULL },
    { g_item0718.text, g_item0718.weights, 115, g_item0718Levels, g_item0718Targets },
    { g_item0719.text, g_item0719.weights, 108, NULL, NULL },
    { g_item071a.text, g_item071a.weights, 155, g_item071aLevels, NULL },
    { g_item071b.text, g_item071b.weights, 111, g_item071bLevels, g_item071bTargets }
};

/* Class 0x08: 25 entries. */
BrqItemRates g_item0801 = { { 0x159e, 0x15a6 }, { 36, 29, 21, 25, 256, 240, 240, 240 } };
Uint16 g_item0801Targets[2] = { 999, 1 };
BrqItemRates g_item0802 = { { 0x15ba, 0x15c2 }, { 25, 14, 14, 13, 256, 220, 220, 220 } };
BrqLevelWeight g_item0802Levels[1] = { { 1, 16 } };
BrqItemRates g_item0803 = { { 0x15dc, 0x15e4 }, { 25, 10, 8, 4, 256, 220, 220, 220 } };
BrqLevelWeight g_item0803Levels[1] = { { 1, 16 } };
BrqItemRates g_item0804 = { { 0x1600, 0x1608 }, { 20, 3, 5, 6, 256, 220, 220, 220 } };
BrqLevelWeight g_item0804Levels[1] = { { 1, 16 } };
Uint16 g_item0804Targets[2] = { 5, 0 };
BrqItemRates g_item0805 = { { 0x1632, 0x163a }, { 0, 1, 6, 9, 256, 108, 108, 108 } };
BrqLevelWeight g_item0805Levels[1] = { { 0xffff, 16 } };
BrqItemRates g_item0806 = { { 0x1654, 0x165c }, { 0, 1, 8, 11, 256, 108, 108, 108 } };
BrqLevelWeight g_item0806Levels[1] = { { 0xffff, 16 } };
BrqItemRates g_item0807 = { { 0x1676, 0x167e }, { 10, 16, 20, 18, 256, 220, 220, 220 } };
Uint16 g_item0807Targets[2] = { 5, 0 };
BrqItemRates g_item0808 = { { 0x1692, 0x169a }, { 10, 2, 7, 7, 256, 128, 128, 128 } };
Uint16 g_item0808Targets[2] = { 5, 0 };
BrqItemRates g_item0809 = { { 0x16ae, 0x16b8 }, { 10, 19, 23, 18, 256, 240, 240, 240 } };
Uint16 g_item0809Targets[2] = { 5, 1 };
BrqItemRates g_item080a = { { 0x16e8, 0x16f2 }, { 10, 7, 11, 7, 256, 240, 240, 240 } };
Uint16 g_item080aTargets[2] = { 5, 1 };
BrqItemRates g_item080b = { { 0x1722, 0x172c }, { 10, 5, 14, 10, 256, 230, 240, 240 } };
Uint16 g_item080bTargets[2] = { 5, 1 };
BrqItemRates g_item080c = { { 0x1760, 0x176a }, { 10, 3, 4, 5, 256, 230, 250, 250 } };
Uint16 g_item080cTargets[2] = { 5, 2 };
BrqItemRates g_item080d = { { 0x1790, 0x1798 }, { 0, 1, 6, 10, 256, 240, 240, 240 } };
Uint16 g_item080dTargets[2] = { 5, 0 };
BrqItemRates g_item080e = { { 0x17aa, 0x17b2 }, { 0, 17, 12, 10, 256, 240, 240, 240 } };
Uint16 g_item080eTargets[2] = { 5, 0 };
BrqItemRates g_item080f = { { 0x17c0, 0x17c8 }, { 0, 17, 15, 13, 256, 240, 240, 240 } };
Uint16 g_item080fTargets[2] = { 5, 0 };
BrqItemRates g_item0810 = { { 0x17da, 0x17e2 }, { 0, 1, 1, 3, 256, 240, 240, 240 } };
Uint16 g_item0810Targets[2] = { 5, 0 };
BrqItemRates g_item0811 = { { 0x17ee, 0x17f6 }, { 40, 24, 20, 20, 256, 240, 240, 240 } };
Uint16 g_item0811Targets[2] = { 5, 0 };
BrqItemRates g_item0812 = { { 0x180a, 0x1812 }, { 0, 10, 6, 13, 256, 240, 240, 240 } };
Uint16 g_item0812Targets[2] = { 999, 0 };
BrqItemRates g_item0813 = { { 0x1858, 0x1860 }, { 0, 14, 4, 12, 256, 253, 230, 220 } };
BrqItemRates g_item0814 = { { 0x187a, 0x1882 }, { 0, 10, 10, 3, 256, 240, 240, 240 } };
BrqItemRates g_item0815 = { { 0x18b8, 0x18c0 }, { 40, 24, 3, 22, 256, 240, 240, 240 } };
BrqLevelWeight g_item0815Levels[2] = { { 2, 6 }, { 1, 10 } };
BrqItemRates g_item0816 = { { 0x18d8, 0x18e0 }, { 0, 13, 16, 10, 256, 200, 200, 200 } };
BrqItemRates g_item0817 = { { 0x1910, 0x1918 }, { 0, 2, 8, 3, 256, 240, 240, 240 } };
Uint16 g_item0817Targets[2] = { 5, 0 };
BrqItemRates g_item0818 = { { 0x1950, 0x1956 }, { 0, 0, 4, 2, 256, 50, 50, 50 } };
Uint16 g_item0818Targets[2] = { 5, 0 };
BrqItemRates g_item0819 = { { 0x1980, 0x1986 }, { 10, 13, 10, 2, 256, 50, 50, 50 } };
Uint16 g_item0819Targets[2] = { 5, 0 };
BrqLevelWeight g_item0819Levels[15] = {
    { 0x0d02, 1 }, { 0x0d03, 1 }, { 0x0d04, 1 }, { 0x0d05, 2 },
    { 0x0d06, 1 }, { 0x0d07, 1 }, { 0x0d08, 1 }, { 0x0d09, 1 },
    { 0x0d0a, 1 }, { 0x0d0b, 1 }, { 0x0d0c, 1 }, { 0x0d0d, 1 },
    { 0x0d0e, 1 }, { 0x0d0f, 1 }, { 0x0d10, 1 }
};

BrqItemInfo g_brqClass08[25] = {
    { g_item0801.text, g_item0801.weights, 70, NULL, g_item0801Targets },
    { g_item0802.text, g_item0802.weights, 70, g_item0802Levels, NULL },
    { g_item0803.text, g_item0803.weights, 70, g_item0803Levels, NULL },
    { g_item0804.text, g_item0804.weights, 70, g_item0804Levels, g_item0804Targets },
    { g_item0805.text, g_item0805.weights, 70, g_item0805Levels, NULL },
    { g_item0806.text, g_item0806.weights, 70, g_item0806Levels, NULL },
    { g_item0807.text, g_item0807.weights, 70, NULL, g_item0807Targets },
    { g_item0808.text, g_item0808.weights, 70, NULL, g_item0808Targets },
    { g_item0809.text, g_item0809.weights, 70, NULL, g_item0809Targets },
    { g_item080a.text, g_item080a.weights, 70, NULL, g_item080aTargets },
    { g_item080b.text, g_item080b.weights, 70, NULL, g_item080bTargets },
    { g_item080c.text, g_item080c.weights, 70, NULL, g_item080cTargets },
    { g_item080d.text, g_item080d.weights, 70, NULL, g_item080dTargets },
    { g_item080e.text, g_item080e.weights, 70, NULL, g_item080eTargets },
    { g_item080f.text, g_item080f.weights, 70, NULL, g_item080fTargets },
    { g_item0810.text, g_item0810.weights, 70, NULL, g_item0810Targets },
    { g_item0811.text, g_item0811.weights, 70, NULL, g_item0811Targets },
    { g_item0812.text, g_item0812.weights, 70, NULL, g_item0812Targets },
    { g_item0813.text, g_item0813.weights, 75, NULL, NULL },
    { g_item0814.text, g_item0814.weights, 75, NULL, NULL },
    { g_item0815.text, g_item0815.weights, 75, g_item0815Levels, NULL },
    { g_item0816.text, g_item0816.weights, 70, NULL, NULL },
    { g_item0817.text, g_item0817.weights, 70, NULL, g_item0817Targets },
    { g_item0818.text, g_item0818.weights, 70, NULL, g_item0818Targets },
    { g_item0819.text, g_item0819.weights, 70, g_item0819Levels, g_item0819Targets }
};

/* Class 0x09: 22 entries. */
BrqTargetItem g_brqTargetRates[22] = {
    { { { 0x19a6, 0x19ae }, { 26, 14, 10, 8, 256, 190, 220, 250 } }, 0x2000 },
    { { { 0x19c6, 0x19ce }, { 20, 15, 10, 7, 256, 180, 200, 250 } }, 0x2000 },
    { { { 0x19e2, 0x19ea }, { 0, 10, 10, 5, 256, 180, 220, 250 } }, 0x2000 },
    { { { 0x1a12, 0x1a1a }, { 0, 10, 10, 4, 256, 180, 200, 230 } }, 0x2000 },
    { { { 0x1a48, 0x1a50 }, { 0, 20, 15, 4, 256, 200, 220, 240 } }, 0x2000 },
    { { { 0x1a78, 0x1a80 }, { 0, 5, 10, 25, 256, 20, 120, 250 } }, 0x2000 },
    { { { 0x1aba, 0x1ac0 }, { 0, 20, 17, 20, 256, 252, 252, 252 } }, 0x1fff },
    { { { 0x1af6, 0x1afc }, { 40, 15, 10, 10, 256, 200, 220, 253 } }, 0x2000 },
    { { { 0x1b24, 0x1b2c }, { 0, 2, 8, 10, 256, 100, 180, 250 } }, 0x2000 },
    { { { 0x1b56, 0x1b5c }, { 10, 1, 2, 3, 256, 110, 110, 110 } }, 0x3fff },
    { { { 0x1b6a, 0x1b72 }, { 0, 2, 4, 6, 256, 10, 10, 10 } }, 0x000f },
    { { { 0x1b86, 0x1b8e }, { 50, 8, 18, 20, 256, 240, 250, 250 } }, 0x3fff },
    { { { 0x1b9c, 0x1ba2 }, { 10, 12, 11, 10, 256, 180, 240, 250 } }, 0x2000 },
    { { { 0x1bd4, 0x1bdc }, { 10, 15, 11, 21, 256, 170, 240, 250 } }, 0x2000 },
    { { { 0x1c04, 0x1c0c }, { 10, 16, 19, 17, 256, 180, 240, 250 } }, 0x2000 },
    { { { 0x1c34, 0x1c3c }, { 10, 15, 13, 10, 256, 180, 240, 250 } }, 0x2000 },
    { { { 0x1c5e, 0x1c66 }, { 0, 13, 10, 4, 256, 240, 240, 240 } }, 0x2000 },
    { { { 0x1c82, 0x1c8a }, { 10, 13, 15, 18, 256, 100, 200, 240 } }, 0x2000 },
    { { { 0x1cba, 0x1cc2 }, { 10, 16, 16, 13, 256, 100, 200, 240 } }, 0x2000 },
    { { { 0x1ce2, 0x1ce8 }, { 10, 12, 20, 10, 256, 100, 180, 240 } }, 0x2000 },
    { { { 0x1d10, 0x1d18 }, { 40, 14, 8, 17, 256, 100, 200, 240 } }, 0x2000 },
    { { { 0x1d3a, 0x1d42 }, { 0, 8, 9, 14, 256, 80, 180, 240 } }, 0x2000 }
};

BrqItemInfo g_brqTargetItems[22] = {
    { g_brqTargetRates[0].rates.text, g_brqTargetRates[0].rates.weights, 83, NULL, &g_brqTargetRates[0].target },
    { g_brqTargetRates[1].rates.text, g_brqTargetRates[1].rates.weights, 83, NULL, &g_brqTargetRates[1].target },
    { g_brqTargetRates[2].rates.text, g_brqTargetRates[2].rates.weights, 83, NULL, &g_brqTargetRates[2].target },
    { g_brqTargetRates[3].rates.text, g_brqTargetRates[3].rates.weights, 83, NULL, &g_brqTargetRates[3].target },
    { g_brqTargetRates[4].rates.text, g_brqTargetRates[4].rates.weights, 83, NULL, &g_brqTargetRates[4].target },
    { g_brqTargetRates[5].rates.text, g_brqTargetRates[5].rates.weights, 153, NULL, &g_brqTargetRates[5].target },
    { g_brqTargetRates[6].rates.text, g_brqTargetRates[6].rates.weights, 133, NULL, &g_brqTargetRates[6].target },
    { g_brqTargetRates[7].rates.text, g_brqTargetRates[7].rates.weights, 133, NULL, &g_brqTargetRates[7].target },
    { g_brqTargetRates[8].rates.text, g_brqTargetRates[8].rates.weights, 113, NULL, &g_brqTargetRates[8].target },
    { g_brqTargetRates[9].rates.text, g_brqTargetRates[9].rates.weights, 63, NULL, &g_brqTargetRates[9].target },
    { g_brqTargetRates[10].rates.text, g_brqTargetRates[10].rates.weights, 63, NULL, &g_brqTargetRates[10].target },
    { g_brqTargetRates[11].rates.text, g_brqTargetRates[11].rates.weights, 63, NULL, &g_brqTargetRates[11].target },
    { g_brqTargetRates[12].rates.text, g_brqTargetRates[12].rates.weights, 113, NULL, &g_brqTargetRates[12].target },
    { g_brqTargetRates[13].rates.text, g_brqTargetRates[13].rates.weights, 113, NULL, &g_brqTargetRates[13].target },
    { g_brqTargetRates[14].rates.text, g_brqTargetRates[14].rates.weights, 113, NULL, &g_brqTargetRates[14].target },
    { g_brqTargetRates[15].rates.text, g_brqTargetRates[15].rates.weights, 113, NULL, &g_brqTargetRates[15].target },
    { g_brqTargetRates[16].rates.text, g_brqTargetRates[16].rates.weights, 113, NULL, &g_brqTargetRates[16].target },
    { g_brqTargetRates[17].rates.text, g_brqTargetRates[17].rates.weights, 133, NULL, &g_brqTargetRates[17].target },
    { g_brqTargetRates[18].rates.text, g_brqTargetRates[18].rates.weights, 133, NULL, &g_brqTargetRates[18].target },
    { g_brqTargetRates[19].rates.text, g_brqTargetRates[19].rates.weights, 133, NULL, &g_brqTargetRates[19].target },
    { g_brqTargetRates[20].rates.text, g_brqTargetRates[20].rates.weights, 133, NULL, &g_brqTargetRates[20].target },
    { g_brqTargetRates[21].rates.text, g_brqTargetRates[21].rates.weights, 153, NULL, &g_brqTargetRates[21].target }
};

/* Class 0x0a: 25 entries. */
BrqItemRates g_brqAreaRates[25] = {
    { { 0x1d6e, 0x1d78 }, { 20, 22, 14, 6, 256, 240, 240, 240 } },
    { { 0x1d94, 0x1d9e }, { 56, 22, 12, 10, 256, 240, 240, 240 } },
    { { 0x1dbe, 0x1dc8 }, { 20, 27, 20, 15, 256, 240, 240, 240 } },
    { { 0x1de4, 0x1dee }, { 20, 20, 12, 17, 256, 240, 240, 240 } },
    { { 0x1e0a, 0x1e14 }, { 20, 20, 12, 19, 256, 240, 240, 240 } },
    { { 0x1e30, 0x1e38 }, { 0, 6, 9, 2, 256, 240, 240, 240 } },
    { { 0x1e52, 0x1e5c }, { 0, 6, 9, 2, 256, 240, 240, 240 } },
    { { 0x1e78, 0x1e82 }, { 0, 6, 9, 2, 256, 240, 240, 240 } },
    { { 0x1e9c, 0x1ea6 }, { 0, 1, 2, 2, 256, 240, 240, 240 } },
    { { 0x1ec2, 0x1ecc }, { 0, 6, 9, 2, 256, 240, 240, 240 } },
    { { 0x1ee8, 0x1ef2 }, { 0, 5, 9, 2, 256, 250, 250, 250 } },
    { { 0x1f0e, 0x1f18 }, { 0, 8, 5, 7, 256, 250, 250, 250 } },
    { { 0x1f34, 0x1f3e }, { 20, 2, 10, 18, 256, 240, 240, 240 } },
    { { 0x1f84, 0x1f8c }, { 20, 3, 6, 5, 256, 250, 250, 250 } },
    { { 0x1fa4, 0x1fae }, { 10, 4, 12, 14, 256, 250, 250, 250 } },
    { { 0x1fd2, 0x1fdc }, { 0, 0, 0, 0, 256, 250, 250, 250 } },
    { { 0x1ff8, 0x2002 }, { 0, 15, 8, 7, 256, 250, 250, 250 } },
    { { 0x2022, 0x202c }, { 20, 6, 6, 8, 256, 250, 250, 250 } },
    { { 0x2060, 0x206a }, { 0, 3, 17, 23, 256, 250, 250, 250 } },
    { { 0x20ae, 0x20b8 }, { 10, 22, 20, 28, 256, 250, 250, 250 } },
    { { 0x20d2, 0x20dc }, { 10, 17, 19, 14, 256, 250, 250, 250 } },
    { { 0x20fa, 0x2104 }, { 20, 21, 20, 29, 256, 250, 250, 250 } },
    { { 0x212a, 0x2134 }, { 10, 8, 9, 15, 256, 250, 250, 250 } },
    { { 0x2178, 0x2182 }, { 0, 4, 5, 5, 256, 30, 30, 30 } },
    { { 0x21a4, 0x21ae }, { 0, 2, 2, 4, 256, 30, 30, 30 } }
};

BrqItemInfo g_brqAreaItems[25] = {
    { g_brqAreaRates[0].text, g_brqAreaRates[0].weights, 40, NULL, NULL },
    { g_brqAreaRates[1].text, g_brqAreaRates[1].weights, 40, NULL, NULL },
    { g_brqAreaRates[2].text, g_brqAreaRates[2].weights, 40, NULL, NULL },
    { g_brqAreaRates[3].text, g_brqAreaRates[3].weights, 40, NULL, NULL },
    { g_brqAreaRates[4].text, g_brqAreaRates[4].weights, 40, NULL, NULL },
    { g_brqAreaRates[5].text, g_brqAreaRates[5].weights, 40, NULL, NULL },
    { g_brqAreaRates[6].text, g_brqAreaRates[6].weights, 40, NULL, NULL },
    { g_brqAreaRates[7].text, g_brqAreaRates[7].weights, 40, NULL, NULL },
    { g_brqAreaRates[8].text, g_brqAreaRates[8].weights, 40, NULL, NULL },
    { g_brqAreaRates[9].text, g_brqAreaRates[9].weights, 40, NULL, NULL },
    { g_brqAreaRates[10].text, g_brqAreaRates[10].weights, 40, NULL, NULL },
    { g_brqAreaRates[11].text, g_brqAreaRates[11].weights, 40, NULL, NULL },
    { g_brqAreaRates[12].text, g_brqAreaRates[12].weights, 40, NULL, NULL },
    { g_brqAreaRates[13].text, g_brqAreaRates[13].weights, 40, NULL, NULL },
    { g_brqAreaRates[14].text, g_brqAreaRates[14].weights, 40, NULL, NULL },
    { g_brqAreaRates[15].text, g_brqAreaRates[15].weights, 40, NULL, NULL },
    { g_brqAreaRates[16].text, g_brqAreaRates[16].weights, 40, NULL, NULL },
    { g_brqAreaRates[17].text, g_brqAreaRates[17].weights, 40, NULL, NULL },
    { g_brqAreaRates[18].text, g_brqAreaRates[18].weights, 40, NULL, NULL },
    { g_brqAreaRates[19].text, g_brqAreaRates[19].weights, 40, NULL, NULL },
    { g_brqAreaRates[20].text, g_brqAreaRates[20].weights, 40, NULL, NULL },
    { g_brqAreaRates[21].text, g_brqAreaRates[21].weights, 40, NULL, NULL },
    { g_brqAreaRates[22].text, g_brqAreaRates[22].weights, 40, NULL, NULL },
    { g_brqAreaRates[23].text, g_brqAreaRates[23].weights, 40, NULL, NULL },
    { g_brqAreaRates[24].text, g_brqAreaRates[24].weights, 40, NULL, NULL }
};

/* Class 0x0b: 22 entries. */
BrqItemRates g_item0b01 = { { 0x21c8, 0x21d2 }, { 0, 40, 26, 22, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b01Levels[3] = { { 1, 4 }, { 2, 8 }, { 3, 4 } };
BrqItemRates g_item0b02 = { { 0x21f4, 0x21fe }, { 0, 15, 17, 20, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b02Levels[3] = { { 2, 7 }, { 3, 8 }, { 4, 1 } };
BrqItemRates g_item0b03 = { { 0x2218, 0x2222 }, { 0, 15, 17, 18, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b03Levels[3] = { { 2, 4 }, { 3, 8 }, { 4, 4 } };
BrqItemRates g_item0b04 = { { 0x223c, 0x2246 }, { 0, 20, 25, 25, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b04Levels[3] = { { 2, 6 }, { 3, 8 }, { 4, 2 } };
BrqItemRates g_item0b05 = { { 0x2262, 0x226c }, { 0, 20, 20, 5, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b05Levels[3] = { { 3, 7 }, { 4, 8 }, { 5, 1 } };
BrqItemRates g_item0b06 = { { 0x2286, 0x2290 }, { 0, 10, 10, 5, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b06Levels[3] = { { 3, 7 }, { 4, 8 }, { 5, 1 } };
BrqItemRates g_item0b07 = { { 0x22aa, 0x22b4 }, { 0, 20, 20, 7, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b07Levels[3] = { { 3, 7 }, { 4, 8 }, { 5, 1 } };
BrqItemRates g_item0b08 = { { 0x22ce, 0x22d8 }, { 0, 10, 8, 14, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b08Levels[3] = { { 2, 7 }, { 3, 8 }, { 4, 1 } };
BrqItemRates g_item0b09 = { { 0x2310, 0x231a }, { 0, 10, 6, 12, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b09Levels[3] = { { 2, 7 }, { 3, 8 }, { 4, 1 } };
BrqItemRates g_item0b0a = { { 0x2352, 0x235c }, { 0, 10, 10, 16, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b0aLevels[3] = { { 2, 7 }, { 3, 8 }, { 4, 1 } };
BrqItemRates g_item0b0b = { { 0x2394, 0x239e }, { 0, 5, 10, 19, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b0bLevels[1] = { { 1, 16 } };
BrqItemRates g_item0b0c = { { 0x23d6, 0x23e0 }, { 0, 1, 2, 3, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b0cLevels[3] = { { 2, 6 }, { 3, 8 }, { 4, 2 } };
BrqItemRates g_item0b0d = { { 0x2416, 0x241e }, { 0, 20, 10, 8, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b0dLevels[3] = { { 1, 10 }, { 2, 4 }, { 3, 2 } };
BrqItemRates g_item0b0e = { { 0x2446, 0x2450 }, { 0, 16, 14, 10, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b0eLevels[3] = { { 1, 10 }, { 2, 5 }, { 3, 1 } };
BrqItemRates g_item0b0f = { { 0x2468, 0x2472 }, { 0, 2, 4, 6, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b0fLevels[3] = { { 2, 2 }, { 3, 8 }, { 4, 6 } };
BrqItemRates g_item0b10 = { { 0x24aa, 0x24b4 }, { 0, 1, 2, 3, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b10Levels[3] = { { 2, 2 }, { 3, 8 }, { 4, 6 } };
BrqItemRates g_item0b11 = { { 0x24ea, 0x24f4 }, { 0, 1, 3, 10, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b11Levels[3] = { { 2, 6 }, { 3, 8 }, { 4, 2 } };
BrqItemRates g_item0b12 = { { 0x251a, 0x2524 }, { 0, 1, 2, 3, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b12Levels[3] = { { 2, 6 }, { 3, 8 }, { 4, 2 } };
BrqItemRates g_item0b13 = { { 0x2546, 0x2550 }, { 0, 6, 18, 26, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b13Levels[3] = { { 2, 6 }, { 3, 8 }, { 4, 2 } };
BrqItemRates g_item0b14 = { { 0x2578, 0x2582 }, { 0, 5, 10, 10, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b14Levels[1] = { { 1, 16 } };
BrqItemRates g_item0b15 = { { 0x25a8, 0x25b2 }, { 0, 20, 18, 10, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b15Levels[4] = { { 1, 4 }, { 2, 9 }, { 3, 2 }, { 4, 1 } };
BrqItemRates g_item0b16 = { { 0x25d0, 0x25da }, { 0, 8, 4, 4, 256, 256, 256, 256 } };
BrqLevelWeight g_item0b16Levels[3] = { { 2, 6 }, { 3, 8 }, { 4, 2 } };

BrqItemInfo g_brqTraps[22] = {
    { g_item0b01.text, g_item0b01.weights, 0, g_item0b01Levels, NULL },
    { g_item0b02.text, g_item0b02.weights, 0, g_item0b02Levels, NULL },
    { g_item0b03.text, g_item0b03.weights, 0, g_item0b03Levels, NULL },
    { g_item0b04.text, g_item0b04.weights, 0, g_item0b04Levels, NULL },
    { g_item0b05.text, g_item0b05.weights, 0, g_item0b05Levels, NULL },
    { g_item0b06.text, g_item0b06.weights, 0, g_item0b06Levels, NULL },
    { g_item0b07.text, g_item0b07.weights, 0, g_item0b07Levels, NULL },
    { g_item0b08.text, g_item0b08.weights, 0, g_item0b08Levels, NULL },
    { g_item0b09.text, g_item0b09.weights, 0, g_item0b09Levels, NULL },
    { g_item0b0a.text, g_item0b0a.weights, 0, g_item0b0aLevels, NULL },
    { g_item0b0b.text, g_item0b0b.weights, 0, g_item0b0bLevels, NULL },
    { g_item0b0c.text, g_item0b0c.weights, 0, g_item0b0cLevels, NULL },
    { g_item0b0d.text, g_item0b0d.weights, 0, g_item0b0dLevels, NULL },
    { g_item0b0e.text, g_item0b0e.weights, 0, g_item0b0eLevels, NULL },
    { g_item0b0f.text, g_item0b0f.weights, 0, g_item0b0fLevels, NULL },
    { g_item0b10.text, g_item0b10.weights, 0, g_item0b10Levels, NULL },
    { g_item0b11.text, g_item0b11.weights, 0, g_item0b11Levels, NULL },
    { g_item0b12.text, g_item0b12.weights, 0, g_item0b12Levels, NULL },
    { g_item0b13.text, g_item0b13.weights, 0, g_item0b13Levels, NULL },
    { g_item0b14.text, g_item0b14.weights, 0, g_item0b14Levels, NULL },
    { g_item0b15.text, g_item0b15.weights, 0, g_item0b15Levels, NULL },
    { g_item0b16.text, g_item0b16.weights, 0, g_item0b16Levels, NULL }
};

/* Class 0x0c: 25 entries. */
BrqItemRates g_item0c01 = { { 0x260e, 0x2614 }, { 20, 10, 16, 2, 256, 80, 80, 80 } };
BrqLevelWeight g_item0c01Levels[3] = { { 5, 2 }, { 4, 10 }, { 3, 4 } };
BrqItemRates g_item0c02 = { { 0x263e, 0x2644 }, { 30, 16, 25, 28, 256, 80, 60, 50 } };
BrqLevelWeight g_item0c02Levels[3] = { { 5, 2 }, { 4, 10 }, { 3, 4 } };
BrqItemRates g_item0c03 = { { 0x2680, 0x2688 }, { 35, 20, 22, 19, 256, 90, 70, 50 } };
BrqLevelWeight g_item0c03Levels[3] = { { 5, 2 }, { 4, 10 }, { 3, 4 } };
BrqItemRates g_item0c04 = { { 0x26b6, 0x26bc }, { 35, 11, 20, 22, 256, 240, 100, 50 } };
BrqLevelWeight g_item0c04Levels[3] = { { 5, 2 }, { 4, 10 }, { 3, 4 } };
BrqItemRates g_item0c05 = { { 0x26d6, 0x26dc }, { 0, 7, 7, 9, 256, 50, 90, 50 } };
BrqLevelWeight g_item0c05Levels[3] = { { 5, 2 }, { 4, 10 }, { 3, 4 } };
BrqItemRates g_item0c06 = { { 0x270c, 0x2714 }, { 20, 4, 15, 15, 256, 50, 250, 150 } };
BrqLevelWeight g_item0c06Levels[2] = { { 3, 3 }, { 2, 13 } };
BrqItemRates g_item0c07 = { { 0x273c, 0x2742 }, { 0, 5, 2, 2, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c07Levels[3] = { { 4, 1 }, { 3, 5 }, { 2, 10 } };
BrqItemRates g_item0c08 = { { 0x274c, 0x2752 }, { 0, 5, 5, 5, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c08Levels[3] = { { 4, 1 }, { 3, 5 }, { 2, 10 } };
BrqItemRates g_item0c09 = { { 0x275e, 0x2764 }, { 0, 5, 8, 8, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c09Levels[3] = { { 4, 1 }, { 3, 5 }, { 2, 10 } };
BrqItemRates g_item0c0a = { { 0x276e, 0x2776 }, { 0, 5, 10, 12, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c0aLevels[3] = { { 4, 1 }, { 3, 5 }, { 2, 10 } };
BrqItemRates g_item0c0b = { { 0x2782, 0x278a }, { 0, 5, 10, 10, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c0bLevels[3] = { { 4, 1 }, { 3, 5 }, { 2, 10 } };
BrqItemRates g_item0c0c = { { 0x2796, 0x279c }, { 0, 5, 12, 6, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c0cLevels[3] = { { 4, 1 }, { 3, 5 }, { 2, 10 } };
BrqItemRates g_item0c0d = { { 0x27a8, 0x27ae }, { 0, 2, 6, 10, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c0dLevels[3] = { { 4, 1 }, { 3, 5 }, { 2, 10 } };
BrqItemRates g_item0c0e = { { 0x27ba, 0x27c2 }, { 15, 5, 5, 6, 256, 230, 100, 50 } };
BrqLevelWeight g_item0c0eLevels[3] = { { 4, 4 }, { 3, 6 }, { 2, 6 } };
BrqItemRates g_item0c0f = { { 0x27ec, 0x27f2 }, { 0, 0, 0, 0, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c0fLevels[3] = { { 4, 3 }, { 3, 5 }, { 2, 8 } };
BrqItemRates g_item0c10 = { { 0x280c, 0x2814 }, { 25, 23, 21, 7, 256, 150, 50, 50 } };
BrqLevelWeight g_item0c10Levels[3] = { { 4, 1 }, { 3, 3 }, { 2, 12 } };
BrqItemRates g_item0c11 = { { 0x283c, 0x2842 }, { 0, 0, 0, 0, 256, 150, 50, 50 } };
BrqLevelWeight g_item0c11Levels[3] = { { 4, 1 }, { 3, 3 }, { 2, 12 } };
BrqItemRates g_item0c12 = { { 0x286c, 0x2874 }, { 20, 25, 10, 10, 256, 150, 50, 50 } };
BrqLevelWeight g_item0c12Levels[3] = { { 4, 2 }, { 3, 4 }, { 2, 10 } };
BrqItemRates g_item0c13 = { { 0x2892, 0x289a }, { 0, 2, 3, 5, 256, 250, 250, 250 } };
BrqLevelWeight g_item0c13Levels[3] = { { 4, 2 }, { 3, 4 }, { 2, 10 } };
BrqItemRates g_item0c14 = { { 0x28c6, 0x28cc }, { 0, 2, 8, 14, 256, 254, 180, 150 } };
BrqLevelWeight g_item0c14Levels[3] = { { 3, 4 }, { 2, 11 }, { 1, 1 } };
BrqItemRates g_item0c15 = { { 0x28e0, 0x28e8 }, { 20, 20, 20, 20, 256, 200, 190, 50 } };
BrqLevelWeight g_item0c15Levels[3] = { { 7, 1 }, { 5, 5 }, { 4, 10 } };
BrqItemRates g_item0c16 = { { 0x2902, 0x2908 }, { 0, 10, 3, 8, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c16Levels[1] = { { 1, 16 } };
BrqItemRates g_item0c17 = { { 0x293e, 0x2944 }, { 0, 5, 3, 2, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c17Levels[1] = { { 1, 16 } };
BrqItemRates g_item0c18 = { { 0x2982, 0x298a }, { 36, 32, 20, 7, 256, 50, 50, 50 } };
BrqLevelWeight g_item0c18Levels[3] = { { 2, 2 }, { 3, 8 }, { 4, 6 } };
BrqItemRates g_item0c19 = { { 0x29c0, 0x29c8 }, { 0, 32, 5, 29, 256, 250, 230, 210 } };
BrqLevelWeight g_item0c19Levels[2] = { { 2, 6 }, { 1, 10 } };

BrqItemInfo g_brqClass12[25] = {
    { g_item0c01.text, g_item0c01.weights, 88, g_item0c01Levels, NULL },
    { g_item0c02.text, g_item0c02.weights, 85, g_item0c02Levels, NULL },
    { g_item0c03.text, g_item0c03.weights, 82, g_item0c03Levels, NULL },
    { g_item0c04.text, g_item0c04.weights, 82, g_item0c04Levels, NULL },
    { g_item0c05.text, g_item0c05.weights, 82, g_item0c05Levels, NULL },
    { g_item0c06.text, g_item0c06.weights, 92, g_item0c06Levels, NULL },
    { g_item0c07.text, g_item0c07.weights, 0, g_item0c07Levels, NULL },
    { g_item0c08.text, g_item0c08.weights, 0, g_item0c08Levels, NULL },
    { g_item0c09.text, g_item0c09.weights, 0, g_item0c09Levels, NULL },
    { g_item0c0a.text, g_item0c0a.weights, 0, g_item0c0aLevels, NULL },
    { g_item0c0b.text, g_item0c0b.weights, 0, g_item0c0bLevels, NULL },
    { g_item0c0c.text, g_item0c0c.weights, 0, g_item0c0cLevels, NULL },
    { g_item0c0d.text, g_item0c0d.weights, 0, g_item0c0dLevels, NULL },
    { g_item0c0e.text, g_item0c0e.weights, 0, g_item0c0eLevels, NULL },
    { g_item0c0f.text, g_item0c0f.weights, 0, g_item0c0fLevels, NULL },
    { g_item0c10.text, g_item0c10.weights, 0, g_item0c10Levels, NULL },
    { g_item0c11.text, g_item0c11.weights, 0, g_item0c11Levels, NULL },
    { g_item0c12.text, g_item0c12.weights, 0, g_item0c12Levels, NULL },
    { g_item0c13.text, g_item0c13.weights, 92, g_item0c13Levels, NULL },
    { g_item0c14.text, g_item0c14.weights, 0, g_item0c14Levels, NULL },
    { g_item0c15.text, g_item0c15.weights, 0, g_item0c15Levels, NULL },
    { g_item0c16.text, g_item0c16.weights, 90, g_item0c16Levels, NULL },
    { g_item0c17.text, g_item0c17.weights, 90, g_item0c17Levels, NULL },
    { g_item0c18.text, g_item0c18.weights, 0, g_item0c18Levels, NULL },
    { g_item0c19.text, g_item0c19.weights, 70, g_item0c19Levels, NULL }
};

/* Class 0x0d: 24 entries. */
BrqItemRates g_item0d01 = { { 0x2a0a, 0x2a10 }, { 0, 12, 1, 4, 256, 208, 228, 238 } };
BrqLevelWeight g_item0d01Levels[6] = {
    { 0x0d05, 3 }, { 0x0d06, 3 }, { 0x0d07, 3 }, { 0x0d08, 2 },
    { 0x0d11, 3 }, { 0x0d02, 2 }
};
Uint16 g_item0d01Targets[6] = { 0, 0, 0, 0, 0, 0 };
BrqItemRates g_item0d02 = { { 0x2a3e, 0x2a44 }, { 0, 20, 21, 19, 256, 230, 240, 250 } };
Uint16 g_item0d02Targets[6] = { 0x3001, 0, 49, 0xfffe, 1, 0 };
BrqItemRates g_item0d03 = { { 0x2a6c, 0x2a72 }, { 0, 20, 21, 9, 256, 230, 240, 250 } };
Uint16 g_item0d03Targets[6] = { 0x3001, 0, 49, 0xfffe, 2, 0 };
BrqItemRates g_item0d04 = { { 0x2a9a, 0x2aa0 }, { 0, 15, 22, 9, 256, 220, 230, 240 } };
Uint16 g_item0d04Targets[6] = { 0x3001, 0, 49, 0xfffe, 4, 0 };
BrqItemRates g_item0d05 = { { 0x2ac8, 0x2ad0 }, { 0, 25, 32, 32, 256, 200, 210, 220 } };
BrqLevelWeight g_item0d05Levels[5] = {
    { 10, 1 }, { 12, 2 }, { 15, 5 }, { 20, 4 },
    { 25, 4 }
};
Uint16 g_item0d05Targets[6] = { 0x3000, 0, 49, 0xfffe, 0, 0 };
BrqItemRates g_item0d06 = { { 0x2af6, 0x2afe }, { 0, 25, 30, 37, 256, 210, 220, 240 } };
BrqLevelWeight g_item0d06Levels[5] = {
    { 10, 4 }, { 12, 4 }, { 15, 4 }, { 20, 2 },
    { 25, 2 }
};
Uint16 g_item0d06Targets[6] = { 0x3000, 0, 49, 0xfffe, 0, 0 };
BrqItemRates g_item0d07 = { { 0x2b18, 0x2b1e }, { 0, 7, 10, 6, 256, 210, 220, 240 } };
BrqLevelWeight g_item0d07Levels[2] = { { 2, 12 }, { 1, 4 } };
Uint16 g_item0d07Targets[6] = { 0x3000, 0, 49, 0xfffe, 0, 0 };
BrqItemRates g_item0d08 = { { 0x2b36, 0x2b3c }, { 0, 5, 6, 12, 256, 230, 240, 250 } };
BrqLevelWeight g_item0d08Levels[2] = { { 2, 10 }, { 1, 6 } };
Uint16 g_item0d08Targets[6] = { 0x3000, 0, 49, 0xfffe, 0, 0 };
BrqItemRates g_item0d09 = { { 0x2b54, 0x2b5a }, { 0, 18, 11, 10, 256, 230, 240, 250 } };
BrqLevelWeight g_item0d09Levels[5] = {
    { 30, 2 }, { 25, 2 }, { 20, 2 }, { 15, 4 },
    { 10, 6 }
};
Uint16 g_item0d09Targets[6] = { 0x3000, 0, 49, 0xfffe, 0, 0 };
BrqItemRates g_item0d0a = { { 0x2b74, 0x2b7a }, { 0, 1, 10, 9, 256, 220, 230, 240 } };
Uint16 g_item0d0aTargets[6] = { 0x3004, 0, 49, 0xfffe, 256, 0 };
BrqItemRates g_item0d0b = { { 0x2b96, 0x2b9c }, { 0, 2, 8, 15, 256, 220, 230, 240 } };
Uint16 g_item0d0bTargets[6] = { 0x3004, 0, 49, 0xfffe, 512, 0 };
BrqItemRates g_item0d0c = { { 0x2bba, 0x2bc0 }, { 0, 10, 4, 18, 256, 220, 230, 240 } };
Uint16 g_item0d0cTargets[6] = { 0x3004, 0, 49, 0xfffe, 0x0400, 0 };
BrqItemRates g_item0d0d = { { 0x2bdc, 0x2be4 }, { 0, 2, 13, 2, 256, 220, 230, 240 } };
Uint16 g_item0d0dTargets[6] = { 0x3004, 0, 49, 0xfffe, 0x0800, 0 };
BrqItemRates g_item0d0e = { { 0x2c02, 0x2c0a }, { 0, 6, 10, 8, 256, 200, 200, 200 } };
Uint16 g_item0d0eTargets[6] = { 0x3004, 0, 49, 0xfffe, 0x1000, 0 };
BrqItemRates g_item0d0f = { { 0x2c28, 0x2c2e }, { 0, 6, 10, 0, 256, 200, 200, 200 } };
Uint16 g_item0d0fTargets[6] = { 0x3004, 0, 49, 0xfffe, 0x2000, 0 };
BrqItemRates g_item0d10 = { { 0x2c4c, 0x2c54 }, { 0, 1, 10, 6, 256, 200, 200, 200 } };
Uint16 g_item0d10Targets[6] = { 0x3004, 0, 49, 0xfffe, 0x4000, 0 };
BrqItemRates g_item0d11 = { { 0x2c72, 0x2c7a }, { 0, 19, 20, 14, 256, 200, 200, 200 } };
Uint16 g_item0d11Targets[6] = { 0x3001, 0, 49, 0xfffe, 0, 0 };
BrqItemRates g_item0d12 = { { 0x2ca0, 0x2ca8 }, { 0, 30, 3, 20, 256, 254, 250, 250 } };
Uint16 g_item0d12Targets[6] = { 0x1fff, 0, 249, 0xfffe, 0, 0 };
BrqItemRates g_item0d13 = { { 0x2cc0, 0x2cc6 }, { 0, 0, 0, 0, 256, 200, 200, 200 } };
Uint16 g_item0d13Targets[6] = { 0x1040, 0, 48, 0, 0, 0 };
BrqItemRates g_item0d14 = { { 0x2ce4, 0x2cec }, { 0, 20, 2, 1, 256, 200, 200, 200 } };
Uint16 g_item0d14Targets[6] = { 0x1040, 0, 48, 0, 0, 0 };
BrqItemRates g_item0d15 = { { 0x2d06, 0x2d0e }, { 0, 0, 0, 5, 256, 20, 20, 20 } };
BrqLevelWeight g_item0d15Levels[3] = { { 1, 10 }, { 2, 4 }, { 3, 2 } };
Uint16 g_item0d15Targets[6] = { 0x1000, 0, 255, 0xfffe, 0, 0 };
BrqItemRates g_item0d16 = { { 0x2d48, 0x2d50 }, { 0, 10, 10, 5, 256, 20, 20, 20 } };
Uint16 g_item0d16Targets[6] = { 0x1fff, 0, 127, 0xfffe, 0, 0 };
BrqItemRates g_item0d17 = { { 0x2d6c, 0x2d74 }, { 0, 0, 0, 11, 256, 200, 200, 200 } };
Uint16 g_item0d17Targets[6] = { 0x1000, 0, 176, 0, 0, 0 };
BrqItemRates g_item0d18 = { { 0x2d8a, 0x2d92 }, { 0, 2, 2, 4, 256, 200, 200, 200 } };
Uint16 g_item0d18Targets[6] = { 0x1000, 0, 80, 0, 0, 0 };

BrqItemInfo g_brqAttributes[24] = {
    { g_item0d01.text, g_item0d01.weights, 70, g_item0d01Levels, g_item0d01Targets },
    { g_item0d02.text, g_item0d02.weights, 70, NULL, g_item0d02Targets },
    { g_item0d03.text, g_item0d03.weights, 70, NULL, g_item0d03Targets },
    { g_item0d04.text, g_item0d04.weights, 70, NULL, g_item0d04Targets },
    { g_item0d05.text, g_item0d05.weights, 90, g_item0d05Levels, g_item0d05Targets },
    { g_item0d06.text, g_item0d06.weights, 90, g_item0d06Levels, g_item0d06Targets },
    { g_item0d07.text, g_item0d07.weights, 90, g_item0d07Levels, g_item0d07Targets },
    { g_item0d08.text, g_item0d08.weights, 90, g_item0d08Levels, g_item0d08Targets },
    { g_item0d09.text, g_item0d09.weights, 90, g_item0d09Levels, g_item0d09Targets },
    { g_item0d0a.text, g_item0d0a.weights, 60, NULL, g_item0d0aTargets },
    { g_item0d0b.text, g_item0d0b.weights, 60, NULL, g_item0d0bTargets },
    { g_item0d0c.text, g_item0d0c.weights, 90, NULL, g_item0d0cTargets },
    { g_item0d0d.text, g_item0d0d.weights, 60, NULL, g_item0d0dTargets },
    { g_item0d0e.text, g_item0d0e.weights, 60, NULL, g_item0d0eTargets },
    { g_item0d0f.text, g_item0d0f.weights, 60, NULL, g_item0d0fTargets },
    { g_item0d10.text, g_item0d10.weights, 60, NULL, g_item0d10Targets },
    { g_item0d11.text, g_item0d11.weights, 90, NULL, g_item0d11Targets },
    { g_item0d12.text, g_item0d12.weights, 90, NULL, g_item0d12Targets },
    { g_item0d13.text, g_item0d13.weights, 81, NULL, g_item0d13Targets },
    { g_item0d14.text, g_item0d14.weights, 81, NULL, g_item0d14Targets },
    { g_item0d15.text, g_item0d15.weights, 81, g_item0d15Levels, g_item0d15Targets },
    { g_item0d16.text, g_item0d16.weights, 0, NULL, g_item0d16Targets },
    { g_item0d17.text, g_item0d17.weights, 25, NULL, g_item0d17Targets },
    { g_item0d18.text, g_item0d18.weights, 3, NULL, g_item0d18Targets }
};

/* Class 0x0e: 7 entries. */
Uint16 g_brqSpecialText[7][2] = {
    { 0x2d9e, 0x2daa }, { 0x2dbc, 0x2dc6 },
    { 0x2dd6, 0x2de0 }, { 0x2df0, 0x2dfc },
    { 0x2e0e, 0x2e18 }, { 0x2e28, 0x2e32 },
    { 0x2e42, 0x2e4e }
};

BrqItemInfo g_brqClass14[7] = {
    { g_brqSpecialText[0], NULL, 120, 0, NULL, NULL },
    { g_brqSpecialText[1], NULL, 120, 0, NULL, NULL },
    { g_brqSpecialText[2], NULL, 120, 0, NULL, NULL },
    { g_brqSpecialText[3], NULL, 120, 0, NULL, NULL },
    { g_brqSpecialText[4], NULL, 120, 0, NULL, NULL },
    { g_brqSpecialText[5], NULL, 120, 0, NULL, NULL },
    { g_brqSpecialText[6], NULL, 120, 0, NULL, NULL }
};

BrqItemInfo *g_brq_item_classes[14] = {
    g_brqWeapons, g_brqClass02, g_brqArmor,
    g_brqAccessories, g_brqClass05, g_brqClass06,
    g_brqClass07, g_brqClass08, g_brqTargetItems,
    g_brqAreaItems, g_brqTraps, g_brqClass12,
    g_brqAttributes, g_brqClass14
};

/* Initial, shallow (1-6), middle (7-12), and deep floors. */
Uint16 g_brqClassWeights[4][13] = {
    { 40, 0, 35, 13, 30, 30, 26, 30, 10, 30, 0, 12, 0 },
    { 27, 0, 22, 8, 16, 20, 10, 31, 30, 32, 10, 32, 18 },
    { 13, 0, 11, 16, 20, 22, 25, 30, 10, 28, 22, 29, 30 },
    { 14, 0, 6, 13, 18, 19, 30, 30, 10, 30, 30, 30, 26 }
};
Uint16 *g_brq_item_weights[4] = {
    g_brqClassWeights[0], g_brqClassWeights[1],
    g_brqClassWeights[2], g_brqClassWeights[3]
};
