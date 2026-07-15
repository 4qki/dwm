/* See LICENSE file for copyright and license details. */

/* consts */
#define TERMINAL "ghostty"
#define TERMCLASS "ghostty"
#define BROWSER "librewolf"

/* appearance */
static const unsigned int borderpx  = 2;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int swallowfloating    = 0;        /* 1 means swallow floating windows by default */
static const unsigned int systraypinning = 0;   /* 0: sloppy systray follows selected monitor, >0: pin systray to monitor X */
static const unsigned int systrayonleft = 0;    /* 0: systray in the right corner, >0: systray on left of status text */
static const unsigned int systrayspacing = 2;   /* systray spacing */
static const int systraypinningfailfirst = 1;   /* 1: if pinning fails, display systray on the first monitor, False: display systray on the last monitor*/
static const int showsystray        = 1;        /* 0 means no systray */
static const unsigned int gappih    = 5;       /* horiz inner gap between windows */
static const unsigned int gappiv    = 5;       /* vert inner gap between windows */
static const unsigned int gappoh    = 5;       /* horiz outer gap between windows and screen edge */
static const unsigned int gappov    = 5;       /* vert outer gap between windows and screen edge */
static       int smartgaps          = 0;        /* 1 means no outer gap when there is only one window */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const int user_bh            = 4;        /* 2 is the default spacing around the bar's font */
static const char *fonts[]          = { "Iosevka Nerd Font Propo:style=Bold:size=14", "Symbols Nerd Font:size=14" };
static const char dmenufont[]       = "Iosevka Nerd Font:size=14";
static const char col_gray1[]       = "#000000";
static const char col_gray2[]       = "#26233a";
static const char col_gray3[]       = "#e0def4";
static const char col_gray4[]       = "#191724";
static const char col_cyan[]        = "#add7ff";
static const char *colors[][3]      = {
	/*               fg         bg         border   */
	[SchemeNorm] = { col_gray3, col_gray1, col_gray4 },
	[SchemeSel]  = { col_gray1, col_cyan,  col_gray2  },
};

typedef struct {
	const char *name;
	const void *cmd;
} Sp;

const char *spcmd1[] = {"ghostty", "--title=spterm", "--window-width=120", "--window-height=28", NULL };
const char *spcmd2[] = {"ghostty", "--title=spfm", "--window-width=120", "--window-height=28", "-e", "ranger", NULL };
const char *spcmd3[] = {"ghostty", "--title=spncm", "--window-width=120", "--window-height=28", "-e", "ncmpcpp", NULL };
const char *spcmd4[] = {"ghostty", "--title=spclock", "--window-width=120", "--window-height=28", "-e", "tty-clock", "-cC", "6", NULL };
const char *spcmd5[] = {"ghostty", "--title=spcava", "--window-width=120", "--window-height=28", "-e", "cava", NULL };
const char *spcmd6[] = {"ghostty", "--title=spmanga", "--window-width=120", "--window-height=28", "-e", "manga-tui", NULL };

static Sp scratchpads[] = {
	/* name          cmd  */
	{"spterm",      spcmd1},
	{"spranger",    spcmd2},
	{"spncm",       spcmd3},
	{"spclock",     spcmd4},
	{"spcava",      spcmd5},
	{"spmanga",      spcmd6},
};

