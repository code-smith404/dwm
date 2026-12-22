/* SARBS DWM Konfiguration
 * 2026-09-11
 * Siehe LICENSE Datei für Copyright- und Lizenzdetails.
 */

/* Konstanten */
#define TERMINAL "st"
/* st: WM_CLASS class "st-256color" */
#define TERMCLASS "st-256color"
#define BROWSER "helcanium"

/* Erscheinungsbild */
static unsigned int borderpx	= 2;	// Rahmenbreite der Fenster in Pixeln (mango: border_px=2)
static unsigned int snap		= 22;	// Einrastabstand in Pixeln
static unsigned int gappih		= 8;	// Horizontaler innerer Abstand zwischen Fenstern (mango: gap_inner_horizontal)
static unsigned int gappiv		= 8;	// Vertikaler innerer Abstand zwischen Fenstern (mango: gap_inner_vertical)
static unsigned int gappoh		= 8;	/* Horizontaler äußerer Abstand zwischen Fenstern und Bildschirmrand (mango: gap_outer_horizontal) */
static unsigned int gappov		= 8;	/* Vertikaler äußerer Abstand zwischen Fenstern und Bildschirmrand (mango: gap_outer_vertical) */
static int swallowfloating		= 1;	/* 1 bedeutet schwebende Fenster standardmäßig "verschlucken" */
static int cursorwarp			= 1;	/* 1 bedeutet Mauszeiger wird beim Fokuswechsel ins Fenster zentriert */
static int smartgaps			= 1;	/* 1 bedeutet kein äußerer Abstand wenn nur ein Fenster existiert (mango: smart_gaps) */
static int showbar				= 1;	/* 1 = Platz reservieren; usealtbar=1 verhindert Zeichnen der dwm-Bar */
static int topbar				= 1;	/* 0 bedeutet Statusleiste unten statt oben */
static int barpadh				= 0;	/* Horizontaler Abstand links/rechts für schwebende Statusleiste */
static int barpadv				__attribute__((unused)) = 0;	/* Vertikaler Abstand oben/unten für schwebende Statusleiste (von dwm.c noch nicht ausgewertet) */
static int user_bh				= 10;	/* Raum um die Schriftart in Pixeln (Bar-Hoehe ~= 28px wie mangobar) */

/* anybar patch: externe Leiste (polybar) verwalten */
static int usealtbar			= 1;	/* 1 = externe Leiste (polybar) statt dwm-Bar */
static const char *altbarclass	= "Polybar";	/* WM_CLASS der externen Leiste. wmclasscontains() matcht seit containsCI() case-insensitiv (dwm.c) - Groß/Klein-schreibung egal. */
static const char *alttrayname	= "tray";	/* polybar Tray Instance-Name */
static const char *altbarcmd	= "polybar -c $HOME/.config/polybar/config.ini hack";	/* Externe Leiste starten (von dwm setup()) */
static int tagpadh				= -40;	/* Horizontaler Zusatzabstand der Tag-Nummern (auch negativ moeglich) */
/* Anzeigemodi der Tab-Leiste: nie, immer, nur im Monocle-Modus bei mehreren Fenstern */
/* Modi nach showtab_nmodes sind deaktiviert */
enum showtab_modes { showtab_never, showtab_auto, showtab_nmodes, showtab_always };
static const int showtab		= showtab_auto;	/* Standard Tab-Leisten Modus */
static const int toptab			= 1;			/* 0 bedeutet Tab-Leiste unten */
static const char *fonts[]		= {
    "Terminess Nerd Font Mono:size=12:antialias=true:autohint=true",
};
/* Nerd-Font-Symbol-Skalierung (Größen-Leiter) für die Leisten:
 * nf_symscale = oberster Faktor der Leiter. Die Leiter reicht von 0.6
 * (fest in drw.h: NFSYMMIN) bis zu diesem Wert und enthält auch Stufen
 * UNTER 1.0: übergroße Font-Designs (z.B. md-battery/fa-question mit
 * 93% des em) werden verkleinert, zu kleine (z.B. weather-Icons, 43%)
 * vergroessert.
 * nf_symcap = Zielgroesse: Jedes Symbol wird mit der groessten Stufe
 * gezeichnet, deren Tintenhoehe unter nf_symcap * Tintenhoehe eines
 * Grossbuchstabens ('M') bleibt. 1.0 = Symbole nie hoeher als der Text
 * (maximale Deckelung), 1.2-1.3 = Symbole dürfen etwas präsenter sein.
 * nf_symscale < 1.0 (z.B. 0) = Skalierung komplett aus.
 * Das Zellraster bleibt immer unveraendert: TEXTW(), Blockbreiten und die
 * Klick-Erkennung der Statusleiste bleiben konsistent. */
