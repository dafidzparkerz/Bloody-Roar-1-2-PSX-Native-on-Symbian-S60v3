/* Bloody Roar (USA, SCUS-94199). The game's own things lie in the scratchpad: SP(0) */
#define SP(o) (0x80000000u + HWBASE + (o))
#define FILES 0x801a78dcu                                               /* 267 files: address of the name, which the game replaces by the place on the disc, and the number of sectors */
/* ---- the films. a0 memory, a1 number, a2 may it be left; result 1: left with a key ---- */
extern int g_optFilm, g_filmSecs; int film_play(int h, int lba, int secs, int last, int y);
void f_8012d10c(C *), f_8012d978(C *), f_80129f68(C *), f_8012a250(C *), f_8012a2bc(C *), f_8012d8d8(C *), f_8015f708(C *), h_8012d978(C *);
static void picture_(C *c) { A0 = SP(0); h_8012d978(c); }
static void copyPart(C *c, int x, int from) { u32 sp = c->r[29]; c->r[29] -= 32; A0 = x; A1 = 0; A2 = 128; A3 = 512; S32(c->r[29] + 16, from); S32(c->r[29] + 20, 0); f_8012d10c(c); c->r[29] = sp; }
HA(80161e40) { u32 e = FILES + (A1 + 16) * 8, d = 0x801a65b0u + A1 * 28; int lba = msf(L32(e)), n = L32(e + 4), last = L32(d + 8), r = 0;
	S32(0x801c7a1cu, 0); S8(0x801f04c8u, 0xff); copyPart(c, 320, 640); picture_(c); A0 = 127; f_8015f708(c);        /* the right part of the picture memory is kept elsewhere while the film runs */
	hle_log("film %d at %d, %d sectors, %d pictures\n", (u32)(e - FILES) / 8 - 16, lba, n, last);
	if (g_optFilm && lba > 0 && n > 0) { cd_pause(); rd_stop(); quiet(); g_filmSecs = n / last > 7 ? 10 : 5; r = film_play(s_disc, lba, n, last, L32(d + 16) < 60 ? L32(d + 16) : 0); { RECT q = { 0, 0, 480, 480 }; ClearImage(&q, 0, 0, 0); } s_seen = s_vb; }
	A0 = 0; f_8015f708(c); S32(SP(12), L32(SP(12)) == 0); S32(SP(4), 0x801f1778u + L32(SP(12)) * 0x2130); S32(SP(8), 0x801f17e8u + L32(SP(12)) * 0x2130); S8(0x801cc9ecu, 1);
	A0 = 0; f_80129f68(c); f_8012a250(c); f_8012a2bc(c); A0 = SP(0); A1 = ~0u; f_8012d8d8(c); copyPart(c, 640, 320); picture_(c); V0 = r; }
H(DecDCTReset) { V0 = 0; }
/* ---- time and pictures ---- */
static int s_skRow, s_in; enum { SKIPS = 3 };
static int fight(void);
/* The game counts 60 steps a second, more than a phone can draw. AUTO: a picture is left out whenever the last step came too late. Without it (30 FPS): in a fight exactly every second one,
   so that they come evenly, and more only when the clock is two blanks behind: the game never becomes slower than it should be */
static void step(int k) { int late = pace(k, 8), skip; if (g_tHollow) skip = !s_skNow; else if (g_optSkip || !fight()) skip = late && s_skRow < SKIPS; else skip = !s_skRow || (s_vb - s_seen >= 2 && s_skRow < SKIPS);
	s_skNow = skip; s_skRow = skip ? s_skRow + 1 : 0; g_steps++; g_skipped += skip; wantState(); if (!in_irq) pad_step(); }
/* 1: lines of the picture since the last wait, for the game's own display of how busy it is. In the end of a picture the wait comes later: frame() */
H(VSync) { if (A0 == 1) V0 = 250; else if (s_in) V0 = 0; else V0 = VSync(A0); }
/* 8012d978: the end of a step. The console waited here, showed the picture drawn before and began to draw this one. Here this one is drawn and shown, and then comes the wait */
void f_8012d978(C *);
HA(80187898) { }                                                        /* takes the empty places out of the drawing list: not needed here */
/* 3D Reso: in a fight the arena and the fighters may be drawn smaller; from entry LAST of the drawing list on come the bars and the writing, always in full size.
   AUTO: smaller only where a step with a picture and one without no longer fit into two blanks */
