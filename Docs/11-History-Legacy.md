# 11 — History & Legacy (2015–2016)

## The 2015 project

ColdWarSubSim began in February 2015 as Derek Vanee's (Nsomnia) indie
project under Tek Game Studio: a post-WWII submarine simulator in the
spirit of *Silent Hunter*, built in Blender and (after a move from
Unity, and a brief "engine choice still up in the air" period around
the Unity 5 release) Unreal Engine 4, with mostly Blueprint and some
C++. The public repository `Nsomnia/ColdWarSubSim` holds 37 commits
from 11 February to 14 March 2015 — modelling first, code later.

What was actually built in those five weeks (see `MIGRATION.md` for the
full inventory):

- The Nautilus exterior hull (`Boat_Main.blend`, with mirror modifiers
  applied) and separate compartment files: Attack Center / Control
  Room, Bow (crew quarters + torpedo room), Main Quarters & Galley,
  Engine Room, Reactor, Stern.
- A modelled and textured Mk 14 torpedo.
- UV unwraps and early diffuse textures (incl. the Mk 19 plotter /
  nav table).
- UI mockups (compass, map, main overview display).
- A Unity thermocline test project: speed-of-sound-in-water graphs.
- Reference collection: SSN-571 blueprints, GUPPY system diagrams,
  NavSource photos, Ohio-class and Soviet Typhoon drawings.

The 2015 vision (from the original README, preserved on
`archive/2015-legacy`): start in 1946 with a GUPPY diesel boat,
tutorials into 1950, Nautilus sea trials in 1954, then a war with
Russia; choose your crew (12 officers, 50–100 enlisted) with ability
points; spend upgrade points on crew, food, spares and torpedoes;
captain's log and personal diary; difficulty from Landlubber to
Subnut; modding support in the spirit of Kerbal Space Program. That
vision is carried forward in `Docs/00-Vision.md` and
`Docs/02-Game-Design.md`, updated to start directly with Nautilus
and to offer both sides.

## The SubSim thread

The design was discussed in public from the start on SubSim
(subsim.com — founded by Neal Stevens, 26 January 1997; the largest
submarine/naval-gaming community, whose members consulted on *Silent
Hunter II/III*, *Dangerous Waters* and others):

- **"My Future Cold War 1945-1991 Sub Sim Project"**,
  https://www.subsim.com/radioroom/showthread.php?t=218165,
  started by **nsomnia, 2 February 2015**, 15 pages, still live in
  November 2026. Collaborator **ReallyDedPoet** posts in the thread
  (e.g. 29 March 2015).
- The opening posts record the Unity → UE4 switch, modelling SSN-571
  first, both US and Russian campaigns, a walkable ship, full
  dive-plane / ballast / trim / rudder / independent engine control,
  SH5-style date-gated tech (citing the `.upc` Alberich example),
  towed arrays, fast attacks, boomers, missiles, optional voice
  control, and a start in a post-war diesel boat with Nautilus as the
  first nuclear command — historically accurate equipment and dates,
  but at war with Russia.
- Derek's own Nautilus research posted in-thread (see
  `Docs/04-Ships-Submarines.md` for the fit): test depth 700 ft,
  24 kn submerged / 21–22 surfaced, 3,000 psi HPA, fuel rated 1 year
  lasting 18 months, jukebox / projector / Coke machine / ice-cream
  machine / automatic dishwasher, EM log "Sword", AN/BPS-5A radar,
  the aft-to-forward mast order, Mk 19 plotter, AN/WQC-2 sonar comms.
  He emailed 126 crew members and received hi-res drawings and
  layouts of the forward compartments from a veteran crew member.
- Water systems evaluated in 2015: Ocean4 (Unity Pro), Community
  Ocean Shader, Triton ($500, closed source) — the UE4-era predecessor
  thinking to today's Oceanology pick in `Docs/09-Tech-Stack.md`.
- All 10 Imgur images linked in the early posts still returned
  HTTP 200 in November 2026 (IDs listed in `Docs/10-Data-Sources.md`).

## The January 2016 restart — Operation Trident

In January 2016 the project was officially restarted. The update in
the original thread's opening post points to the new development
thread:

- **"Project Operation Trident Official Development Log"**,
  https://www.subsim.com/radioroom/showthread.php?t=224205.
  The game was renamed **Operation Trident** (working title
  **Project RedWater**).
- Plan: start with the US Pampanito-class GUPPY conversion, second
  command USS Nautilus, then the Russia campaign; UK/Canada/Denmark
  later; some surface-boat missions; price ideas of $21.99 full or
  $4.99 + $1.99 DLCs; difficulty Landlubber to Sub-Nut.
- Trello board: https://trello.com/b/W4yrCFe2/coldwarsubsim-wip
  — login-walled as of November 2026 ("Sign up to see this board",
  API returns 401). Contents unread without Derek's Trello login; it
  is not known whether the board is private or deleted.
  Tech-demo goal: first week of April 2016.
- The restart thread records that the 2015 effort "got fairly far
  with interiors, characters, controllable subs, enemy AI, torpedos"
  before the team left and the project was mothballed, and that a
  downloadable build was posted as development progressed.
- Donations for that phase were solicited via **paypal.me/OpTrident**
  with a credit mention.

## What happened after 2016 — and the files that may still exist

**This is an open question, not a settled fact.** The 2015 README says
the project "moved to a private repo". A June 2016 forum post by Derek
referred to SVN on his own hosting, moving to Perforce on 1 July 2016.
The user (Derek) is searching in November 2026 for later game files
that may survive in another source-control site such as Bitbucket, or
in the old SVN/Perforce hosting. **The push of this reboot skeleton to
`main` is held until that search concludes**, so any recovered later
work can be archived alongside the 2015 tree instead of being lost
again. If files are found, they belong on a second archive branch
(e.g. `archive/2016-operation-trident`) with a note added here, and
`MIGRATION.md` must be updated before the skeleton is pushed.

## SubSim funding — what is verified, and what is not

**Verified, documented SubSim funding:**

- **Projekt Messerwetzer (2002):** after Ubisoft abandoned *Silent
  Hunter II* / *Destroyer Command*, Ubisoft gave SubSim the source
  code to replace the broken multiplayer engine. SubSim donated
  $1,000; members raised $10,000 to pay a programmer. Free to all.
- **Wolfpack (2016–2019):** SubSim's first game production. Swedish
  students Oscar Wiberg and Einar Lundgren built the demo *HMS
  Marulken* as a bachelor's project; its Kickstarter stalled at ~$16k
  of a $25k goal. **On 21 June 2016 Neal Stevens agreed to fully fund
  and produce the game for a year** — he quit his job, flew to
  Stockholm, and the game was refocused on the German Type VII U-boat.
  Released on Steam 15 March 2019.

**Not verified: any SubSim/Neal Stevens donation to *this* project.**
A search of the accessible pages of the 2015 thread in November 2026
found no "donat" or "Neal" hits, and Neal Stevens does not appear in
the thread material read. The only donation mechanism found is Derek's
own paypal.me/OpTrident solicitation in the restart thread (above).
Derek's recollection of a SubSim donation may conflate this project
with Wolfpack or Projekt Messerwetzer, or the donation may be recorded
in a later thread page, a direct message, or the restarted dev thread
— **it must not be asserted in any doc, credit or README until Derek
supplies the link.** If the link arrives, update this section with the
exact URL and what it shows.
