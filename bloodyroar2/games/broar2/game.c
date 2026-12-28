/* Bloody Roar II (USA, SCUS-94424). The game's own things lie in the scratchpad: SP(0) */
#define SP(o) (0x80000000u + HWBASE + (o))
#define FILES 0x801b593cu                                               /* address of the place on the disc and number of bytes or sectors of each file; the films are 8 to 12 */
#define PAGE(n) (0x801e3e48u + (n) * 0x2150)                            /* the two pages: DRAWENV, DISPENV, at 0x70 the drawing list of 0x820 entries */
/* ---- the films. a0 memory, a1 number, a2 may it be left; result 1: left with a key ---- */
extern int g_optFilm, g_filmSecs; int film_play(int h, int lba, int secs, int last, int y);
void f_801560cc(C *), f_80127498(C *), f_80127068(C *), f_8012adfc(C *), f_8012aeac(C *), f_8012744c(C *), h_8012aeac(C *);
static void picture_(C *c) { A0 = SP(0); h_8012aeac(c); }
HA(80158fe0) { u32 e = FILES + (A1 + 8) * 8, d = 0x801b3c80u + A1 * 28; int lba = msf(L32(e)), n = L32(e + 4), last = L32(d + 8), r = 0;
	S32(0x801c4148u, 0); S8(0x801e3aa8u, 0xff); picture_(c); A0 = 127; f_801560cc(c); A0 = 0; f_80127498(c);
	hle_log("film %d at %d, %d sectors, %d pictures\n", (u32)(e - FILES) / 8 - 8, lba, n, last);
	if (g_optFilm && lba > 0 && n > 0) { cd_pause(); rd_stop(); quiet(); g_filmSecs = n / last > 7 ? 10 : 5; r = film_play(s_disc, lba, n, last, L32(d + 16)); { RECT q = { 0, 0, 480, 480 }; ClearImage(&q, 0, 0, 0); } s_seen = s_vb; }
	A0 = 0; f_801560cc(c); S32(SP(12), L32(SP(12)) == 0); S32(SP(4), PAGE(L32(SP(12)))); S32(SP(8), PAGE(L32(SP(12))) + 0x70); S8(0x801c4328u, 1);
	A0 = L8(L32(SP(0xc0)) + 11); f_80127068(c); A0 = SP(0); A1 = 1; f_8012adfc(c); picture_(c); f_8012744c(c); picture_(c); V0 = r; }
H(DecDCTReset) { V0 = 0; }
/* ---- time and pictures ---- */
enum { SKIPS = 3 }; NOSAVED int g_trace; static NOSAVE int s_in, s_skRow;                    /* s_in: in the end of a step */
static int fight(void);
/* The game counts 60 steps a second, more than a phone can draw. AUTO: a picture is left out whenever the last step came too late. Without it (30 FPS): in a fight exactly every second one,
   so that they come evenly, and more only when the clock is two blanks behind: the game never becomes slower than it should be */
static void step(int k) { int late = pace(k, 8), skip; if (g_tHollow) skip = !s_skNow; else if (g_optSkip || !fight()) skip = late && s_skRow < SKIPS; else skip = !s_skRow || (s_vb - s_seen >= 2 && s_skRow < SKIPS);
	s_skNow = skip; s_skRow = skip ? s_skRow + 1 : 0; g_steps++; g_skipped += skip; wantState(); if (!in_irq) pad_step(); }
static u32 g_from;
/* 1: lines of the picture since the last wait, for the game's own display of how busy it is. In the end of a picture the wait comes later: frame() */
H(VSync) { if (A0 == 1) V0 = 250; else if (s_in) V0 = 0; else V0 = VSync(A0); }
HA(8018baf8) { }                                                        /* takes the empty places out of the drawing list: not needed here */
/* 8012aeac: the end of a step. The console waited here, showed the picture drawn before and began to draw this one. Here this one is drawn and shown, and then comes the wait.
   8012b1fc: the same for a step that shows the last picture once more */
void f_8012b1fc(C *);

