Version 1.1 (build 139): fixes for what players reported after 1.0, and new options. Thank you to everyone who reported problems here and in the Discord thread.

**Make your data again.** Several fixes are in the data (the invisible walls, the SEO MPX's reload, the AK47's sights), so run this release's `GITSFA-Vita-DataBuilder-win64.zip` on your PC, copy the `gitsfa` folder it makes over the one in `ux0:data/` (let VitaShell replace the files: your settings stay), then install `GITSFA-Vita.vpk`. 1.1 also starts with 1.0's data, but without those fixes. The data builder now also takes the game as Steam downloads it today (the August 2017 build) (#2, #3). If it stops with a FAILED step (for example out of memory while other programs are busy), run it again: it redoes only what failed.

**New**
- Pick up the guns enemies drop: an enemy drops the gun it was using, and you can take it (hold Square) even when it is not one of your loadout's. OPTIONS > GAME > PICK UP GUNS: ANY GUN / LOADED ONLY.
- Gyro aim (while aiming or always) with its own sensitivity, and flick stick (#1): OPTIONS > CONTROLS > GYRO.
- Every action can be put on another button: OPTIONS > CONTROLS > BUTTONS.
- Your own name instead of the Vita's user name: OPTIONS > GAME > PROFILE > NAME.
- Drive your own Tachikoma in Terminal Conquest: hold Square beside it to get in, hold Circle to get out (or OPTIONS > GAME > MY TACHIKOMA: YOU DRIVE).
- Anti-aliasing can be turned off: OPTIONS > GRAPHICS (from the next start).
- The buttons of a climb or vault are shown over its spot, as on the PC.

**Fixed**
- Crashes while loading a map (at the start of the next match, or of a custom match).
- Results and menu panels with no text, or drawn as stripes (#4, #10).
- Invisible walls that stopped bullets (#5), Combat Training's too.
- The SEO MPX could not reload (#6).
- Respawning with a picked-up gun instead of your loadout (#7).
- The AK47's iron sights aimed at the wrong part of the sight (#8).
- The M99D's shot delay carried over to the pistol (#9).
- Both teams starting in the same place (Train Station, Ghost Assault), and respawning next to enemies.
- The P-90S1's ammo counter off the screen; the Team Deathmatch scoreboard's team name over its score.
- Sniper scopes and some sights without the spawn and camouflage effects; the class label is above the operative on the OPERATIVE screen.
- LAN: a player whose Vita loads the map more slowly is no longer dropped at the countdown (#12; not tried with two Vitas yet).

Not changed: the shotguns keep the PC's v2.0 damage (#11).

Everyone in a room needs 1.1: rooms refuse other builds. Multiplayer has still only been tried with one Vita and a computer playing the second player. Please report what breaks in the [issues](../../issues), with `ux0:data/gitsfa/boot.log` (delete its lines starting with `net:` first if you used an internet room: they hold your internet address).
