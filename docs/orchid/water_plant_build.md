# The water plant: what's built

The plan is `docs/orchid/water_plant.md`, which is still on the branch `claude/kantu-water-plant-95ca46`. This file says what is in the game.

## W1: the stage counter and the water limits (17 December 2026)

### What's built

**The counter.** `VAR_WATER_PLANT_STATE` holds the stage, 0 to 7. The names are in `include/constants/water_plant.h`, and the rules are in `src/water_plant.c`, which runs before every map's own scripts.

| Stage | Name in the code | Begins at the next town once |
|---|---|---|
| 0 | `WATER_PLANT_NONE` | |
| 1 | `WATER_PLANT_PETITION` | `FLAG_DESALINATION_PLANT_DESTROYED` is set |
| 2, 3, 4 | `_APPROVED`, `_DIGGING`, `_BUILDING` | one, two and three of these are set, in any order: the sixth Badge, the control tower, the seventh Badge |
| 5 | `WATER_PLANT_WARM_RIVER` | stage 4 has been seen |
| 6 | `WATER_PLANT_COURTNEY_BEATEN` | W6's flag is set. **It doesn't exist yet** |
| 7 | `WATER_PLANT_OPEN` | W7's flag is set. **It doesn't exist yet** |

It goes up by one at most on each visit to a town. Houses, Gyms, stations and gatehouses don't count as leaving. Any other place outdoors does. `VAR_WATER_PLANT_TOWN` remembers which town the player is in, so that a visit is only counted once.

**The water limits.** Two people in each of fourteen towns, and three in Inka City. They were all there already. No new people, props, tiles or flags.

**The debug switch.** Flags & Vars, "Water plant stage…", just under "Desal. Plant gone". Up and down pick the stage, and A sets it.

- Stages 1 to 7 also set "Power Plant won" and "Desal. Plant gone" if the plant is still standing, so Inka City keeps in step.
- Stage 0 puts the plant back. "Power Plant won" stays on, so Inka City is dark again: switch that off too for an ordinary day.
- Turning "Desal. Plant gone" off also sets the stage to 0.
- The stage can still go up by itself afterwards. Set to 4, it's 5 at the next town.

### For the later phases

- **W6 and W7** each put their flag in one of the two marked lines at the top of `src/water_plant.c`. Nothing else is needed for stages 6 and 7.
- **Until then the story waits at stage 5,** so the water limits go on for ever, through the League and after it. Stages 6 and 7 can only be seen with the debug switch.
- **Scripts** read `var(VAR_WATER_PLANT_STATE)`. The new stage is already set when a town's `MAP_SCRIPT_ON_TRANSITION` runs.
- **The tower's flag** is being renamed from Archie to Matt on the plan's branch. `src/water_plant.c` accepts either name. The old one can go once that's merged.
- **Frea's Gym, Waterfall and the Industrial Park** are as they were.

### Old saves

- Somebody who already has the Badges and the tower gets one stage for each town visited after the explosion: 1, 2, 3, 4, 5.
- It's the same for somebody who is already Champion. **W7 has to decide what they see,** because they may have had Matt arrested in Tiksi before the ship is there to find.

### The lines

Each is one message box. "Plan" lines are the plan's own, word for word except where it says so. The rest are made up for this phase.