static float nf_symscale			= 1.6;
static float nf_symcap				= 1.2;
/* Farben: mangowm "yami look", Preset "dusk" (siehe ~/.config/mangobar/style.css) */
static char normbgcolor[]			= "#0d0a0f";
static char normbordercolor[]		= "#382759";
static char normfgcolor[]			= "#8c7d8f";
static char selfgcolor[]			= "#e6dee5";
static char selbordercolor[]		= "#8a5cf0";
static char selbgcolor[]			= "#2c2335";
static char urgbgcolor[]			= "#ffaa28";
static char urgfgcolor[]			= "#0d0a0f";

static const char *colors[][3] = {
/*						fg				bg				border				*/
	[SchemeNorm]   = {	normfgcolor,	normbgcolor,	normbordercolor },
	[SchemeSel]    = {	selfgcolor,		selbgcolor,		selbordercolor  },
	[SchemeUrg]    = {	urgfgcolor,		urgbgcolor,		urgbgcolor      },
};

typedef struct {
	const char *name;
	const void *cmd;
} Sp;
const char *spcmd1[] = {TERMINAL, "-n", "spterm", "-g", "120x30", NULL };
static Sp scratchpads[] = {
	{"spterm", spcmd1},
};

/* tagging */
static const char *tags[] = { "󰎤", "", "󰎪", "󰎭", "󰎱", "󰎳", "󰎶", "󰎹", "󰎼" };

static const Rule rules[] = {
/* xprop(1):
 *	WM_CLASS(STRING) = instance, class
 *	WM_NAME(STRING) = title
 */
/*	class			instance		title			tags mask	isfloating	isterminal	noswallow	monitor */
    { "Gimp",       NULL,			NULL,			1 << 8,		0,			0,			0,			-1 },
    { TERMCLASS,	NULL,			NULL,			0,			0,			1,			0,			-1 },
    { NULL,			NULL,			"Event Tester",	0,			0,			0,			1,			-1 },
    { TERMCLASS,	"floatterm",	NULL,			0,			1,			1,			0,			-1 },
    { TERMCLASS,	"bg",			NULL,			1 << 7,		0,			1,			0,			-1 },
    { TERMCLASS,	"spterm",		NULL,			SPTAG(0),	1,			1,			0,			-1 },
};

/* layout(s) */
static float mfact     = 0.55;				/* Größenfaktor des Master-Bereichs [0.05..0.95] */
static int nmaster     = 1;					/* Anzahl der Clients im Master-Bereich */
static int resizehints = 0;					/* 1 bedeutet Größenhinweise bei gekachelter Anordnung beachten */
static const int lockfullscreen = 1;		/* 1 erzwingt den Fokus auf das Vollbild-Fenster */
#define FORCE_VSPLIT 1						/* nrowgrid Layout: erzwingt vertikale Teilung bei zwei Clients */
#include "patches/vanitygaps.c"

/* Die verschiedenen Layouts */
static const Layout layouts[] = {
	/* Symbol   Anordnungsfunktion											*/
	{ "[]=",	tile },						/* Standard: Master links, Clients rechts */
	{ "TTT",	bstack },					/* Master oben, Clients unten	*/
	{ "[@]",	spiral },					/* Fibonacci-Spirale			*/
	{ "[\\]",	dwindle },					/* Nach rechts und links abnehmende Größe */
	{ "[D]",	deck },						/* Master links, Clients rechts im Monocle-Modus */
	{ "[M]",	monocle },					/* Alle Fenster übereinander	*/
	{ "|M|",	centeredmaster },			/* Master in der Mitte, Clients an den Seiten */
	{ ">M>",	centeredfloatingmaster },	/* Wie oben, aber Master schwebt */
	{ "><>",	NULL },						/* Keine Layout-Funktion bedeutet schwebendes Verhalten */
	{ NULL,		NULL },						/* alle fenster ins Bild holen	*/
};

