/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx = 1; /* border pixel of windows */
static const unsigned int snap = 32; /* snap pixel */
static const int showbar = 1; /* 0 means no bar */
static const int topbar = 1; /* 0 means bottom bar */
static const char *fonts[] = {
    "Monaspace Radon:size=11",
    "Symbols Nerd Font Mono:size=11",
    /* "Annotation Mono:weight=100:size=11", */
    /* "Fantasque Sans Mono:size=12", */
    /* "FantasqueSansM Nerd Font Mono:size=12", */
    "CEF Fonts CJK Mono:size=11",
    "LXGW WenKai Mono:size=11",
    "Noto Color Emoji:size=11",
    "Noto Sans Mono CJK SC:size=11",
};
static const char dmenufont[] = "monospace:size=10";
static const char col_gray1[] = "#acb0be";
static const char col_gray2[] = "#bcc0cc";
static const char col_gray3[] = "#ccd0da";
static const char col_gray4[] = "#eff1f5";
static const char col_cyan[] = "#7287fd";
static const char *colors[][3] = {
    /*               fg         bg         border   */
    [SchemeNorm] = {col_gray3, col_gray1, col_gray2},
    [SchemeSel] = {col_gray4, col_cyan,  col_cyan },
};

/* tagging */
static const char *tags[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9"};

static const Rule rules[] = {
    /* xprop(1):
     *	WM_CLASS(STRING) = instance, class
     *	WM_NAME(STRING) = title
     */
    /* class      instance    title       tags mask     isfloating   monitor */
    {"Gimp",    NULL, NULL, 0,      1, -1},
    {"firefox", NULL, NULL, 1 << 8, 0, -1},
};

/* layout(s) */
static const float mfact = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster = 1; /* number of clients in master area */
static const int resizehints = 1; /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120; /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
    /* symbol     arrange function */
    {"[]=", tile   }, /* first entry is default */
    {"><>", NULL   }, /* no layout function means floating behavior */
    {"[M]", monocle},
};

/* key definitions */
#define TAGKEYS(KEY, TAG) \
    {Mod4Mask, KEY, view, {.ui = 1 << TAG}}, \
        {Mod4Mask | ControlMask, KEY, toggleview, {.ui = 1 << TAG}}, \
        {Mod4Mask | ShiftMask, KEY, tag, {.ui = 1 << TAG}}, \
    { \
        Mod4Mask | ControlMask | ShiftMask, KEY, toggletag, \
        { \
            .ui = 1 << TAG \
        } \
    }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) \
    { \
        .v = (const char *[]) \
        { \
            "/bin/sh", "-c", cmd, NULL \
        } \
    }

/* commands */
static const char *rgszLaunchApplactions[] = {"rofi", "-show", "drun", NULL};
static const char *rgszLaunchTerminal[] = {"st", NULL};
static const char *rgszIncreaseVolume[] = {
    "AudioManeger", "SetSinkVolume", "Increase", "10%", NULL};
static const char *rgszDecreaseVolume[] = {
    "AudioManeger", "SetSinkVolume", "Decrease", "10%", NULL};