| Town | Who | Stages 1 and 2 | Stages 3 to 6 | Stage 7 |
|---|---|---|---|---|
| Telok Town | Boy playing hide and seek | Plan | The same | Plan |
| | Woman without her glasses | I put a bucket out for the rain, and now I can't find that, either. | I found my glasses! They were in the bucket. I'd drunk half of it. | Her usual line |
| Tosa Port | Sailor with the Vigoroth | Plan | The same | Plan |
| | Sailor on the jetty | I'm not allowed tap water for the jetty. Luckily, I've got the sea. | I scrub with sea water, and it dries white. Then I scrub off the salt. | Usual |
| Moongrove City | Fisherman | Plan, changed: I've been up to my knees in water all day, and I can't drink a drop of it. | The same | Plan |
| | Man in the fourth house | I can't wash my socks any more. The Wingull has stopped taking them. | The Wingull came back today, and it brought me a sock. I think it's pity. | Usual |
| Timah City | Orchid grower | Plan | The same | Plan |
| | Boy by the Mart | Mum says we have to share the bath with Lotad. Lotad goes first. | Mum says there's no bath until Sunday. I've never been so happy. | Usual |
| Faber Town | Worker | Plan | The same | Plan |
| | Hiker | I carry water up from the falls now. My knees aren't speaking to me. | I can carry four buckets up a cliff now. I used to have hobbies. | Usual |
| Pinestamp Town | Hiker in the south | Plan | The same | Plan |
| | Woman on the green | The pines are doing fine. It's the rest of us who need watering. | The pines smell lovely, and it's a good thing, because we don't. | Usual |
| Changu City | Businessman | Plan | The same | Plan |
| | Girl who watches Larry | Larry's set lunch comes without the soup now. He ate it just the same. | Larry's saving ten minutes a day by washing less. He spends them asleep. | Usual |
| Bura City | Hawker | Plan | The same | Plan |
| | Little girl | Maria says her cats wash without any water, so why can't we? | I tried to wash like a cat. I got as far as my elbows. | Usual |
| Juran City | Old woman by the flats | Plan | The same | Plan |
| | Little girl by the flats | The water only gets as far as the second floor. We live on the fourth! | I carry our water up four floors. I've got bigger arms than my dad! | Usual |
| Corral City | Boy on the beach | Plan | The same | Plan |
| | Man who likes ice cream | There's hardly any water, so I'm living on ice cream. It's a hard life. | I've had ice cream for every meal this week. I dream about soup. | Usual |
| Senoko City | Boy who counts turbines | Plan | The same | Plan |
| | Man in the second house | My electricity bill's the lowest in Tosa. My water bill's the highest. | I could boil a kettle for next to nothing, if I had anything to put in it. | Usual |
| Wavebreak Town | Old man | Plan | The same | Plan |
| | Old woman | We've a full rain barrel and nobody to share it with. It's quite a feeling. | A man from Changu tried to buy my rain barrel. He'd never seen one before. | Usual |
| Challenger Gate | Boy who's here for the café | Plan | The same | Plan |
| | Sandwich seller, second house | I used to give a cup of water with every sandwich. Now I give sympathy. | Nobody comes back for a second sandwich. They come back for the water. | Usual |
| Victory Village | Tourist by the raked garden | Plan | The same | Plan |
| | Tourist staying at the inn | A bath at the inn is one bucket. You have to choose which half to wash. | The inn gives you a bucket for your bath, and asks for it back afterwards. | Usual |
| Inka City | Second port worker | As built | As built | The water ships have all gone. Funny how quickly they left, too. |
| | Man in the square | As built | As built | The taps run all day now. I can finally use my pans for cooking. |
| | Old woman, second house | As built | As built | Nobody needs our well any more. I rather miss the queue. |

**Why one plan line changed:** the fisherman in Moongrove City stands on a path, so "I've got water up to my knees" looked wrong.

**Two lines run ahead of what's in the game.** Wavebreak Town mentions a petition that comes with W2, and Juran City mentions Marlin Co., whose sign goes up with W2.

**Pinestamp Town:** the woman isn't on the green on market days, and either of the two can be hired to work at the ranch. If both are, nobody in town mentions the water.

### Rules made up for this phase

- Two people for each town, and a second line from stage 3. The plan has one line for stages 1 to 6, which would be the same on five visits.
- What counts as leaving a town, as above. Stepping over the edge of a town and back does count.
- Pinestamp's allotments and ranch count as being in Pinestamp.
- The Industrial Park, the Battle Resort, Tiksi and the Sevii Islands aren't towns for this.

### Tested

In the emulator, on a test build of the same code:

- **The counter.** All fifteen towns before the explosion (nothing moves) and after it (stage 1, and no further). The three flags in all six orders. All three at once, with and without being Champion. In and out of a Centre, a gatehouse and the allotments.
- **On foot.** From Route 315 into Inka City, where the lights come back and Mo rings at stage 1. Through the door of Timah City's Centre, both ways.
- **The debug switch.** Every stage from the menu, up and down, and back to 0.
- **The lines.** All 31 people, at all eight stages, against the text above. Every new line was seen on screen in its box. Before the explosion they say what they always did.

**Not tested**

- The explosion itself leading into stage 1: the test set its flag instead. The trains, Fly and blacking out were stood in for by warping to the same places.
- A real old save. Its flags were set by hand.
- Play at an ordinary pace, by anybody.