/* key definitions */
#define MODKEY Mod4Mask			/* setzt Windows Taste als Haupt-Modifyer	*/
#define TAGKEYS(KEY,TAG) \
	{ ControlMask,		KEY,	view,	{.ui = 1 << TAG} }, \
	{ Mod1Mask,		KEY,	tag,	{.ui = 1 << TAG} },
#define STACKKEYS(MOD,ACTION) \
	{ MOD,	XK_j,	ACTION##stack,	{.i = INC(+1) } }, \
	{ MOD,	XK_k,	ACTION##stack,	{.i = INC(-1) } },

/* Shell commands use DWM's spawn() helper. */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }
static const char *termcmd[] = { TERMINAL, NULL };

#include <X11/XF86keysym.h>
#include <X11/keysymdef.h>
#include "patches/shiftview.c"

static const Key keys[] = {
	/* Terminal, launcher, and screenshots. */
	{ Mod1Mask,			XK_Return,	spawn,		{.v = termcmd} },
	{ Mod1Mask,			XK_space,	spawn,		SHCMD("rofi -show drun") },
	{ ControlMask,			XK_Print,	spawn,		SHCMD("$HOME/.config/mango/scripts/screenshot/screenshot.sh fullscreen clipboard") },
	{ ControlMask|ShiftMask,	XK_Print,	spawn,		SHCMD("$HOME/.config/mango/scripts/screenshot/screenshot.sh fullscreen save") },
	{ 0,			XK_Print,	spawn,		SHCMD("$HOME/.config/mango/scripts/screenshot/screenshot.sh region clipboard") },
	{ ShiftMask,			XK_Print,	spawn,		SHCMD("$HOME/.config/mango/scripts/screenshot/screenshot.sh region save") },

	/* Window focus, stacking, and tags. */
	{ MODKEY,			XK_m,		quit,		{0} },
	{ Mod1Mask,			XK_q,		killclient,	{0} },
	{ Mod1Mask,			XK_Tab,		shiftview,	{.i = +1} },
	{ Mod1Mask|ShiftMask,		XK_Tab,		shiftview,	{.i = -1} },
	{ Mod1Mask,			XK_Left,	focusstack,	{.i = INC(-1)} },
	{ Mod1Mask,			XK_Right,	focusstack,	{.i = INC(+1)} },
	{ Mod1Mask,			XK_Up,		focusstack,	{.i = INC(-1)} },
	{ Mod1Mask,			XK_Down,	focusstack,	{.i = INC(+1)} },
	{ MODKEY|ShiftMask,		XK_Up,		pushstack,	{.i = INC(+1)} },
	{ MODKEY|ShiftMask,		XK_Left,	pushstack,	{.i = INC(+1)} },
	{ MODKEY|ShiftMask,		XK_Down,	pushstack,	{.i = INC(-1)} },
	{ MODKEY|ShiftMask,		XK_Right,	pushstack,	{.i = INC(-1)} },
	STACKKEYS(MODKEY, focus)
	STACKKEYS(MODKEY|ShiftMask, push)
	TAGKEYS(XK_1, 0)
	TAGKEYS(XK_2, 1)
	TAGKEYS(XK_3, 2)
	TAGKEYS(XK_4, 3)
	TAGKEYS(XK_5, 4)
	TAGKEYS(XK_6, 5)
	TAGKEYS(XK_7, 6)
	TAGKEYS(XK_8, 7)
	TAGKEYS(XK_9, 8)
	{ MODKEY,			XK_0,		view,		{.ui = ~0} },
	{ MODKEY|ShiftMask,		XK_0,		tag,		{.ui = ~0} },
	{ MODKEY,			XK_Tab,		view,		{0} },
	{ MODKEY,			XK_Left,	shiftview,	{.i = -1} },
	{ MODKEY,			XK_Right,	shiftview,	{.i = +1} },
	{ ControlMask,			XK_Left,	shiftview,	{.i = -1} },
	{ ControlMask,			XK_Right,	shiftview,	{.i = +1} },
	{ MODKEY|ControlMask,		XK_Left,	shifttag,	{.i = -1} },
	{ MODKEY|ControlMask,		XK_Right,	shifttag,	{.i = +1} },
	{ MODKEY,			XK_Page_Up,	shiftview,	{.i = -1} },
	{ MODKEY|ShiftMask,		XK_Page_Up,	shifttag,	{.i = -1} },
	{ MODKEY,			XK_Page_Down,	shiftview,	{.i = +1} },
	{ MODKEY|ShiftMask,		XK_Page_Down,	shifttag,	{.i = +1} },
	{ MODKEY,			XK_numbersign,	shiftview,	{.i = +1} },
	{ MODKEY|ShiftMask,		XK_numbersign,	shifttag,	{.i = +1} },
	{ MODKEY,			XK_semicolon,	shiftview,	{.i = +1} },
	{ MODKEY|ShiftMask,		XK_semicolon,	shifttag,	{.i = +1} },
	{ Mod1Mask|ShiftMask,		XK_Left,	focusmon,	{.i = -1} },
	{ Mod1Mask|ShiftMask,		XK_Right,	focusmon,	{.i = +1} },
	{ MODKEY|Mod1Mask,		XK_Left,	tagmon,		{.i = -1} },
	{ MODKEY|Mod1Mask,		XK_Right,	tagmon,		{.i = +1} },

	/* Window state and layouts. */
	{ MODKEY,			XK_g,		togglesticky,	{0} },
	{ MODKEY,			XK_s,		togglesticky,	{0} },
	{ Mod1Mask,			XK_backslash,	togglefloating,	{0} },
	{ Mod1Mask,			XK_a,		zoom,		{0} },
	{ Mod1Mask,			XK_f,		togglefullscr,	{0} },
	{ Mod1Mask,			XK_z,		togglescratch,	{.ui = 0} },
	{ MODKEY|ShiftMask,		XK_Return,	togglescratch,	{.ui = 0} },
	{ MODKEY|ShiftMask,		XK_apostrophe,	togglesmartgaps,	{0} },
	{ MODKEY,			XK_n,		setlayout,	{0} },
	{ MODKEY,			XK_t,		setlayout,	{.v = &layouts[0]} },
	{ MODKEY|ShiftMask,		XK_t,		setlayout,	{.v = &layouts[1]} },
	{ MODKEY,			XK_z,		setlayout,	{.v = &layouts[2]} },
	{ MODKEY|ShiftMask,		XK_z,		setlayout,	{.v = &layouts[3]} },
	{ MODKEY,			XK_u,		setlayout,	{.v = &layouts[4]} },
	{ MODKEY|ShiftMask,		XK_u,		setlayout,	{.v = &layouts[5]} },
	{ MODKEY,			XK_i,		setlayout,	{.v = &layouts[6]} },
	{ MODKEY|ShiftMask,		XK_i,		setlayout,	{.v = &layouts[7]} },
	{ MODKEY|ShiftMask,		XK_f,		setlayout,	{.v = &layouts[8]} },
	{ MODKEY,			XK_o,		incnmaster,	{.i = +1} },
	{ MODKEY|ShiftMask,		XK_o,		incnmaster,	{.i = -1} },
	{ MODKEY,			XK_h,		setmfact,	{.f = -0.05} },
	{ MODKEY,			XK_l,		setmfact,	{.f = +0.05} },
	{ MODKEY,			XK_a,		togglegaps,	{0} },
	{ MODKEY|ShiftMask,		XK_a,		defaultgaps,	{0} },
	{ MODKEY,			XK_y,		incrgaps,	{.i = +3} },
	{ MODKEY|ShiftMask,		XK_y,		incrgaps,	{.i = -3} },
	{ Mod1Mask|ShiftMask,		XK_x,		incrgaps,	{.i = +1} },
	{ Mod1Mask|ShiftMask,		XK_z,		incrgaps,	{.i = -1} },
	{ Mod1Mask|ShiftMask,		XK_r,		togglegaps,	{0} },
	{ MODKEY,			XK_b,		togglebar,	{0} },
	{ MODKEY|ShiftMask,		XK_b,		tabmode,	{-1} },
	{ MODKEY,			XK_space,	zoom,		{0} },
	{ MODKEY|ShiftMask,		XK_space,	togglefloating,	{0} },

	/* Audio and brightness use the installed PipeWire/sysfs helpers. */
	{ MODKEY,			XK_equal,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%+") },
	{ MODKEY|ShiftMask,		XK_equal,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 15%+") },
	{ MODKEY,			XK_minus,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-") },
	{ MODKEY|ShiftMask,		XK_minus,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 15%-") },
	{ MODKEY,			XK_plus,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%+") },
	{ MODKEY|ShiftMask,		XK_plus,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 15%+") },
	{ MODKEY|ShiftMask,		XK_m,		spawn,		SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle") },
	{ 0,			XF86XK_AudioMute,	spawn,		SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle") },
	{ 0,			XF86XK_AudioRaiseVolume,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%+") },
	{ 0,			XF86XK_AudioLowerVolume,	spawn,		SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-") },
	{ 0,			XF86XK_AudioMicMute,	spawn,		SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },
	{ MODKEY,			XK_F4,		spawn,		{.v = (const char*[]){ "pavucontrol", NULL } } },
	{ 0,			XF86XK_MonBrightnessUp,	spawn,		SHCMD("$HOME/.local/bin/bar-brightness up 10") },
	{ 0,			XF86XK_MonBrightnessDown,	spawn,		SHCMD("$HOME/.local/bin/bar-brightness down 10") },

	/* Applications and session controls with installed commands. */
	{ MODKEY,			XK_F1,		spawn,		{.v = (const char*[]){ BROWSER, "https://sarbs.xyz/handbuch/", NULL } } },
	{ MODKEY|ShiftMask,		XK_F5,		quit,		{.i = 1} },
	{ MODKEY,			XK_w,		spawn,		{.v = (const char*[]){ BROWSER, NULL } } },
	{ MODKEY|ShiftMask,		XK_r,		spawn,		{.v = (const char*[]){ TERMINAL, "-e", "btop", NULL } } },
	{ MODKEY,			XK_d,		spawn,		SHCMD("rofi -show drun") },
	{ 0,			XF86XK_PowerOff,	spawn,		{.v = (const char*[]){ "systemctl", "poweroff", NULL } } },
	{ 0,			XF86XK_Sleep,		spawn,		{.v = (const char*[]){ "systemctl", "suspend", NULL } } },
	{ 0,			XF86XK_WWW,		spawn,		{.v = (const char*[]){ BROWSER, NULL } } },
	{ 0,			XF86XK_DOS,		spawn,		{.v = termcmd} },
	{ 0,			XF86XK_TaskPane,	spawn,		{.v = (const char*[]){ TERMINAL, "-e", "btop", NULL } } },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click				event mask		button			function		argument */
#ifndef __OpenBSD__
	{ ClkWinTitle,			0,				Button2,		zoom,			{0} },
	/* Scroll = volume, Shift+Scroll = brightness */
#endif
	{ ClkClientWin, 		MODKEY,			Button1,		movemouse,		{0} },
	{ ClkClientWin, 		MODKEY,			Button2,		defaultgaps,	{0} },
	{ ClkClientWin, 		MODKEY,			Button3,		resizemouse,	{0} },
	{ ClkClientWin, 		MODKEY,			Button4,		incrgaps,		{.i = +1} },
	{ ClkClientWin, 		MODKEY,			Button5,		incrgaps,		{.i = -1} },
	{ ClkTagBar,			0,				Button1,		view,			{0} },
	{ ClkTagBar,			0,				Button3,		toggleview,		{0} },
	{ ClkTagBar,			MODKEY,			Button1,		tag,			{0} },
	{ ClkTagBar,			MODKEY,			Button3,		toggletag,		{0} },
	{ ClkTagBar,			0,				Button4,		shiftview,		{.i = -1} },
	{ ClkTagBar,			0,				Button5,		shiftview,		{.i = 1} },
	{ ClkTabBar,			0,				Button1,		focuswin,		{0} },
	{ ClkRootWin,			0,				Button2,		togglebar,		{0} },
	{ ClkRootWin,			0,				Button4,		shiftview,		{.i = -1} },
	{ ClkRootWin,			0,				Button5,		shiftview,		{.i = +1} },
};

