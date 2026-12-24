# 01 — Story & Campaign

## Premise (design proposal)

It is 1954. The Cold War has been cold for nine years. In this timeline
it does not stay cold. A shooting incident in the Barents Sea — a Soviet
Whiskey-class boat and an American destroyer, both captains convinced
the other fired first — escalates through the winter of 1954–55 into an
undeclared naval war, and then into a declared one. There is no
D-Day-style invasion of Europe in this story: the war is fought the way
the navies of 1954 could fight it — under the sea, on the sea lanes,
and from the air over the GIUK gap.

The player chooses a side at campaign start. The two campaigns share a
world, a timeline and a war, but not a story: American boats hunt
Soviet submarines and strangle the Northern Fleet's access to the
Atlantic; Soviet boats hunt convoys, carrier groups and the American
boats sent to stop them.

## Structure

- **Prologue (diesel).** Following the original 2015 design and the
  January 2016 restart plan, the player starts in a post-war diesel
  boat, not in Nautilus. US side: a GUPPY conversion — the restart
  thread names the **Pampanito class** as the starting boat — used for
  interactive tutorials that teach the boat, the stations and the sea.
  The tutorials are skippable and carry the player into the early
  1950s. Soviet side: a Whiskey-class (Project 613) boat out of
  Polyarny, with the same tutorial arc.
- **First nuclear command.** On the US side the player is offered
  command of **USS Nautilus (SSN-571)** after her commissioning on
  30 September 1954, beginning with sea trials that teach nuclear
  propulsion: no snorkelling, no surfacing to charge batteries, but a
  reactor with its own temperatures, pressures and failure modes.
  Soviet side: the first November-class (Project 627) boat from 1959,
  fast and very loud — a different bargain with the same ocean.
- **The war.** Scripted flashpoints (Barents incident, GIUK-gap
  convoy battles, Mediterranean incidents) interleave with a dynamic
  campaign: patrol assignments, convoys, task groups and hunter-killer
  groups generated from the war state, so no two campaigns play the
  same. Performance matters — tonnage sunk, boats saved, missions
  completed — and the war's progress responds to it (the *Cold Waters*
  model).
- **Later commands.** As historically later classes become available,
  the player may take command of a new boat — at the cost of leaving
  the old crew and upgrades behind, with a partial upgrade-point
  refund based on time in command and patrol record (2015 design).
  Planned later commands: US — Skate, Skipjack, Thresher/Permit
  classes; Soviet — Romeo, Golf, Juliett, Echo. UK, Canadian and
  Danish boats were named in the 2016 restart as later additions, not
  launch content.

## Horizon extension — 1954–1991, phased (adopted 2026-12-24, `DEC-05`)

The baseline scope above (1954–1962, M1–M4) is unchanged as the first
shippable game. Past it, the campaign clock continues: **M5 (1963–1979)**
adds later US/Soviet classes and by-date threats (P-3 Orion 1962,
Tu-142 1968 AI-only, Mk 48 1972…), and **M6 (1980–1991)** plays the
endgame to a performance-driven war termination. Nothing in the
extension repeals era discipline: each year only contains what
historically existed in that year (see `Docs/04-Ships-Submarines.md`
for traps, and `TODO.md` M5/M6 for task IDs).

## Tech gating — date-gated, like Silent Hunter 5

Technology unlocks by campaign date, not by player level — the model
the original design took from SH5's `.upc` system (the 2015 thread
cites the Alberich anechoic-coating upgrade as the example). Examples:

| Date | Unlock |
|---|---|
| 1954 | Nautilus (US), S2W reactor, Mk 16 torpedo as standard |
| 1957 | Mk 37 homing torpedo; Whiskey deck guns removed historically |
| 1958 | Sopka coastal cruise-missile batteries (Soviet shores); Operation Sunshine — the North Pole transit — as a scripted mission |
| 1959 | November-class (Soviet); towed-array experiments |
| 1961 | Holy Loch / Rota refit sites; ASROC on US escorts |
| Aug 1962 | P-3 Orion enters service — the campaign's hardest ASW threat, arriving at the very end of the window |

