# Mercs: progress

## How it is made (2026-12-20)

- **The ROM set** `mercs` (World 900302, the parent set): four program ROMs in two pairs and a 512 KB word-wide one
  (1 MB of 68000 code and data), twelve graphics ROMs (four of 512 KB side by side, then eight of 128 KB joined a byte
  each), the sound program and two sample ROMs, as MAME's current sets have them. Nothing is enciphered.
- **The board**: a classic CPS-1 (no QSound), its 68000 at 10 MHz; its CPS-B-12 (layer control 2C, priority masks 2A 28
  26 24, palette control 22, its ID 0402 at 20, which the program checks as it starts and stops at if wrong: 0006F2);
  its graphics mapper the PAL O224B (two banks, 0x8000 and 0x4000 tiles); player 3 at 800176 (CPS-B 36, as MAME has it).
  The monitor stands on end (MAME's ROT270): `game.vertical`.
- **Other regions**: `mercsur1` (USA 900302) and `mercsj` (Japan 900302, *Senjou no Ookami II*, in eight byte-wide
  chips) are this program but for one word, the region (the `move.b #region,-0x7188(a5)` at 0010B2: 0x45 World, 0x41
  USA, 0x4A Japan): `other_set`, `region_at` and `online_words`. `mercsu` (USA 900608) is another program (234,471
  words differ).
- **Translated code**: the toolkit as for any classic CPS-1 game. `make explore` found the code, and the ladder movie and
  a run of three players with the same script (`make record`) added what made-up play does not reach, as it seldom goes
  up a stage (34,511 instructions; 11 left to the interpreter, 8 of them data a guess took for code); the sound program,
  Capcom's CPS-1 sound driver (YM2151 and OKI MSM6295), is translated too (1,599 instructions).
- **The video**: Capcom's video library, native in the toolkit, needs `video_writes`: every `move` to a CPS-A register
  or to CPS-B's layer control, priority masks or palette control (not the C-board's coin lockout at 800174). Without it
  the native picture stays black while the board's own (`--video board`) shows the game.
- **Checked**: the translated code against the interpreter over 40,000 frames of `movies/ladder.txt` (one player in free
  play with infinite health and time, a seeded script's input up through the first missions) and two runs alike
  (`tools/check.sh`); online play's frames run again (`make check-rollback`) and two machines over a bad connection
  (`make check-online`), with every feature on.

## What is known of the game (mercs.h has the names)

- A5 is FF8000; the variables are below it, at FF0xxx (`-0x7xxx(a5)`).
- **The board's start**: the program clears work RAM, checks the CPS-B's ID, reads bank A (coins: 000746; with "2
  coins to start" all slots are 1 coin 1 credit and A5-7187 is 0x88), bank B (difficulty to A5-7182 from the table at
  00FEAA; one slot, A5-710A 0x88; two players, A5-7109 0x88: three slots in the two players' mode stops at an error,
  001114) and bank C as it goes (the demo sound at 000A62 for every sound asked for with no game on; the flip at
  000520). It shows the warning a letter at a time.
- **Tasks**: the program runs a few tasks of its own: `trap #2` (00061E) waits d0 frames; `trap #1` (000606) starts one.
- **The show**: a plain loop of calls at 0013CA: the region's notice (the USA set's, 0013F4), the story and the three
  Mercs (00CA9E), the title (001454), a demonstration (00173A: two, mission 1's and mission 2's, in turn),
  the title, the ranking (001690), a demonstration, the title, the ranking, and round again (0013F0). Attract mode
  passes the calls of the parts not wanted.
- **Coins and credits**: the frame's interrupt (000408) counts each slot's coins (000668, records of 8 bytes from
  A5-71A0); each player's credits are a byte at FF0F5F, FF0F67 and FF0F6F (all player 1's with one slot). A5-7186
  is 0x80 from the first credit to the game over, and the interrupt reads the players' controls only then (0004B6).
