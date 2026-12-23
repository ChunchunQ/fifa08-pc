// Made by tools/py/make_button_table.py: the boxes of the letters in FIFA 08's button pictures. No picture data.
#pragma once
enum Shape : uint8_t { Face, Text, Stick, Guide };
struct Item { const char* key; const char* ps; int16_t x0, y0, x1, y1; bool dark; Shape shape; bool turned; };   // turned: x and y swapped
constexpr Item kItems[] = {
    { "lstick_press", "L3", 14, 7, 28, 20, true, Text, false },
    { "lstick_press", "L3", 56, 7, 70, 20, false, Text, false },
    { "rstick_press", "R3", 14, 47, 29, 60, true, Text, false },
    { "rstick_press", "R3", 56, 47, 71, 60, false, Text, false },
    { "rstick_press", "R3", 13, 147, 30, 160, true, Text, false },
    { "rstick_press", "R3", 55, 147, 72, 160, false, Text, false },
    { "lstick_press", "L3", 14, 190, 29, 202, true, Text, false },
    { "lstick_press", "L3", 56, 190, 71, 202, false, Text, false },
    { "left_shoulder", "L1", 13, 87, 32, 99, false, Text, false },
    { "right_shoulder", "R1", 51, 86, 73, 99, false, Text, false },
    { "right_shoulder", "R1", 9, 112, 31, 125, true, Text, false },
    { "left_shoulder", "L1", 55, 113, 74, 125, true, Text, false },
    { "rs", "R", 103, 20, 120, 33, false, Stick, false },
    { "ls", "L", 158, 20, 173, 33, false, Stick, false },
    { "ls", "L", 212, 20, 227, 33, true, Stick, false },
    { "rs", "R", 265, 20, 281, 33, true, Stick, false },
    { "ls", "L", 320, 20, 335, 33, false, Stick, false },
    { "rs", "R", 373, 20, 390, 33, false, Stick, false },
    { "rs", "R", 495, 20, 512, 33, false, Stick, false },
    { "ls", "L", 550, 20, 565, 33, false, Stick, false },
    { "rs", "R", 103, 74, 120, 87, true, Stick, false },
    { "rs", "R", 157, 74, 174, 87, true, Stick, false },
    { "ls", "L", 212, 74, 227, 87, false, Stick, false },
    { "rs", "R", 265, 74, 282, 87, false, Stick, false },
    { "ls", "L", 320, 74, 335, 87, true, Stick, false },
    { "ls", "L", 374, 74, 389, 87, true, Stick, false },
    { "rs", "R", 495, 74, 512, 87, true, Stick, false },
    { "ls", "L", 550, 74, 565, 87, false, Stick, false },
    { "ls", "L", 104, 128, 119, 141, true, Stick, false },
    { "ls", "L", 158, 128, 173, 141, true, Stick, false },
    { "ls", "L", 212, 128, 227, 141, true, Stick, false },
    { "ls", "L", 266, 128, 281, 141, false, Stick, false },
    { "rs", "R", 319, 128, 336, 141, false, Stick, false },
    { "rs", "R", 373, 128, 389, 141, true, Stick, false },
    { "rs", "R", 103, 182, 120, 195, true, Stick, false },
    { "rs", "R", 157, 182, 174, 195, false, Stick, false },
    { "ls", "L", 212, 182, 227, 195, false, Stick, false },
    { "ls", "L", 266, 182, 281, 195, true, Stick, false },
    { "rs", "R", 319, 182, 336, 195, false, Stick, false },
    { "rs", "R", 373, 182, 390, 195, true, Stick, false },
    { "left_trigger", "L2", 489, 117, 505, 129, true, Text, false },
    { "right_trigger", "R2", 519, 117, 538, 129, true, Text, false },
    { "left_trigger", "L2", 489, 149, 505, 161, false, Text, false },
    { "right_trigger", "R2", 519, 149, 538, 161, false, Text, false },
    { "guide", "house", 554, 114, 574, 134, true, Guide, false },
    { "guide", "house", 554, 147, 574, 167, false, Guide, false },
    { "y", "triangle", 590, 54, 607, 71, false, Face, false },
    { "y", "triangle", 618, 54, 635, 71, true, Face, false },
    { "a", "cross", 590, 82, 607, 99, true, Face, false },
    { "x", "square", 618, 82, 635, 99, true, Face, false },
    { "b", "circle", 590, 110, 607, 127, true, Face, false },
    { "b", "circle", 618, 110, 635, 127, false, Face, false },
    { "a", "cross", 590, 138, 607, 155, false, Face, false },
    { "x", "square", 618, 138, 635, 155, false, Face, false },
    { "start", "options", 459, 106, 466, 116, false, Face, false },
    { "start", "options", 459, 128, 467, 138, true, Face, false },
    { "a", "cross", 6, 4, 18, 18, false, Face, false },
    { "a", "cross", 30, 4, 42, 18, true, Face, false },
    { "b", "circle", 7, 5, 18, 19, false, Face, false },
    { "b", "circle", 31, 5, 42, 19, true, Face, false },
    { "x", "square", 5, 5, 19, 19, false, Face, false },
    { "x", "square", 29, 5, 43, 19, true, Face, false },
    { "y", "triangle", 6, 5, 18, 20, false, Face, false },
    { "y", "triangle", 30, 5, 42, 19, true, Face, false },
    { "start", "options", 6, 9, 16, 19, false, Face, true },
    { "start", "options", 28, 9, 38, 18, true, Face, true },
    { "back", "share", 5, 8, 16, 18, false, Face, true },
    { "back", "share", 28, 8, 38, 17, true, Face, true },
    { "left_shoulder", "L1", 4, 10, 17, 27, false, Text, true },
    { "left_shoulder", "L1", 24, 10, 37, 27, true, Text, true },
    { "right_shoulder", "R1", 4, 4, 17, 23, false, Text, true },
    { "right_shoulder", "R1", 24, 4, 37, 23, true, Text, true },
    { "left_trigger", "L2", 6, 9, 19, 24, false, Text, true },
    { "left_trigger", "L2", 32, 9, 45, 24, true, Text, true },
    { "right_trigger", "R2", 6, 5, 19, 21, false, Text, true },
    { "right_trigger", "R2", 32, 5, 45, 21, true, Text, true },
    { "lstick_press", "L3", 8, 12, 21, 29, false, Text, true },
    { "lstick_press", "L3", 34, 12, 47, 29, true, Text, true },
    { "rstick_press", "R3", 8, 11, 21, 30, false, Text, true },
    { "rstick_press", "R3", 34, 11, 47, 30, true, Text, true },
    { "guide", "house", 4, 3, 22, 21, false, Guide, false },
    { "guide", "house", 32, 3, 50, 21, true, Guide, false },
    { "lstick_press", "L3", 2, 11, 15, 28, false, Text, true },
    { "lstick_press", "L3", 28, 11, 41, 28, true, Text, true },
    { "rstick_press", "R3", 2, 10, 15, 29, false, Text, true },
    { "rstick_press", "R3", 28, 10, 41, 29, true, Text, true },
    { "ls", "L", 7, 18, 24, 31, false, Stick, false },
    { "ls", "L", 37, 18, 54, 31, true, Stick, false },
    { "ls", "L", 6, 18, 23, 31, false, Stick, false },
    { "ls", "L", 35, 18, 52, 31, true, Stick, false },
    { "ls", "L", 8, 6, 21, 23, false, Stick, true },
    { "ls", "L", 38, 6, 51, 23, true, Stick, true },
    { "ls", "L", 8, 7, 21, 24, false, Stick, true },
    { "ls", "L", 37, 7, 50, 24, true, Stick, true },
    { "ls", "L", 9, 16, 22, 33, false, Stick, true },
    { "ls", "L", 39, 16, 52, 33, true, Stick, true },
    { "ls", "L", 8, 16, 21, 33, false, Stick, true },
    { "ls", "L", 37, 16, 50, 33, true, Stick, true },
    { "ls", "L", 7, 9, 24, 22, false, Stick, false },
    { "ls", "L", 37, 9, 54, 22, true, Stick, false },
    { "ls", "L", 18, 16, 31, 33, false, Stick, true },
    { "ls", "L", 68, 16, 81, 33, true, Stick, true },
    { "rs", "R", 6, 18, 25, 31, false, Stick, false },
    { "rs", "R", 36, 18, 55, 31, true, Stick, false },
    { "rs", "R", 5, 18, 24, 31, false, Stick, false },
    { "rs", "R", 34, 18, 53, 31, true, Stick, false },
    { "rs", "R", 8, 5, 21, 24, false, Stick, true },
    { "rs", "R", 38, 5, 51, 24, true, Stick, true },
    { "rs", "R", 8, 6, 21, 25, false, Stick, true },
    { "rs", "R", 37, 6, 50, 25, true, Stick, true },
    { "rs", "R", 9, 15, 22, 34, false, Stick, true },
    { "rs", "R", 39, 15, 52, 34, true, Stick, true },
    { "rs", "R", 8, 15, 21, 34, false, Stick, true },
    { "rs", "R", 37, 15, 50, 34, true, Stick, true },
    { "rs", "R", 6, 9, 25, 22, false, Stick, false },
    { "rs", "R", 36, 9, 55, 22, true, Stick, false },
    { "rs", "R", 18, 15, 31, 34, false, Stick, true },
    { "rs", "R", 68, 15, 81, 34, true, Stick, true },
    { "right_shoulder", "R1", 4, 4, 17, 23, false, Text, true },
    { "left_shoulder", "L1", 24, 10, 37, 27, true, Text, true },
    { "left_shoulder", "L1", 44, 10, 57, 27, false, Text, true },
    { "right_shoulder", "R1", 64, 4, 77, 23, true, Text, true },
    { "right_trigger", "R2", 5, 6, 21, 19, false, Text, false },
    { "left_trigger", "L2", 37, 6, 52, 19, false, Text, false },
    { "left_trigger", "L2", 9, 32, 24, 45, true, Text, false },
    { "right_trigger", "R2", 33, 32, 49, 45, true, Text, false },
};
struct Picture { uint16_t width, height; uint64_t hash; uint16_t first, count; };   // hash 0: known by its size
constexpr Picture kPictures[] = {
    { 640, 216, 0x0000000000000000ull, 0, 56 },   // icons
    { 48, 32, 0x42DFEAFB3B06A86Aull, 56, 2 },   // a
    { 48, 32, 0xF6A7B24614B93C6Eull, 58, 2 },   // b
    { 48, 32, 0xE43F139F5845BB20ull, 60, 2 },   // x
    { 48, 32, 0x8C909F081E03F9F6ull, 62, 2 },   // y
    { 44, 32, 0xB9290FC29F93F36Dull, 64, 2 },   // start
    { 44, 32, 0xC2E66F2767EE212Bull, 66, 2 },   // select
    { 40, 32, 0xAF1160C5D3A24063ull, 68, 2 },   // lb
    { 40, 32, 0xE46CA3C01F84D1A7ull, 70, 2 },   // rb
    { 52, 32, 0x572AB994EB47E694ull, 72, 2 },   // lt
    { 52, 32, 0x3BDA3D85A7CD57E0ull, 74, 2 },   // rt
    { 52, 40, 0x6927207CFBC11418ull, 76, 2 },   // l3
    { 52, 40, 0x9FFD2FF5AE1C6D8Full, 78, 2 },   // r3
    { 56, 32, 0xF3A38DFB2E6A42D9ull, 80, 2 },   // hud
    { 52, 40, 0xE2EC59C0E0CE5C8Bull, 82, 2 },   // las
    { 52, 40, 0x30D290C2034F1127ull, 84, 2 },   // ras
    { 60, 40, 0xFB244FA1A7593279ull, 86, 2 },   // las_u
    { 60, 52, 0x3B97A952AABFF0AEull, 88, 2 },   // las_ud
    { 60, 40, 0xA7D1BE0BAA67A13Eull, 90, 2 },   // las_r
    { 60, 32, 0xA250987EA4D3F7BDull, 92, 2 },   // las_none
    { 60, 52, 0xD0FE271B64308A31ull, 94, 2 },   // las_lr
    { 60, 40, 0xBA73D41B53050E0Dull, 96, 2 },   // las_l
    { 60, 40, 0x055B1F654D82212Dull, 98, 2 },   // las_d
    { 100, 52, 0x3A8E46552A8704CBull, 100, 2 },   // las_all
    { 60, 40, 0x6B8E95D2CF114FF9ull, 102, 2 },   // ras_u
    { 60, 52, 0x315B3B2C6D416224ull, 104, 2 },   // ras_ud
    { 60, 40, 0x24A47D98FA5233BFull, 106, 2 },   // ras_r
    { 60, 32, 0x417547C45DC89E63ull, 108, 2 },   // ras_none
    { 60, 52, 0xC1DF904245438B11ull, 110, 2 },   // ras_lr
    { 60, 40, 0x4B402A83A533A42Aull, 112, 2 },   // ras_l
    { 60, 40, 0x8EFC0F8DECAA088Full, 114, 2 },   // ras_d
    { 100, 52, 0x6174DE28829F33A5ull, 116, 2 },   // ras_all
    { 80, 32, 0x1C5550F0C4770171ull, 118, 4 },   // lbrb
    { 56, 52, 0x392B614A202FA3ECull, 122, 4 },   // ltrt
};
