# Professor Palm's research, and the gaps in the story

A plan, not built yet. The owner asked for the gaps to be filled on 17 December 2026, and pointed out what ties them
together: "the whole reason the player came to the region in the first place was to help Professor Palm with assessing
the biodiversity and habitat changes in the region".

## What the game has now

- **The reason you came is told well, once.** Palm's flashback and briefing (`TelokTown_PalmLabs`) say numbers are
  falling as the region develops, and ask you to collect data across Tosa.
- **Then it stops.** Palm rings once, outside Hana's Gym, and unlocks the Research tab on the phone. In the lab Palm
  only says "I've got to get back to work" for the rest of the game.
- **The Research tab works** (`src/research.c`): 20 tasks, research points, five ranks and a gift at each rank. Its
  text and rewards are placeholders, and nothing in the story looks at it.
- **Small pieces are already in place:** Palm's scientist in the North Tosa Reserve, someone in Moongrove who saw
  Lotad being counted, the station guard who knows you as Palm's assistant, and Palm's table at the petition.

## The gaps

1. **Nothing opens the train to Corral City,** so the sixth Badge and everything after it can't be reached.
2. **Nobody says where to go next** between the third Badge and the fifth, or after the two plants.
3. **The research has no middle or end.** The notes in `TODO.md` say what it should find: people are the cause,
   through building and through smuggled Pokémon.
4. **The long way to Bura City has no story on it** (Kantu Falls, Galangal Forest, Challenger Gate).
5. **The ending needs the farm,** and a player who skips Pinestamp is never told.
6. **Rematches:** the owner wants them for Gym Leaders, the Elite Four and the Champion only. Tosa's have no phase.
7. **Tiksi's region map is missing places** built since the map was drawn.

## The idea

**Palm is the one who sends you on.** After each Badge, Palm rings about the next place worth studying, and that place
is on the way to the next Gym. It matches the owner's notes: the Badges are how you earn access to more of the Reserve.

- Each call is two or three short boxes and one nudge. No directions, numbers or lists.
- Each place has **one short thing to see or do**, such as a scene with Palm's people. Nothing to collect in bulk.
- The story never waits for the Research tab. Finishing the Pokédex stays optional.

| After | Palm asks about | Which leads to | What you learn |
|---|---|---|---|
| Badge 1, Hana | Mt. Batok and the cliffs | Faber Town | Pokémon are moving uphill, away from the towns |
| Badge 2, Meru | Galangal Forest, past Kantu Falls | Bura City, the long way | Pokémon that don't belong in Tosa are living in the wood |
| Badge 3, Maria | The marsh, now the Rangers will let you in | Moongrove City | There are fewer Lotad than last year |
| Badge 4, Tork | The headlands by the wind farm | Senoko City | Some Pokémon have done well beside the turbines |
| The two plants | The reefs | Corral City, by train from Juran City | The sea is changing too |
| Badge 6, Marina | Where the strangers come from: the airport | Matt in the control tower | Team Torrent has been bringing them in |
| Badge 7, Larry | The river at Kantu Falls, which is too warm | Courtney (phase W4) | Somebody is doing this on purpose |
| Badge 8, Frea | Nothing. Come to the lab | The League | Palm's findings, with your name on them |

### The end of it

- **At the lab, before the League:** the findings. Torrent made it worse, but it was happening before they came.
- **As Champion:** you and Palm hand the findings to the League, and it acts on them. One visible change in the Reserve.
- **After Tiksi:** Palm meets you off the boat at Tosa Port, as in `TODO.md`.
- **The lab fills up** as you go: a map of Tosa on the wall, and new lines for Palm and the aide after each study.

## The phases

| Phase | What | Finished when |
|---|---|---|
| **G1** | The line to Corral City opens when you first reach Juran City. Saves already past that point get it too | You can win all eight Badges without the debug menu |
| **G2** | Palm's calls, the new lines in the lab, and an early mention of Uncle Seng, who counts Pokémon for Palm | After every Badge you know where to go next |
| **G3** | The seven studies, the wall map, and real text and rewards for the Research tab | Each study can be done once, and none can be missed for good |
| **G4** | Palm's findings: the lab, the League and the boat home | The research has an ending |
| **G5** | Tiksi's region map | Every place in Tiksi can be found on it |
| **G6** | Rematches for Tosa's eight Leaders, the Elite Four and Haru, once you're Champion | Each can be battled again at a higher level |

G1 and G5 need nothing else. G2 needs G1. G3 needs G2. G4 needs G3, and phases W6 and W7 of the water plant. The call
after the seventh Badge has to fit the calls from Meru and Haru in W4, so it's agreed with that session first.

## G5: what's missing from Tiksi's map

Checked against every map in the Tiksi group on dev, 17 December 2026.

| Place | Now |
|---|---|
| Tiksi Temple | Not on the map at all |
| The old tunnels | Not on the map at all |
| Mt. Drake | Its name shows under the cursor, with no marker |
| Rimba Wood, Lake Rasa, Lake Ingat, Lake Tekad | The same: a name, no marker |
| Quiet Cove and its sea cave | Counted as Furong Village |
| Snowbound Lodge | Counted as Route 409 |
| Rimba Wood, the three lakes and the old tunnels | Missing from the Pokédex's Habitats pages, so Palm's Tiksi survey skips their wild Pokémon |

`SnowTest` also calls itself Frigo Cave. It's a test map.

The map comes from `dev_scripts/orchid_ui/export_region_map_tiksi.py` and the tagger's `tags_tiksi.json`. Phase 10's
sections were added to the generated files as well, so compare the exporter's output with what's there before keeping it.

The same check found Kantu Peak and Kantu Cave missing from Tosa's map. They belong with W4 and W5.

## Assumed

- The train opens on reaching Juran City, because people there already talk about it. Marina's Gym still needs the
  fifth Badge, for Surf and Dive.
- The order of the Gyms stays open, and Palm's calls suggest an order without holding the player to it.
- The Guardians' rematches in Tiksi stay.
