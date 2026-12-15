# Lesson 1: charging a battery with the sun

Lesson 1 is the first complete lesson. Learners answer questions by **putting physical game pieces on three RFID readers** instead of tapping the screen. This document explains the lesson as a learner plays it, and how the code makes it work.

*Code: [src/services/lesson_service.cpp](../src/services/lesson_service.cpp) (logic), [src/app/lesson_effects.cpp](../src/app/lesson_effects.cpp) (animations), [src/drivers/rfid.cpp](../src/drivers/rfid.cpp) (readers), [include/assets/lesson1_backgrounds.inc](../include/assets/lesson1_backgrounds.inc) (pictures). The design comes from the "LevelDesign" Figma file.*

- [The physical game](#the-physical-game)
- [How EEZ and the code share the work](#how-eez-and-the-code-share-the-work)
- [The steps](#the-steps)
- [Answering a question](#answering-a-question)
- [The clear step](#the-clear-step)
- [The three stories](#the-three-stories)
- [Reward](#reward)
- [Progress bar](#progress-bar)
- [Timings](#timings)
- [Changing the lesson](#changing-the-lesson)

---

## The physical game

- **Three RFID readers** in a row under the screen: reader 1 = left, 2 = middle, 3 = right. They match the left, middle and right picture of a question.
- **Five game pieces**, each with a tag: Solar panel, Sun, Battery, Light bulb, House (UIDs in [hardware.md](hardware.md#rfid-game-pieces)).
- The readers are polled every 50 ms from `loop()`. A piece counts as **lifted** after 3 polls in a row without an answer, so a single missed read does not count as lifting.

## How EEZ and the code share the work

| EEZ (flows and widgets) | `lesson_service.cpp` |
|---|---|
| One panel per step; shows the panel for `currentPanel` | Decides when `currentPanel` moves on |
| The Next button and its flow (adds 1 to `currentPanel`; "Complete Level" on the last step adds the coins and unlocks the next level) | Fades Next in, hides it on questions, redirects Next where needed |
| `lessonChoice` picks which story's panels show | Sets `lessonChoice` when a story is picked |
| Answer tiles as pictures | Makes them **not** clickable (answered with the readers); judges the pieces |
| – | KEEP UP popup, shaking, red flash, flying tile, reward overlay with confetti |

Flow variables used: `currentLevel` (1 for this lesson), `currentPanel` (the step), `lessonChoice` (1 battery, 2 lamp, 3 house).

## The steps

| Step | Panel | What the learner sees | Moves on by |
|---|---|---|---|
| 0 | `lesson_step_0` | Introduction with an empty battery | **Next** |
| 1 | `lesson_step_clear` | "Take all the tiles off the readers!" | Automatically, 0.8 s after all readers are empty (skipped if they already are) |
| 2 | `lesson_step_1` | **Question 1:** "What do you need to charge a battery?" — *Solar panel + ? → Battery*. Choice tiles: Sun, Light bulb, House | Right answer on the **middle** reader → KEEP UP! |
| 3 | `lesson_step_2` | The answer: Solar panel + Sun → Battery | **Next** |
| 4 | `lesson_step_3` | "Your battery is charging..." | Automatically after 1.8 s |
| 5 | `lesson_step_4` | "Your battery is charging more..." | Automatically after 1.8 s |
| 6 | `lesson_step_5` | "Your battery is full!" | **Next** |
| 7 | `lesson_step_clear` | "Take all the tiles off the readers!" (same panel as step 1) | Automatically, as step 1 |
| 8 | `lesson_step_6` | **Question 2:** "What would you use your battery charge for?" — *Solar panel + cloudy Sun → ?*. Choice tiles: Battery, Light bulb, House | Any not-yet-played choice on the **right** reader |
| 9 | `lesson_step_7` | The pick: cloudy Sun + Solar panel → the chosen item | **Next** |
| 10–13 | `lesson_branch_N_0..3` | The story for the choice (N = 1, 2 or 3) | **Next** on each step |
| → 7 | | Back to the clear step and question 2, for the next story | |
| 13 (end) | | After all three stories: reward | Reward closes → level complete |

```mermaid
stateDiagram-v2
    [*] --> Intro: step 0
    Intro --> Clear1: Next
    Clear1 --> Q1: readers empty
    Q1 --> Q1: wrong piece (shake + red)
    Q1 --> Answer1: Sun on middle reader (KEEP UP!)
    Answer1 --> Charging: Next
    Charging --> Full: auto 1.8 s × 2
    Full --> Clear2: Next
    Clear2 --> Q2: readers empty
    Q2 --> Pick: Battery / Light bulb / House on right reader
    Pick --> Story: Next
    Story --> Clear2: Next on last story step (stories left)
    Clear2 --> Reward: all 3 stories done
    Reward --> [*]: level complete (+10 coins)
```

## Answering a question

A question picture has three slots above the three readers. Two show the pieces that belong there. The slot over the **answer reader** shows a "?".

1. **Laying out the sum:** the two side pieces must lie on their own readers (question 1: Solar panel on the left, Battery on the right). A side piece that is not placed yet is shown **faded** (40 % opacity). When it is placed, its picture **pops** in.
2. **Placing an answer:** when a piece is put on the answer reader:
   - If it is one of the choice tiles on screen, its picture **flies up** from the small tile into the "?" (0.45 s). The small tile stays faded, as if it left its place.
   - The answer only counts once it has landed **and** the side pieces lie correctly.
3. **Right answer:**
   - Question 1: the "KEEP UP!" popup shows for 1.4 s, then the next step.
   - Question 2: the story is chosen (`lessonChoice`) and the next step follows at once.
4. **Wrong piece:** on **any** reader, a wrong piece makes its picture **shake** ("no") and turn **red**. It stays light red until the piece is lifted. The question stays.
5. **Pieces already lying there** when a question appears do not answer it by themselves. Only a change (placing, lifting, swapping) is judged.
6. An unknown tag counts as a wrong piece.

On questions the Next button is hidden. Questions are answered with the readers only, and the tiles themselves are not clickable.

## The clear step

Before each question, the readers must be empty, so a piece left from the previous step cannot answer the next question by accident.

- Each of the three slots shows what lies on its reader: the piece's picture in **red** until it is lifted, or an empty slot.
- A slot **pops** when a piece is placed or lifted.
- There is no Next button. Once all three readers are empty, the lesson moves on after **0.8 s**. Placing a piece again stops that countdown.
- If the readers are **already empty** when the learner presses Next before a clear step, the clear step is skipped completely.

## The three stories

Question 2 has three right answers. Each starts a story of four steps (10–13):

| Choice | `lessonChoice` | Theme of the story |
|---|---|---|
| Battery | 1 | Saving the energy: the battery is charged and stays charged until you need it |
| Light bulb | 2 | Using a little: you turn on the lamp, the house is lit, the battery slowly gets emptier |
| House | 3 | Using a lot: you power the whole house (airco, TV, stove) and the battery is soon empty |

The exact sentences are EEZ labels on the `lesson_branch_N_*` panels, so they are changed in the EEZ project.

- After a story the learner goes back through the clear step to question 2.
- A story that has been played is **hidden** on question 2 and can no longer be picked. Its piece on the answer reader counts as wrong.
- The played stories are remembered only for **this run** of the level. Starting the level again (step 0) resets them.

## Reward

When question 2 comes back with **all three stories played**:

1. After 0.5 s a reward overlay appears over the whole screen: a card that pops in, gold coins drawn with LVGL, and 40 pieces of confetti that fall, flip and drift.
2. It closes after **4 s**, or sooner with a tap.
3. Closing it **completes the level**: the code "clicks" the hidden Complete Level button, and its EEZ flow adds **10 coins** (`RewardCoins`) and unlocks the next level.
4. `users_service` sees the new coins and level in the flow variables and saves them for the learner.

## Progress bar

A bar under the nav bar (x 62, y 84, 900 × 14) shows how far the learner is:

- Steps 0–9: the first **40 %**, evenly spread.
- Each story: another **20 %** (3 × 20 = 60 %).

The bar animates between values. It hides when the learner leaves the lesson, and does not refill from 0 when they come back.

## Timings

| Constant | Value | What |
|---|---|---|
| `NextDelayMs`, `NextFadeMs` | 800 ms, 300 ms | Next fades in 0.8 s after a step appears; it only works once visible |
| `KeepUpMs` | 1400 ms | KEEP UP! popup |
| `AutoStepMs` | 1800 ms | Steps 4 and 5 move on by themselves |
| `ClearedMs` | 800 ms | Empty readers → next step |
| `FlyMs` | 450 ms | Answer tile flying into the "?" |
| `RewardDelayMs` | 500 ms | Before the reward shows |
| `RewardShowMs` | 4000 ms | Reward visible |
| `PieceMs`, `PieceGapMs`, `PieceRise` | 320 ms, 90 ms, 18 px | Step build-up: title, then pictures left to right, then tiles; each fades in while rising |
| `CardFadeMs` | 180 ms | Card fade |

## Changing the lesson

| You want to | Change |
|---|---|
| Texts, layout, number of panels | The EEZ project (see [ui-and-assets.md](ui-and-assets.md)), then copy the generated code |
| Which piece is the right answer | `tiles[]` in `lesson_service.cpp` (`Answer::Right` / `Answer::Wrong`, and the `RfidPiece`) |
| Which reader takes the answer, and what the side readers must hold | `questions[]` (`answer_reader`, `pieces`) |
| Which steps move on by themselves | `AutoRuns[]` |
| The pictures of a step | `include/assets/lesson1_backgrounds.inc` and the files in `sd/assets/lesson1/` (then `uploadfs`) |
| The coin reward | The EEZ flow of the Complete Level button, and `RewardCoins` for the number on the reward card |
| A new tag for a piece | `known_tags[]` in `rfid.cpp` |

> **Careful with step numbers.** `ClearStep`, `SunQuestion`, `CloudClearStep`, `CloudQuestion`, `CloudAnswer` and `LastStoryStep` must match the order of the panels in the EEZ project. If you add or remove a panel in EEZ, update these constants and `step_panels[]`.
