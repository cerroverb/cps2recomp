// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 cps2recomp contributors. Part of cps2recomp.
//
// Mercs (World 900302): names for what is known of the game's memory, with how each was found (PROGRESS.md has more).
// The game keeps its variables below A5 = FF8000 (at FF0xxx: the code reaches them as -0x7xxx(a5)).
#pragma once

#include "game.h"
#include "lift.h"
#include "machine.h"

namespace cps2recomp::mercs {

constexpr uint32_t kVars = 0xFF8000; // A5

// --- The show (the attract), run by the board's first task as a plain loop of calls (0013CA): the region's notice
// (the USA set's only, 0013F4), the story and the three Mercs (00CA9E), the title (001454), a demonstration (00173A),
// the title, the ranking (001690), a demonstration, the title, the ranking, and round again (0013F0). Found with
// pictures every 400 frames over three loops. Attract mode leaves parts out by passing their calls (modes.cpp).
constexpr uint32_t kShowStory = 0x0013CE; // jsr 00CA9E (6 bytes)
constexpr uint32_t kShowTitle1 = 0x0013D4, kShowTitle2 = 0x0013DC, kShowTitle3 = 0x0013E8; // bsr 001454 (4 bytes each)
constexpr uint32_t kShowDemonstration1 = 0x0013D8, kShowDemonstration2 = 0x0013E4;        // bsr 00173A
constexpr uint32_t kShowRanking1 = 0x0013E0, kShowRanking2 = 0x0013EC;                    // bsr 001690
constexpr uint32_t kTitle = 0x001454; // the title's own routine: "Straight to the title" ends as it is called

// --- Coins and credits. A5-7186 (FF0E7A) is 0x80 from the first credit to the game over (the board then reads the
// players' controls: 0004B6) and 0 while the show runs. Each player has a byte of credits, at FF0F5F, FF0F67 and
// FF0F6F (one record of 8 bytes each from FF0F58: found inserting coins at each slot; with one coin slot all are
// player 1's). A5-710A (FF0EF6) is 0x88 with one coin slot, A5-7109 (FF0EF7) 0x88 in the two players' mode (bank B,
// bits 3 and 4, read at 0010CE and 0010E8; three slots in the two players' mode stops the board at an error, 001114).
constexpr uint32_t kCreditMode = kVars - 0x7186;
constexpr uint32_t kCredits = 0xFF0F5F, kCreditsSize = 8;
constexpr uint32_t Credits(int n) {
    return kCredits + kCreditsSize * static_cast<uint32_t>(n);
}
constexpr uint32_t kOneSlot = kVars - 0x710A, kTwoPlayers = kVars - 0x7109;
constexpr uint32_t kDifficulty = kVars - 0x7182; // 0-7 from bank B, bits 0-2 (00113E, the table at 00FEAA)

// --- The players. Each has a state byte, A5-7185, -7184 and -7183 (FF0E7B-FF0E7D): 0 out, 0x40 being brought in,
// 0x80 playing, 0x20 at the continue's countdown (pictures and dumps through a game, its continue and three players).
constexpr int kPlayers = 3;
constexpr uint32_t kPlayerState = kVars - 0x7185;
constexpr uint8_t kStatePlaying = 0x80;
// Their records, 0xB0 bytes each, from FF1150 (FF1150, FF1200, FF12B0: found by their health in a game of three)
constexpr uint32_t kPlayer = 0xFF1150, kPlayerSize = 0xB0;
constexpr uint32_t Player(int n) {
    return kPlayer + kPlayerSize * static_cast<uint32_t>(n);
}
constexpr uint32_t kHealth = 0x25;     // byte: what is left (0x20 a new player's; 0059DC takes a hit off it)
constexpr uint32_t kHealthMost = 0x31; // byte: the most it can be (set with it at 00306A)
constexpr uint32_t kMegaCrash = 0x2C;  // byte, BCD: the Mega Crashes left (005E22 adds one for an item, up to 99)
// The damage: 0059DC subtracts d0 from the health (a2: +25, or +58 while riding)
constexpr uint32_t kDamage = 0x0059DC;

// --- The game: its stage (A5-7175, FF0E8B: the seven missions, 0-6), cleared as a game begins (0020B0, its set-up's
// block after it at 0020E4) and moved on at 008A92; the demonstrations put theirs in at 0017B4
constexpr uint32_t kStage = kVars - 0x7175;
constexpr int kStages = 7;
constexpr uint32_t kGameBegins = 0x0020E4;
// The clock: three digits, a byte each (A5-7135, -7134, -7133: FF0ECB-FF0ECD), set at a stage's start from the table at
// 008DCE by the stage (002D0A: 200, 200, 300, 200, 200, 300, 200) with A5-7136 so that the long is not 0, and counted
// down at 003A48 (a second at a time) while that long is not 0. 003A40 is the count's test; 003A68, past it.
constexpr uint32_t kClockCount = 0x003A40, kClockCounted = 0x003A68;

// --- The scores: eight digits, a byte each, the first the highest (A5-7088, -7080, -7078: FF0F78, FF0F80, FF0F88;
// the best at FF0F70: 0029C4 adds the points, 002A2A keeps the best). Found by the digits the panel showed.
constexpr uint32_t kScore = 0xFF0F78, kScoreSize = 8;
constexpr uint32_t Score(int n) {
    return kScore + kScoreSize * static_cast<uint32_t>(n);
}

} // namespace cps2recomp::mercs