static const char *rgszToggleMute[] = {"AudioManeger", "SetSinkMute", "Toggle", NULL};
static const char *rgszNext[] = {"playerctl", "next", NULL};
static const char *rgszPrevious[] = {"playerctl", "previous", NULL};
static const char *rgszPause[] = {"playerctl", "pause", NULL};
static const char *rgszPlay[] = {"playerctl", "play", NULL};
static const char *rgszIncreaseBrigness[] = {"brightnessctl", "-e4", "-n2", "set 5%+", NULL};
static const char *rgszDecreaseBrigness[] = {"brightnessctl", "-e4", "-n2", "set", "5%-", NULL};
static const Key keys[] = {
    /* modifier                     key        function        argument */
    /* {Mod4Mask,               XK_b,                     togglebar,      {0} }, */
    {Mod4Mask,             XK_f,                     focusstack, {.i = +1}                  },
    {Mod4Mask,             XK_b,                     focusstack, {.i = -1}                  },
    /* { Mod4Mask, XK_i, incnmaster, {.i = +1 } },*/
    /* { Mod4Mask, XK_d, incnmaster, {.i = -1 } },*/
    /* {Mod4Mask,               XK_h,                     setmfact,       {.f = -0.05} }, */
    /* {Mod4Mask,               XK_l,                     setmfact,       {.f = +0.05} }, */
    /* {Mod4Mask,               XK_Return,                zoom,           {0} }, */
    {Mod4Mask,             XK_Tab,                   view,       {0}                        },
    {Mod4Mask | ShiftMask, XK_q,                     killclient, {0}                        },
    /* {Mod4Mask,               XK_t,                     setlayout,      {.v = &layouts[0]} }, */
    /* {Mod4Mask,               XK_f,                     setlayout,      {.v = &layouts[1]} }, */
    /* {Mod4Mask,               XK_m,                     setlayout,      {.v = &layouts[2]} }, */
    /* {Mod4Mask,               XK_space,                 setlayout,      {0} }, */
    /* {Mod4Mask | ShiftMask,   XK_space,                 togglefloating, {0} }, */
    {Mod4Mask,             XK_0,                     view,       {.ui = ~0}                 },
    {Mod4Mask | ShiftMask, XK_0,                     tag,        {.ui = ~0}                 },
    {0,                    XF86XK_AudioMute,         spawn,      {.v = rgszToggleMute}      },
    {0,                    XF86XK_AudioLowerVolume,  spawn,      {.v = rgszDecreaseVolume}  },
    {0,                    XF86XK_AudioRaiseVolume,  spawn,      {.v = rgszIncreaseVolume}  },
    {0,                    XF86XK_AudioNext,         spawn,      {.v = rgszNext}            },
    {0,                    XF86XK_AudioPrev,         spawn,      {.v = rgszPrevious}        },
    {0,                    XF86XK_AudioPlay,         spawn,      {.v = rgszPlay}            },
    {0,                    XF86XK_AudioPause,        spawn,      {.v = rgszPause}           },
    {0,                    XF86XK_MonBrightnessUp,   spawn,      {.v = rgszIncreaseBrigness}},
    {0,                    XF86XK_MonBrightnessDown, spawn,      {.v = rgszDecreaseBrigness}},
    /* {Mod4Mask,             XK_comma,  focusmon,       {.i = -1}         }, */
    /* {Mod4Mask,             XK_period, focusmon,       {.i = +1}         }, */
    /* {Mod4Mask | ShiftMask, XK_comma,  tagmon,         {.i = -1}         }, */
    /* {Mod4Mask | ShiftMask, XK_period, tagmon,         {.i = +1}         }, */
    TAGKEYS(XK_1, 0),
    TAGKEYS(XK_2, 1),
    TAGKEYS(XK_3, 2),
    TAGKEYS(XK_4, 3),
    TAGKEYS(XK_5, 4),
    TAGKEYS(XK_6, 5),
    TAGKEYS(XK_7, 6),
    TAGKEYS(XK_8, 7),
    TAGKEYS(XK_9, 8),
    {Mod4Mask | ShiftMask, XK_m,                     quit,       {0}                        },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle,
 * ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
    /* click                event mask      button          function argument */
    {ClkLtSymbol,   0,        Button1, setlayout,      {0}                      },
    {ClkLtSymbol,   0,        Button3, setlayout,      {.v = &layouts[2]}       },
    {ClkWinTitle,   0,        Button2, zoom,           {0}                      },
    {ClkStatusText, 0,        Button2, spawn,          {.v = rgszLaunchTerminal}},
    {ClkClientWin,  Mod4Mask, Button1, movemouse,      {0}                      },
    {ClkClientWin,  Mod4Mask, Button2, togglefloating, {0}                      },
    {ClkClientWin,  Mod4Mask, Button3, resizemouse,    {0}                      },
    {ClkTagBar,     0,        Button1, view,           {0}                      },
    {ClkTagBar,     0,        Button3, toggleview,     {0}                      },
    {ClkTagBar,     Mod4Mask, Button1, tag,            {0}                      },
    {ClkTagBar,     Mod4Mask, Button3, toggletag,      {0}                      },
};