- **Free play**: the board has none (nothing reads bank C's first three switches): a Start pressed with no credit is
  given one, and the game takes it as a coin's.
- **A game**: each player's state, A5-7185, -7184, -7183: 0 out, 0x40 being brought in (the helicopter), 0x80
  playing, 0x20 at the continue's countdown. A new game's set-up clears them and the stage (0020A4-0020B0).
- **The stage**: A5-7175, the seven missions 0-6, moved on at 008A92; the demonstrations put theirs in at 0017B4.
  "Start at mission" puts the one chosen in after the set-up has cleared it (0020E4).
- **The clock**: three digits at A5-7135 to -7133, set at a mission's start from the table at 008DCE by the mission
  (200, 200, 300, 200, 200, 300, 200 seconds) and counted down at 003A48 while the long at A5-7136 is not 0. At 0 the
  players' game ends. Infinite time passes the count (003A40 to 003A68).
- **Players**: records of 0xB0 bytes from FF1150 (FF1150, FF1200, FF12B0): +25 health (0x20 a new player's; 0059DC
  takes a hit off, from +58 while riding), +2C Mega Crashes (BCD, up to 99: 005E22 adds an item's), +31 the most health.
- **Scores**: eight digits, a byte each, the first the highest: FF0F78, FF0F80, FF0F88 (0029C4 adds the points from
  the table at 00FEDA); the best at FF0F70.
- **The ranking**: ten records of 16 bytes from FF0FD0 (the score's eight digits, the name in eight letters), with the
  best score: kept in the saves folder (game.cfg's score_table).
- **Sound**: the sound program's table of songs is at 1002 after a byte of their number (0x5A); its music is songs
  00-12, the sound effects from 22. The show's demonstrations play 02 and 03.

- **The camera**: the second scroll screen's record at A5-6F30 (FF10D0): its place across (up the upright picture) and
  up and down (across it) as 16.16 longs, and its speeds (+10, +12: 0x100 a pixel a frame). Its routine (023EF2, every
  frame from 004438) works the speeds out from the players, at most 3 pixels a frame and only the ways the stage allows
  (A5-6F18), then from 024186 adds them, runs the stage's own scrolling (by A5-7117: the third screen's, which in
  mission 1's canyon runs 0x180 ahead and moves half as much across) and keeps the place within the stage. 004E50 draws
  a row of the second screen as the camera crosses 16 pixels (the row behind when it goes back, unless A5-70FD); 004ED8
  the third's.
- **The stage viewer**: a game begun unseen at the mission (the stage put in at 0020E4), then the camera's speeds the
  viewer's at 023EF2. The game only ever scrolls on, and its stages' own scrolling is not undone going back (mission 1's
  third screen stays ahead): the viewer goes one way (beat.h's `oneWay`) and begins the mission again at its boss. Up
  and down move it too (a vertical game's way goes up its picture). The ways are the camera's places playing each
  mission to its boss; mission 7, the airfield, keeps the game's camera.
- **The Mercs' animations**: a player's +74 is the address of three tables (each player's own, the same pictures in his
  colours 0, 1, 2): walking (rows of eight frames, a direction each, a row a step, FFFF after), aiming (sixteen frames)
  and two more animations (FFFF after each). A frame is three words: its time (low byte), the picture (+0C, from tile
  2600) and the attributes (+0A: the block and colours). 0243D2 steps them (+22 the direction, +2A the step, +23 the
  time left); 005BD4 draws each object as one block from +2, +6 less half its size, and 02461A lists it unless +40's bit
  0 (a flicker); +27 draws it in colours 1F (a flash). Player 1 is Joseph Gibson (the headset on the panel), player 2
  Thomas Clarke, player 3 Howard Powell (the sunglasses).
- **The model viewer**: the Merc chosen's tables in player 1's record, his frames held by passing 0243D2, no flash or
  flicker; his object told by a frame's picture and block in his colours. The board's picture lies on its side, so the
  larger sizes centre him on his middle (beat.h's `largeLift` 0), not above his feet.

## Not done yet

- **The model viewer's other animations**: the vehicles' (+78) and the falls' (+7C) tables are not listed yet.
- **The music's names**: only the songs heard in the first missions are named; the others are named by number.
- **mercsu** (USA 900608): another program; a port of its own, or its differences, are still to be made.
