#define TERMINAL "foot"
#define BROWSER "librewolf"

/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const int smartgaps                 = 0;  /* 1 means no outer gap when there is only one window */
static const int monoclegaps               = 0;  /* 1 means outer gaps in monocle layout */
static const int centeredmaster_always     = 0;  /* always center even if only 1 window */
static const unsigned int borderpx         = 1;  /* border pixel of windows */
static const unsigned int gappih           = 10; /* horiz inner gap between windows */
static const unsigned int gappiv           = 10; /* vert inner gap between windows */
static const unsigned int gappoh           = 10; /* horiz outer gap between windows and screen edge */
static const unsigned int gappov           = 10; /* vert outer gap between windows and screen edge */
static const unsigned int snap             = 32; /* snap pixel */
static const int showbar                   = 1; /* 0 means no bar */
static const int topbar                    = 1; /* 0 means bottom bar */
static const char *fonts[]                 = {"monospace:size=13"};
static const float rootcolor[]             = COLOR(0x000000ff);

/* This conforms to the xdg-protocol. Set the alpha to zero to restore the old behavior */
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */
static int enableautoswallow = 1; /* enables autoswallowing newly spawned clients */
static float swallowborder = 1.0f; /* add this multiplied by borderpx to border when a client is swallowed */
static uint32_t colors[][3]                = {
       /*               fg          bg          border    */
       [SchemeNorm] = { 0xbbbbbbff, 0x222222ff, 0x444444ff },
       [SchemeSel]  = { 0xeeeeeeff, 0x005577ff, 0x005577ff },
       [SchemeUrg]  = { 0,          0,          0x770000ff },
};


/* tagging - TAGCOUNT must be no greater than 31 */
static char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

/* logging */
static int log_level = WLR_ERROR;

static const Rule rules[] = {
	/* app_id             title       tags mask     isfloating   isterm   noswallow   monitor      scratchkey */
	{ "Gimp_EXAMPLE",     NULL,       0,            1,           1,       1,          -1,          0}, /* Start on currently visible tags floating, not tiled */
	{ "firefox_EXAMPLE",  NULL,       1 << 8,       0,           0,       0,          -1,          0}, /* Start on ONLY tag "9" */
	{ NULL,               "scratchpad", 0,          1,           0,       1,          -1,          's' },
    /* default/example rule: can be changed but cannot be eliminated; at least one rule must exist */
};

