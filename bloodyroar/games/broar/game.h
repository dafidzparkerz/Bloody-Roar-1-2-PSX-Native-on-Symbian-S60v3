/* Bloody Roar: what differs from the engine's usual ways. Values not given here: engine/src/defaults.h */
#ifndef GAME_H
#define GAME_H
#define HWBASE 0x4000
#define CDX                             /* the drive with its callbacks: engine/any/cdx.c */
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
#include "defaults.h"
#endif
