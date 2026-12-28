/* Bloody Roar II: what differs from the engine's usual ways. Values not given here: engine/src/defaults.h */
#ifndef GAME_H
#define GAME_H
#define HWBASE 0x4000
#define CDX                             /* the drive with its callbacks: engine/any/cdx.c */
#define GPU_LOWW 512                     /* the game draws one page of 512 x 480 */
#define GPU_LOWH 480
#define GAME_VSYNC
#define GAME_DRAW
#define GAME_MIX
#define FILM_SECS 5                     /* the opening has 30 pictures a second, the endings 15 */
#define FILM_BOTH
#define FILM_QUEUE 12
#define FILM_MAXS 10
#define FILM_PAGE 240
#define FILM_WIPE 2
#define FILM_SKIP (PAD_START | PAD_X)
/* EFT.DAT holds the one address in the scratchpad that comes from the disc */
#define GAME_READ(lba, to, n) if ((lba) <= 46 && (lba) + (int)(n) > 46) { u32 a_ = (to) + (46 - (lba)) * 2048 + 0x2f8; if (L32(a_) == 0x1f8003e0u) S32(a_, 0x800003e0u + HWBASE); }
#include "defaults.h"
#endif