/* layout(s) */
static const Layout layouts[] = {
   	/* symbol     arrange function */
	{ "[]=",	tile },	                /* Default: Master on left, slaves on right */
	{ "TTT",	bstack },               /* Master on top, slaves on bottom */

//	{ "[@]",	spiral },               /* Fibonacci spiral - no patch available for DWL */ 
	{ "[\\]",	dwindle },              /* Decreasing in size right and leftward */

	{ "[D]",	deck },	                /* Master on left, slaves in monocle-like mode on right */
	{ "[M]",	monocle },              /* All windows on top of eachother */

	{ "|M|",	centeredmaster },               /* Master in middle, slaves on sides */
	//{ ">M>",	centeredfloatingmaster },       /* Same but master floats - no patch available for DWL */

	{ "><>",	NULL },	                /* no layout function means floating behavior */
	{ NULL,		NULL },
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
   // name        mfact  nmaster scale layout       rotate/reflect                x    y
    { "eDP-1",    0.5f,  1,      1.50f,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
	{ NULL,       0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
	/* default monitor rule: can be changed but cannot be eliminated; at least one monitor rule must exist */
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	/* can specify fields: rules, model, layout, variant, options */
	/* example:
	.options = "ctrl:nocaps",
	*/
	.options = NULL,
    .layout = "gb",
};

static const int repeat_rate = 25;
static const int repeat_delay = 600;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

static const int cursor_timeout = 5;

/* If you want to use the windows key for MODKEY, use WLR_MODIFIER_LOGO */
#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,KEY,toggletag,  {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *termcmd[] = { TERMINAL, NULL };
static const char *scratchpadcmd[] = { "s", "foot", "-T", "scratchpad", NULL };

static const Key keys[] = {
	/* modifier                             key                  function          argument */
	{ MODKEY,                               XKB_KEY_d,           spawn,            {.v = (const char*[]) { "mew-run", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_d,           spawn,            {.v = (const char*[]) { "passmenu", NULL } } },
	{ MODKEY,                               XKB_KEY_Return,      spawn,            {.v = termcmd} },
	{ MODKEY,                               XKB_KEY_grave,       spawn,            {.v = (const char*[]) { "dmenuunicode", NULL } } },
	{ MODKEY,		         	            XKB_KEY_minus,       spawn,            SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-; kill -44 $(pidof dwmblocks)") },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_minus,       spawn,            SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 15%-; kill -44 $(pidof dwmblocks)") },
	{ MODKEY,			                    XKB_KEY_equal,       spawn,            SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%+; kill -44 $(pidof dwmblocks)") },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_equal,       spawn,            SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 15%+; kill -44 $(pidof dwmblocks)") },
	{ MODKEY,			                    XKB_KEY_BackSpace,   spawn,            {.v = (const char*[]){ "sysact", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_BackSpace,   spawn,            {.v = (const char*[]){ "sysact", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_q,           spawn,            {.v = (const char*[]){ "sysact", NULL } } },
	{ MODKEY,			                    XKB_KEY_w,           spawn,            {.v = (const char*[]){ BROWSER, NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_w,           spawn,            {.v = (const char*[]){ TERMINAL, "-e", "nmtui", NULL } } },
	{ MODKEY,			                    XKB_KEY_e,           spawn,            SHCMD(TERMINAL " -e neomutt ; pkill -RTMIN+12 dwmblocks") },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_e,           spawn,            {.v = (const char*[]){ TERMINAL, "-e", "abook", NULL } } },
	{ MODKEY,			                    XKB_KEY_r,           spawn,            {.v = (const char*[]){ TERMINAL, "-e", "lfub", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_r,           spawn,            {.v = (const char*[]){ TERMINAL, "-e", "htop", NULL } } },
	{ MODKEY,			                    XKB_KEY_t,           setlayout,        {.v = &layouts[0]} }, /* tile */
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_t,           setlayout,        {.v = &layouts[1]} }, /* bstack */
	//{ MODKEY,			                    XKB_KEY_y,           setlayout,        {.v = &layouts[2]} }, /* spiral - no patch available for DWL */ 
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_y,           setlayout,        {.v = &layouts[3]} }, /* dwindle */
	{ MODKEY,			                    XKB_KEY_u,           setlayout,        {.v = &layouts[4]} }, /* deck */
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_u,           setlayout,        {.v = &layouts[5]} }, /* monocle */
	{ MODKEY,			                    XKB_KEY_i,           setlayout,        {.v = &layouts[6]} }, /* centeredmaster */
	//{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_i,           setlayout,        {.v = &layouts[7]} }, /* centeredfloatingmaster */
	{ MODKEY, 			                    XKB_KEY_q,           killclient,       {0} },

	{ MODKEY,			                    XKB_KEY_p,           spawn,            {.v = (const char*[]){ "mpc", "toggle", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_p,           spawn,            SHCMD("mpc pause; pauseallmpv") },
	{ MODKEY,			                    XKB_KEY_bracketleft, spawn,            {.v = (const char*[]){ "mpc", "seek", "-10", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_bracketleft, spawn,            {.v = (const char*[]){ "mpc", "seek", "-60", NULL } } },
	{ MODKEY,			                    XKB_KEY_bracketright,spawn,            {.v = (const char*[]){ "mpc", "seek", "+10", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_bracketright,spawn,            {.v = (const char*[]){ "mpc", "seek", "+60", NULL } } },
	{ MODKEY,			                    XKB_KEY_backslash,   view,             {0} },
	/* { MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_backslash,   spawn,             SHCMD("") }, */

	{ MODKEY,			                    XKB_KEY_a,           togglegaps,       {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_a,           defaultgaps,      {0} },
	{ MODKEY,			                    XKB_KEY_s,           togglesticky,     {0} },
	/* { MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_s,           spawn,            SHCMD("") }, */
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_d,           spawn,            {.v = (const char*[]){ "passmenu", NULL } } },
	{ MODKEY,			                    XKB_KEY_f,           togglefullscreen,    {0} },
	//{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_f,           setlayout,        {.v = &layouts[8]} },
	{ MODKEY,				                XKB_KEY_g,           shiftview,        { .i = -1 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_g,           shifttag,         { .i = -1 } },
	{ MODKEY,				                XKB_KEY_h,           setmfact,         {.f = -0.05} },
	/* J and K are automatically boundB_KEY above in STACKEYS */
	{ MODKEY,			                    XKB_KEY_l,           setmfact,         {.f = +0.05} },
	{ MODKEY,			                    XKB_KEY_semicolon,   shiftview,        { .i = 1 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_semicolon,   shifttag,         { .i = 1 } },
	{ MODKEY,			                    XKB_KEY_apostrophe,  togglescratch,    {.ui = 1} }, // need to review this, not sure what the DWL equivalent is?
	/* { MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_apostrophe,  spawn,            SHCMD("") }, */
	//{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_apostrophe,  togglesmartgaps,  {0} }, // no such function in the DWL vanitygaps patch. I could maybe implement it. Jacob Eva dec 2026
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_Return,      togglescratch,    {.v = scratchpadcmd } },

	{ MODKEY,			                    XKB_KEY_z,           incgaps,         {.i = +3 } },
	/* { MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_z,           spawn,            SHCMD("") }, */
	{ MODKEY,			                    XKB_KEY_x,           incgaps,         {.i = -3 } },
	/* { MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_x,           spawn,            SHCMD("") }, */
	{ MODKEY,			                    XKB_KEY_c,           spawn,            {.v = (const char*[]){ TERMINAL, "-e", "profanity", NULL } } },
	/* { MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_c,           spawn,            SHCMD("") }, */
	/* V is automatically bound above B_KEYin STACKKEYS */
	//{ MODKEY,				                XKB_KEY_b,           togglebar,        {0} },
	/* { MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_b,           spawn,            SHCMD("") }, */
	{ MODKEY,				                XKB_KEY_n,           spawn,            {.v = (const char*[]){ TERMINAL, "-e", "nvim", "-c", "VimwikiIndex", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_n,           spawn,            SHCMD(TERMINAL " -e newsboat ; pkill -RTMIN+6 dwmblocks") },
	{ MODKEY,				                XKB_KEY_m,          spawn,                  {.v = (const char*[]){ TERMINAL, "-e", "ncmpcpp", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_m,          spawn,                  SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle; kill -44 $(pidof dwmblocks)") },
	{ MODKEY,				                XKB_KEY_comma,      spawn,                  {.v = (const char*[]){ "mpc", "prev", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_comma,      spawn,                  {.v = (const char*[]){ "mpc", "seek", "0%", NULL } } },
	{ MODKEY,				                XKB_KEY_period,     spawn,                  {.v = (const char*[]){ "mpc", "next", NULL } } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_period,     spawn,                  {.v = (const char*[]){ "mpc", "repeat", NULL } } },

	{ MODKEY,				                XKB_KEY_Left,       focusmon,               {.i = -1 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_Left,       tagmon,                 {.i = -1 } },
	{ MODKEY,				                XKB_KEY_Right,      focusmon,               {.i = +1 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_Right,      tagmon,                 {.i = +1 } },

	{ MODKEY,				                XKB_KEY_Page_Up,    shiftview,              { .i = -1 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_Page_Up,    shifttag,               { .i = -1 } },
	{ MODKEY,				                XKB_KEY_Page_Down,  shiftview,              { .i = +1 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,		    XKB_KEY_Page_Down,  shifttag,               { .i = +1 } },
	{ MODKEY,				                XKB_KEY_Insert,     spawn,                  SHCMD("xdotool type $(grep -v '^#' ~/.local/share/larbs/snippets | dmenu -i -l 50 | cut -d' ' -f1)") },
 
 	{ MODKEY,				XKB_KEY_F1,         spawn,                  SHCMD("groff -mom /usr/local/share/dwm/larbs.mom -Tpdf | zathura -") },
 	{ MODKEY,				XKB_KEY_F2,         spawn,                  {.v = (const char*[]){ "tutorialvids", NULL } } },
 	{ MODKEY,				XKB_KEY_F3,         spawn,                  {.v = (const char*[]){ "displayselect", NULL } } },
 	{ MODKEY,				XKB_KEY_F4,         spawn,                  SHCMD(TERMINAL " -e pulsemixer; kill -44 $(pidof dwmblocks)") },
 	//{ MODKEY,				XKB_KEY_F5,         xrdb,                   {.v = NULL } }, // we don't have xresources on wayland. Maybe there's an alternative? Jacob Eva dec 2026
 	{ MODKEY,				XKB_KEY_F6,         spawn,                  {.v = (const char*[]){ "torwrap", NULL } } },
 	{ MODKEY,				XKB_KEY_F7,         spawn,                  {.v = (const char*[]){ "td-toggle", NULL } } },
 	{ MODKEY,				XKB_KEY_F8,         spawn,                  {.v = (const char*[]){ "mailsync", NULL } } },
 	{ MODKEY,				XKB_KEY_F9,         spawn,                  {.v = (const char*[]){ "mounter", NULL } } },
 	{ MODKEY,				XKB_KEY_F10,        spawn,                  {.v = (const char*[]){ "unmounter", NULL } } },
 	{ MODKEY,				XKB_KEY_F11,        spawn,                  SHCMD("mpv --untimed --no-cache --no-osc --no-input-default-bindings --profile=low-latency --input-conf=/dev/null --title=webcam $(ls /dev/video[0,2,4,6,8] | tail -n 1)") },
 	{ MODKEY,				XKB_KEY_F12,        spawn,                  SHCMD("remaps") },
 	{ MODKEY,				XKB_KEY_space,      zoom,                   {0} },
 	{ MODKEY|WLR_MODIFIER_SHIFT,		XKB_KEY_space,      togglefloating,         {0} },
 
 	{ 0,					XKB_KEY_Print,      spawn,                  SHCMD("maim pic-full-$(date '+%y%m%d-%H%M-%S').png") },
 	{ WLR_MODIFIER_SHIFT,			XKB_KEY_Print,      spawn,                  {.v = (const char*[]){ "maimpick", NULL } } },
 	{ MODKEY,				XKB_KEY_Print,      spawn,		       {.v = (const char*[]){ "dmenurecord", NULL } } },
 	{ MODKEY|WLR_MODIFIER_SHIFT,		XKB_KEY_Print,      spawn,                  {.v = (const char*[]){ "dmenurecord", "kill", NULL } } },
 	{ MODKEY,				XKB_KEY_Delete,     spawn,                  {.v = (const char*[]){ "dmenurecord", "kill", NULL } } },
 	{ MODKEY,				XKB_KEY_Scroll_Lock,spawn,                 SHCMD("killall screenkey || screenkey &") },

	{ 0, XKB_KEY_XF86AudioMute,                         	    spawn,                  SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle; kill -44 $(pidof dwmblocks)") },
	{ 0, XKB_KEY_XF86AudioRaiseVolume,                  	    spawn,                  SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 0%- && wpctl set-volume @DEFAULT_AUDIO_SINK@ 3%+; kill -44 $(pidof dwmblocks)") },
	{ 0, XKB_KEY_XF86AudioLowerVolume,                  	    spawn,                  SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 0%+ && wpctl set-volume @DEFAULT_AUDIO_SINK@ 3%-; kill -44 $(pidof dwmblocks)") },
	{ 0, XKB_KEY_XF86AudioPrev,                         	    spawn,                  {.v = (const char*[]){ "mpc", "prev", NULL } } },
	{ 0, XKB_KEY_XF86AudioNext,                         	    spawn,                  {.v = (const char*[]){ "mpc",  "next", NULL } } },
	{ 0, XKB_KEY_XF86AudioPause,                        	    spawn,                  {.v = (const char*[]){ "mpc", "pause", NULL } } },
	{ 0, XKB_KEY_XF86AudioPlay,                         	    spawn,                  {.v = (const char*[]){ "mpc", "play", NULL } } },
	{ 0, XKB_KEY_XF86AudioStop,                         	    spawn,                  {.v = (const char*[]){ "mpc", "stop", NULL } } },
	{ 0, XKB_KEY_XF86AudioRewind,                       	    spawn,                  {.v = (const char*[]){ "mpc", "seek", "-10", NULL } } },
	{ 0, XKB_KEY_XF86AudioForward,                      	    spawn,                  {.v = (const char*[]){ "mpc", "seek", "+10", NULL } } },
	{ 0, XKB_KEY_XF86AudioMedia,                        	    spawn,                  {.v = (const char*[]){ TERMINAL, "-e", "ncmpcpp", NULL } } },
	{ 0, XKB_KEY_XF86AudioMicMute,                      	    spawn,                  SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },
	/* { 0, XKB_KEY_XF86PowerOff,                       	    spawn,                  {.v = (const char*[]){ "sysact", NULL } } }, */
	{ 0, XKB_KEY_XF86Calculator,                        	    spawn,                  {.v = (const char*[]){ TERMINAL, "-e", "bc", "-l", NULL } } },
	{ 0, XKB_KEY_XF86Sleep,                             	    spawn,                  {.v = (const char*[]){ "sudo", "-A", "zzz", NULL } } },
	{ 0, XKB_KEY_XF86WWW,                               	    spawn,                  {.v = (const char*[]){ BROWSER, NULL } } },
	{ 0, XKB_KEY_XF86DOS,                               	    spawn,                  {.v = termcmd } },
	{ 0, XKB_KEY_XF86ScreenSaver,                       	    spawn,                  SHCMD("swaylock & xset dpms force off; mpc pause; pauseallmpv") },
	{ 0, XKB_KEY_XF86TaskPane,                          	    spawn,                  {.v = (const char*[]){ TERMINAL, "-e", "htop", NULL } } },
	{ 0, XKB_KEY_XF86Mail,                              	    spawn,                  SHCMD(TERMINAL " -e neomutt ; pkill -RTMIN+12 dwmblocks") },
	{ 0, XKB_KEY_XF86MyComputer,                        	    spawn,                  {.v = (const char*[]){ TERMINAL, "-e",  "lfub",  "/", NULL } } },
	/* { 0, XKB_KEY_XF86Battery,                        	    spawn,                  SHCMD("") }, */
	{ 0, XKB_KEY_XF86Launch1,                           	    spawn,                  {.v = (const char*[]){ "xset", "dpms", "force", "off", NULL } } },
	{ 0, XKB_KEY_XF86TouchpadToggle,                    	    spawn,                  SHCMD("(synclient | grep 'TouchpadOff.*1' && synclient TouchpadOff=0) || synclient TouchpadOff=1") },
	{ 0, XKB_KEY_XF86TouchpadOff,                       	    spawn,                  {.v = (const char*[]){ "synclient", "TouchpadOff=1", NULL } } },
	{ 0, XKB_KEY_XF86TouchpadOn,                        	    spawn,                  {.v = (const char*[]){ "synclient", "TouchpadOff=0", NULL } } },
	{ 0, XKB_KEY_XF86MonBrightnessUp,                   	    spawn,                  {.v = (const char*[]){ "xbacklight", "-inc", "15", NULL } } },
	{ 0, XKB_KEY_XF86MonBrightnessDown,                 	    spawn,                  {.v = (const char*[]){ "xbacklight", "-dec", "15", NULL } } },
	{ MODKEY,                    		XKB_KEY_j,          focusstack,       	    {.i = +1} },
	{ MODKEY,                    		XKB_KEY_k,          focusstack,       	    {.i = -1} },
    { MODKEY,                           XKB_KEY_j,          relativeswap,           {.i = +1} },
    { MODKEY,                           XKB_KEY_k,          relativeswap,           {.i = -1} },
    { MODKEY,                           XKB_KEY_v,          swapstack,              {.i = 0} }, // I think this line and the 4 above are correct but I'm not 100% sure...
	{ MODKEY,                    		XKB_KEY_i,          incnmaster,       	    {.i = +1} },
	{ MODKEY,                    		XKB_KEY_d,          incnmaster,       	    {.i = -1} },
	{ MODKEY,                    		XKB_KEY_h,          setmfact,         	    {.f = -0.05f} },
	{ MODKEY,                    		XKB_KEY_l,          setmfact,         	    {.f = +0.05f} },
	{ MODKEY,                    		XKB_KEY_Return,     zoom,             	    {0} },
	{ MODKEY,                    		XKB_KEY_Tab,        view,             	    {0} },
	//{ MODKEY,                    		XKB_KEY_t,          setlayout,        	    {.v = &layouts[0]} },
	//{ MODKEY,                    		XKB_KEY_f,          setlayout,        	    {.v = &layouts[1]} },
	//{ MODKEY,                    		XKB_KEY_m,          setlayout,        	    {.v = &layouts[2]} },
	{ MODKEY,                    		XKB_KEY_space,      setlayout,        	    {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, 		XKB_KEY_space,      togglefloating,   	    {0} },
	{ MODKEY,                    		XKB_KEY_e,          togglefullscreen, 	    {0} },
	{ MODKEY,                    		XKB_KEY_0,          view,             	    {.ui = ~0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, 		XKB_KEY_0,          tag,              	    {.ui = ~0} },
	{ MODKEY,                    		XKB_KEY_comma,      focusmon,         	    {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                    		XKB_KEY_period,     focusmon,         	    {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, 		XKB_KEY_comma,      tagmon,           	    {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, 		XKB_KEY_period,     tagmon,           	    {.i = WLR_DIRECTION_RIGHT} },
	TAGKEYS(                     		XKB_KEY_1,          0),
	TAGKEYS(                     		XKB_KEY_2,          1),
	TAGKEYS(                     		XKB_KEY_3,          2),
	TAGKEYS(                     		XKB_KEY_4,          3),
	TAGKEYS(                     		XKB_KEY_5,          4),
	TAGKEYS(                     		XKB_KEY_6,          5),
	TAGKEYS(                     		XKB_KEY_7,          6),
	TAGKEYS(                     		XKB_KEY_8,          7),
	TAGKEYS(                     		XKB_KEY_9,          8),
	{ MODKEY|WLR_MODIFIER_SHIFT, 		XKB_KEY_q,          quit,             {0} },

	/* Ctrl-Alt-Backspace and Ctrl-Alt-Fx used to be handled by X server */
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_BackSpace, quit, {0} },
	/* Ctrl-Alt-Fx is used to switch to another VT, if you don't know what a VT is
	 * do not remove them.
	 */
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ ClkLtSymbol, 0,      BTN_LEFT,   setlayout,      {.v = &layouts[0]} },
	{ ClkLtSymbol, 0,      BTN_RIGHT,  setlayout,      {.v = &layouts[2]} },
	{ ClkTitle,    0,      BTN_MIDDLE, zoom,           {0} },
	{ ClkStatus,   0,      BTN_MIDDLE, spawn,          {.v = termcmd} },
	{ ClkClient,   MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ ClkClient,   MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ ClkClient,   MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
	{ ClkTagBar,   0,      BTN_LEFT,   view,           {0} },
	{ ClkTagBar,   0,      BTN_RIGHT,  toggleview,     {0} },
	{ ClkTagBar,   MODKEY, BTN_LEFT,   tag,            {0} },
	{ ClkTagBar,   MODKEY, BTN_RIGHT,  toggletag,      {0} },
};

static const Axis axes[] = {
	{ MODKEY, AxisUp,   spawn, SHCMD("volume-up_EXAMPLE") },
	{ MODKEY, AxisDown, spawn, SHCMD("volume-down_EXAMPLE") },
};