extern int g_lowStat[]; enum { LAST = 8, ROOM = 30000 }; void gpu_pace(int, int); extern int g_optAuto; static NOSAVE u64 s_t0;
/* the steps with the arena and the fighters: known by the place they come from (demo, game); 4: the picture of both fighters before it */
static int fight(void) { return ((g_from == 0x80167558u && L8(SP(1)) == 2) || (g_from == 0x80170744u && L8(SP(1)) != 4)) && L16(SP(0x20)) == 512 && L16(SP(0x22)) == 480; }
static void frame(C *c, Fn f, int own) { g_from = c->r[31]; int k = L8(A0 + 16), low = fight(), one = L8(SP(0x15)); hle_poll(); if (one && !s_skNow && !g_noDraw) gpu_showDrawn(); s_in = 1; g_lowWorld = 1; s_skipDraw = s_skNow; gpu_low(low); gpu_lowList(low ? HP(L32(SP(8)) + LAST * 4) : 0); f(c); s_skipDraw = 0; gpu_lowList(0); gpu_low(0); s_in = 0;
	if (!one && !s_skNow && !g_noDraw) gpu_showDrawn(); if (low && g_optAuto && s_t0 && !s_skNow) gpu_pace((int)(plat_us() - s_t0), ROOM); { static int was; if (g_trace && g_lowStat[3] != was) hle_log("low copy %d\n", was = g_lowStat[3]); } if (g_trace) hle_log("step k %d from %x place %d %d size %d %d skip %d\n", k, g_from, L8(SP(0)), L8(SP(1)), L16(SP(0x20)), L16(SP(0x22)), s_skNow); step(k > 1 ? k : 1); s_t0 = g_optAuto ? plat_us() : 0; }
HW(8012aeac) { frame(c, f_8012aeac, 1); } HW(8012b1fc) { frame(c, f_8012b1fc, 0); }
H(DrawOTag) { if (g_noDraw) return; DrawOTag(HP(A0)); }
H(PutDispEnv) { s_noShow = s_in; PutDispEnv(HP(A0)); s_noShow = 0; V0 = A0; }
/* What only puts polygons together is not done for a picture nobody sees: 80186f64 a fighter, 8018aea8 and 8018afb0 the shadow, 8018a2a0 a piece of the arena. Not the callers: they also move
   the walls and the sparks. FULL=15 on the PC: all of it, or a bit for each one (tools/mask.sh compares) */
NOSAVED int g_tFull;
#define DRAWS(b) if (s_skNow && !(g_tFull & b)) return;
void f_80186f64(C *), f_8018aea8(C *), f_8018afb0(C *), f_8018a2a0(C *);
HW(80186f64) { DRAWS(1) f_80186f64(c); } HW(8018aea8) { DRAWS(2) f_8018aea8(c); } HW(8018afb0) { DRAWS(4) f_8018afb0(c); } HW(8018a2a0) { DRAWS(8) f_8018a2a0(c); }
/* ---- music: its loudness is set by the drive's mixer ---- */
H(CdMix) { static int base = 0x7fff, last = -1; int l = L8(A0) + L8(A0 + 1), r = L8(A0 + 2) + L8(A0 + 3); if (g_spureg[0xd8] != last) base = g_spureg[0xd8]; if (l > 128) l = 128; if (r > 128) r = 128; g_spureg[0xd8] = last = base * l >> 7; g_spureg[0xd9] = base * r >> 7; V0 = 1; }
static int game_where(void) { return L8(SP(0)); }                       /* 3 firms, 4 opening, 5 title */
static void game_sizes(void) { }
NOSAVED int g_mode = 5; static void game_start(void) { S8(0x801b1033u, g_mode); }     /* the mode of the picture in the game's first settings: 0 320x240, 1 320x480, 2 384x240 ... 4 512x240, 5 512x480 (the console) */
#ifndef PHONE
static int game_film(const char *n) { static const struct { int lba, n; } f[5] = { { 165510, 7504 }, { 173014, 10171 }, { 183185, 18590 }, { 201775, 14166 } }; int i = n[0] - '0'; u32 d = 0x801b3c80u + i * 28; if (i < 0 || i > 3) return 0; g_filmSecs = i == 1 ? 5 : 10; film_play(s_disc, f[i].lba, f[i].n, L32(d + 8), L32(d + 16)); return 1; }      /* FILMTEST=0 to 3 */
#endif
const char *game_place(int l) { return l == 5 ? "Title" : "Bloody Roar II"; }