/* tagging */
// static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };
static const char *tags[] = { "", "", "", "", "󰙯", "󰎁", "", "", "󰣇" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class     instance  title           tags mask  isfloating  isterminal  noswallow  monitor */
	{ "Gimp",    NULL,     NULL,           0,         1,          0,           0,        -1 },
	{ "librewolf", NULL,   NULL,           1 << 1,    0,          0,          -1,        -1 },
	{ "Spotify",   NULL,     NULL,           1 << 2,    0,          0,          -1,        -1 },
	{ "steam",   NULL,     NULL,           1 << 3,    0,          0,          -1,        -1 },
	{ "Sober",   NULL,     NULL,           1 << 3,    0,          0,          -1,        -1 },
	{ "osu!",   NULL,     NULL,           1 << 3,    0,          0,          -1,        -1 },
	{ "vesktop", NULL,     NULL,           1 << 4,    0,          0,          -1,        -1 },
	{ "org.pwmt.zathura",   NULL,     NULL,           1 << 6,    0,          0,          -1,        -1 },
	{ "obs",   NULL,     NULL,           1 << 7,    0,          0,          -1,        -1 },
	{ NULL,      NULL,     "Event Tester", 0,         0,          0,           1,        -1 }, /* xev */
  { TERMCLASS, NULL,     NULL,           0,         0,          1,          0,         -1 },
  { TERMCLASS, NULL,     "spterm",       SPTAG(0),  1,          1,          0,         -1 },
  { TERMCLASS, NULL,     "spfm",         SPTAG(1),  1,          1,          0,         -1 },
  { TERMCLASS, NULL,     "spncm",        SPTAG(2),  1,          1,          0,         -1 },
  { TERMCLASS, NULL,     "spclock",      SPTAG(3),  1,          1,          0,         -1 },
  { TERMCLASS, NULL,     "spcava",       SPTAG(4),  1,          1,          0,         -1 },
  { TERMCLASS, NULL,     "spmanga",      SPTAG(5),  1,          1,          0,         -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

#define FORCE_VSPLIT 1  /* nrowgrid layout: force two clients to always split vertically */
#include "vanitygaps.c"

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "|󱃢|",      tile },    /* first entry is default */
	{ "|󰨇|",      monocle },
	{ "|󰑦|",      spiral },
//	{ "[\\]",     dwindle },
//	{ "H[]",      deck },
//	{ "TTT",      bstack },
//	{ "===",      bstackhoriz },
//	{ "HHH",      grid },
//	{ "###",      nrowgrid },
//	{ "---",      horizgrid },
//	{ ":::",      gaplessgrid },
//	{ "|M|",      centeredmaster },
//	{ ">M>",      centeredfloatingmaster },
	{ "|󰉧|",      NULL },    /* no layout function means floating behavior */
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", NULL };
static const char *termcmd[]  = { TERMINAL, NULL };
static const char *rofi[]  = { "rofi", "-show", "drun", NULL };

#include <X11/XF86keysym.h>
static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_r,      spawn,          {.v = dmenucmd } },
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_d,      spawn,          {.v = rofi } },
	{ MODKEY,                       XK_x,      incrgaps,       {.i = -1 } },
	{ 0,                            XK_Print,  spawn,          SHCMD("flameshot full") },
	{ MODKEY,                       XK_Print,  spawn,          SHCMD("flameshot gui") },
	{ 0,                            XF86XK_AudioRaiseVolume,      spawn,       SHCMD("pamixer -i 5") },
	{ 0,                            XF86XK_AudioLowerVolume,      spawn,       SHCMD("pamixer -d 5") },
	{ 0,                            XF86XK_AudioMute,      spawn,       SHCMD("pamixer -t") },
	{ 0,                            XF86XK_MonBrightnessDown,      spawn,       SHCMD("brightnessctl s 5%-") },
	{ 0,                            XF86XK_MonBrightnessUp,      spawn,       SHCMD("brightnessctl s +5%") },
	{ 0,                            XF86XK_MonBrightnessDown,      spawn,       SHCMD("brightnessctl s 5%-") },
	{ MODKEY|ControlMask,           XK_l,      spawn,          SHCMD("slock") },
	{ MODKEY,                       XK_b,      spawn,          SHCMD(BROWSER) },
	{ MODKEY|ShiftMask,             XK_Return,      togglescratch,  {.ui = 0 }},
	{ MODKEY|ShiftMask,             XK_t,      togglescratch,  {.ui = 1 }},
	{ MODKEY,                       XK_e,      togglescratch,  {.ui = 2 }},
	{ MODKEY,                       XK_a,      togglescratch,  {.ui = 3 }},
	{ MODKEY,                       XK_c,      togglescratch,  {.ui = 4 }},
	{ MODKEY|ShiftMask,             XK_a,      togglescratch,  {.ui = 5 }},
	{ MODKEY,                       XK_z,      incrgaps,       {.i = +1 } },
	{ MODKEY|ControlMask,           XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_p,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_space, zoom,           {0} },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY,                       XK_q,      killclient,     {0} },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY|ShiftMask,             XK_f,      togglefullscr,  {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },
	{ MODKEY|ShiftMask,             XK_r,      quit,           {1} }, 
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button1,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