enum { LAST = 8, ROOM = 30000 }; void gpu_pace(int, int); extern int g_optAuto; static NOSAVE u64 s_t0;
static int fight(void) { u32 p = L8(SP(0)); return (p == 6 || p == 7) && L8(SP(1)) == 6 && L16(SP(0x1c)) == 320 && L16(SP(0x1e)) == 240; }
/* one = 480 lines, a single page: the picture is complete only now, before the end of the step clears it (the gallery loads its pictures into the page after that) */
HW(8012d978) { int k = L8(A0 + 16), low = fight(), one = L16(SP(0x1e)) == 480; hle_poll(); if (one && !s_skNow && !g_noDraw) gpu_showDrawn(); s_in = 1; g_lowWorld = 1; gpu_low(low); gpu_lowList(low ? HP(L32(SP(8)) + LAST * 4) : 0); f_8012d978(c); gpu_lowList(0); gpu_low(0); s_in = 0;
	if (!one && !s_skNow && !g_noDraw) gpu_showDrawn(); if (low && g_optAuto && s_t0 && !s_skNow) gpu_pace((int)(plat_us() - s_t0), ROOM); step(k > 1 ? k : 1); s_t0 = g_optAuto ? plat_us() : 0; }
H(DrawOTag) { if (g_noDraw) return; s_skipDraw = s_skNow; DrawOTag(HP(A0)); s_skipDraw = 0; }
H(PutDispEnv) { s_noShow = s_in; PutDispEnv(HP(A0)); s_noShow = 0; V0 = A0; }
/* What only puts polygons together is not done for a picture nobody sees: 8018d728 a fighter, 8018df8c and 8018dcd4 the shadow, 8018e2a8 and 8018ee54 pieces of the arena.
   Not the callers: 80137bd0 also moves and breaks the walls, 80139934 the sparks, 801384c8 counts. FULL=31 on the PC: all of it, or a bit for each one (tools/mask.sh compares) */
NOSAVED int g_tFull;
#define DRAWS(b) if (s_skNow && !(g_tFull & b)) return;
void f_8018d728(C *), f_8018df8c(C *), f_8018dcd4(C *), f_8018e2a8(C *), f_8018ee54(C *);
HW(8018d728) { DRAWS(1) f_8018d728(c); } HW(8018df8c) { DRAWS(2) f_8018df8c(c); } HW(8018dcd4) { DRAWS(4) f_8018dcd4(c); } HW(8018e2a8) { DRAWS(8) f_8018e2a8(c); } HW(8018ee54) { DRAWS(16) f_8018ee54(c); }
/* ---- music: its loudness is set by the drive's mixer ---- */
H(CdMix) { static int base = 0x7fff, last = -1; int l = L8(A0) + L8(A0 + 1), r = L8(A0 + 2) + L8(A0 + 3); if (g_spureg[0xd8] != last) base = g_spureg[0xd8]; if (l > 128) l = 128; if (r > 128) r = 128; g_spureg[0xd8] = last = base * l >> 7; g_spureg[0xd9] = base * r >> 7; V0 = 1; }
/* ---- the pads as the system reads them ---- */
H(InitPAD) { s_pad[0] = A0; s_pad[1] = A2; S8(A0, 0xff); S8(A2, 0xff); V0 = 1; } H(StartPAD) { s_padOn = 1; V0 = 1; } H(StopPAD) { s_padOn = 0; V0 = 1; } H(PadInit) { } 
static int game_where(void) { return L8(SP(0)); }                       /* 4 opening, 5 title, 6 demo, 7 the game, 10 its end */
static void game_sizes(void) { }
static void game_start(void) { s_vbCb = 0x80129734u; }                  /* counts the blanks; on the console an event of the system */
#ifndef PHONE
static int game_film(const char *n) { static const struct { int lba, n, last; } f[3] = { { 156272, 8704, 865 }, { 216974, 9712, 962 }, { 141386, 14886, 1483 } }; int i = n[0] - '0'; if (i < 0 || i > 2) return 0; g_filmSecs = 10; film_play(s_disc, f[i].lba, f[i].n, f[i].last, i < 2 ? 30 : 0); return 1; }      /* endings: FILMTEST=0, 1, 2 */
#endif
const char *game_place(int l) { return l == 7 ? "Fight" : l == 6 ? "Demo" : l == 5 ? "Title" : l == 11 ? "Records" : "Bloody Roar"; }
