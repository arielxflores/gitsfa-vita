Version 1.2 (build 143): fixes for what players reported after 1.1. Thank you to everyone who sent logs and videos.

**Make your data again.** Several fixes are in the data (iron sights, weapon animations), so run this release's `GITSFA-Vita-DataBuilder-win64.zip` on your PC, copy the `gitsfa` folder it makes over the one in `ux0:data/` (let VitaShell replace the files: your settings stay), then install `GITSFA-Vita.vpk`. 1.2 also starts with older data, but without those fixes.

**Fixed**
- The menus and results losing their text and panels after many matches in one session: every match kept 2 MB of graphics memory (#14).
- Ad-hoc rooms failing with "Ad-hoc connection failed (-2146433535)" on every start after the first (#12).
- The F2020, F-MAS G1 and UMP-45S1 iron sights: the shots now go to the front post's tip (#13).
- The AK47's sight: no white square in the rear sight (#13).
- Bolt-action rifles (M99D, MM200, CM2010, SEBURO SR): the next shot is ready as soon as the bolt is worked (#13).
- Stretched forearms in some weapon animations: the MM200 / M99D / CM2010 shot, the STA-12S's reload end, some sniper idles and reloads (#13).
- The KSG-G1's aimed shot no longer takes the gun out of view (#13); the KRIS-SV's sprint keeps the left hand on its grip (#13).
- Combat Training: the target counter of Hip Firing (and of the other target steps) went back to 0 when the next targets appeared, so the program could not be finished. It now counts on.
- The BOTS setting (EASY to VETERAN) did nothing: every level played the same. Now HARD and VETERAN bots open fire sooner, aim better at you and pause less between bursts; EASY bots are slower and miss more; NORMAL plays as before.
- The data builder now says that only the `gitsfa` folder goes on the Vita: its work folder (the unpacked PC game, several GB) stays on the PC and can be deleted.
- Terminal Conquest: the terminals are lit as on the PC; your team's Tachikoma is outlined only where something hides it.
- The SELECT prompt is no longer drawn on the HUD in a match.

Everyone in a room needs 1.2: rooms refuse other builds. LAN rooms have been played between two Vitas by a player; ad-hoc rooms are not tested between two Vitas yet. Please report what breaks in the [issues](../../issues), with `ux0:data/gitsfa/boot.log` (delete its lines starting with `net:` first if you used an internet room: they hold your internet address).
