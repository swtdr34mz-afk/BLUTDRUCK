/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "INPUT", u8"Drives the sound into the compressor. More input, more pressure. The level is matched for you." },
    { "RATIO", u8"4:1 to 20:1. ALL IN: every button at once, dirty and wild." },
    { "ATTACK", u8"How fast it grabs. 0.02 ms catches everything, 3 ms lets the hit through." },
    { "RELEASE", u8"How fast it lets go. Short: louder and busier." },
    { "OUTPUT", u8"Extra level after the automatic match." },
    { "GRIT", u8"The dirt of the transistors: from clean to rough." },
    { "LOW CUT", u8"The detector hears no bass below this." },
    { "MIX", u8"Less than 100 %: the untouched signal beside the squashed one." },
    { "DISPLAY", u8"The gain reduction. In the bright zone it is working hard." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"A fast FET compressor for drums, bass and voices.", u8"" },
    { 'H', u8"Pressure in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a snare, a bass or a voice (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Turn INPUT up until the needle dances around 7." },
    { 'R', u8"STEP 3", u8"ATTACK slower for more punch, RELEASE faster for more energy." },
    { 'H', u8"ALL IN", u8"" },
    { 'P', u8"PRO, RATIO all the way up: the famous trick of pushing every ratio button at once. Great on room microphones, with MIX around 40 %.", u8"" },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