Equipment that predates its date cannot be bought, fitted or fought
against. See `Docs/04-Ships-Submarines.md` for the anachronism traps.

## Campaign systems

- **Patrols.** A patrol ends when provisions, ammunition or the
  mission dictate, or when the player chooses to return. Returning to
  port takes game time (transit at high compression). In port: upgrade
  points from patrol performance, crew promotions and medals, refit
  and re-arming, new orders.
- **Crew.** Chosen from a roster at campaign start (2015 design: 12
  officers, 50–100 enlisted). Officers oversee a department (sonar,
  weapons, engineering, navigation). Crew have passive skills (always
  on) and active abilities (time-limited, player-triggered). Morale
  decays on long patrols and recovers in port and with good food.
- **Logistics.** Torpedoes, spare parts, food and (for diesel boats)
  fuel are bought with upgrade points before sailing and spent on
  patrol. No spare part for a failed pump means the patrol ends — or
  a rescue tug comes, and the enemy may find you first.
- **Captain's log and diary.** An automatic log (radio/sonar/radar
  contacts, firings, hits, sinkings, breakdowns, HQ messages) plus a
  player-written diary, each entry stamped with date, time and
  position. Both are save-game data, not flavour text.
- **Communications.** Underwater, no HQ contact. Surfaced, snorkelling
  or with a towed antenna out, the player receives contact reports
  ("Enemy convoy of 1 small warship and 13 merchants seen at 13:00 on
  8 Mar 1961. Course 241, speed 12 kn") — but anything above the water
  raises the chance of being seen.

## The 2016 restart — Operation Trident

In January 2016 the project was officially restarted under the working
title **Operation Trident** (working title **Project RedWater**), with a
new development thread, "Project Operation Trident Official Development
Log" (https://www.subsim.com/radioroom/showthread.php?t=224205), a
Trello board (https://trello.com/b/W4yrCFe2/coldwarsubsim-wip — the
board is login-walled as of November 2026: "Sign up to see this board",
API returns 401; its contents are unread without Derek's Trello login,
and it is not known whether it is private or deleted) and a tech-demo goal of the first
week of April 2016. The restart thread records that the 2015 effort
"got fairly far with interiors, characters, controllable subs, enemy
AI, torpedos" before the team left and the project was mothballed, and
that a downloadable build was posted as development progressed.

The restart plan confirms the campaign shape used here: start with the
US Pampanito-class GUPPY, second command USS Nautilus, then the Russia
campaign; UK/Canada/Denmark later; some surface-boat missions; price
ideas of $21.99 full or $4.99 + $1.99 DLCs; difficulty Landlubber to
Sub-Nut. Donations for that phase were solicited via
paypal.me/OpTrident with a credit mention — that is Derek's own
solicitation, not a SubSim donation to the project. See
`Docs/11-History-Legacy.md` for the full, sourced history and the
unverified-donation note.

## Appendix — 2016 predecessor variant (proposal, pending `LEG-06`)

The recovered 2016 *Redwater* GDD (v0.12ptd; summarised in
`Docs/15` §C.2, full text in git-ignored
`Reference/DriveDrop-20261224/docx-text/`) told the opening
differently: start ~1946–48 in the first **Tang-class** boat, three
scripted missions (tutorial → "War Looming" → "War Declared" with a
Sequencer cutscene) into a dynamic **1946–49** free-play phase, with
Nautilus as the early nuclear goal; plus a fully scripted opening
cutscene (fleet boat vs Soviet boat torpedo duel, §6 of the GDD) and
a "Thresher deep-diving rescue" side mission. This is **not adopted**
— the current GUPPY/Pampanito prologue stands — but Tang-start vs
GUPPY-start is an open decision for Derek (`LEG-06` in `TODO.md`).
Any cutscene/design reuse goes through `LEG-07` as labelled proposals.

## Tone

No jingoism, no cartoon villains. Both sides have competent crews,
brave captains and bad orders. The sea is the antagonist; the war is
the tragedy. Briefings and logs are written in the plain, dated style
of naval signals, and the diary is the player's own voice.
