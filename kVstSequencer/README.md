# Description
Remember those typical wobbling and sliding baselines you would create with the Roland TB 303 step sequencer? Remember how easy it was to create rhythms with TR 808/909? Nowadays, instead of using (expensive) real instruments, many people resort to VST synths for their sound creations. Alas, creating pattern just isn't so much fun with your DAW's composer as it used to be with the Roland step sequencers, don't you think?
As a Linux user, I soon found myself searching for (Linux-compatible) step sequencer plugins to trigger my DAW's synths - with very scarce results. So I decided to write my own, which, as I found out, could be easily done with the help of the [JUCE](https://www.juce.com/ "JUCE") framework. If this made you curious, do read on how to build and use kVstSequencer.

## Features at a Glance
- **Hierarchical pattern tree**: Organise patterns into parent/child trees (`Note`, `Controller`, and `Dummy` patterns) so rhythmic variations and controller automation stay tightly locked to a shared groove.
- **TB-303 style Slide, Tied Notes & Accent**: Per-step `SLIDE` produces overlapping legato notes for pitch glides, seamless tied notes on repeated pitches, or full-gate notes before rests; configurable velocity presets emulate accents.
- **MIDI CC sequencing**: Sequence MIDI controller (CC) automation on any MIDI channel (`1–16`) and CC number (`1–127`), complete with a `Trigger` button for auditioning and DAW MIDI-learn.
- **Per-pattern Shuffle (Swing)**: Bipolar swing from `-100%` (pushing offbeats forward) to `+100%` (triplet swing) at selectable `1/16` or `1/8` rates with sample-accurate MIDI timing, either independently per pattern or inherited from its parent.
- **Live Mode & 60 Pattern Banks**: Store up to 60 complete pattern trees across 5 octaves (`C-2`–`B+2`, MIDI `0–59`) via an interactive scrollable piano-roll selector, and switch between them live via incoming MIDI notes, with incoming note velocity scaling the output velocity in real time.
- **Flexible resolution & length**: Up to `512` bars per pattern and power-of-two step resolutions up to `16384` steps/bar (Note) or `131072` steps/bar (Controller/Dummy), with a scrollable step grid, beat shading, and a colour-highlighted playback step column.
- **Batch transposition & smart randomisation**: Transpose all note values in a pattern up or down by octaves (`-1 Oct` / `+1 Oct`) or semitones (`-1 Semi` / `+1 Semi`) in one click, and randomise the current bar with a configurable step density (`0–100%`) slider and octave range while respecting per-step locks, slide locks, and parent/child constraints.
- **Pattern shifting & persistence**: Rotate patterns (and all child patterns proportionally) left or right, export/import pattern trees as `.ksq` files, and automatically save/restore the entire state (including all 60 banks and Live Mode) with your DAW project.

# How to build
kVstSequencer is a self-contained **cross-platform** plugin for **Linux (VST3)**, **Windows (VST3)**, and **macOS (VST3 & AU)** built with [JUCE](https://juce.com/ "JUCE") and CMake (no legacy Steinberg VST2 SDK, no GLib, and no external `libkohaerenzstiftung` required). By default, CMake automatically fetches upstream JUCE 8.0.12 so that image codecs (`libjpeg`/`libpng`) and the VST3 SDK are built in—ensuring compatibility across native DAWs and sandboxed Flatpak DAWs (such as the Bitwig Studio Flatpak).

## Linux (Ubuntu / Debian)
Install the required system libraries:
~~~~
sudo apt-get install git cmake build-essential pkg-config libasound2-dev libfreetype-dev libfontconfig-dev libgl-dev libgtk-3-dev libx11-dev libxext-dev libxinerama-dev libxrandr-dev libxcursor-dev libxcomposite-dev
~~~~

Configure and build:
~~~~
cd kVstSequencer
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
~~~~

Built plugin:
~~~~
build/kVstSequencer_artefacts/Release/VST3/kVstSequencer.vst3
~~~~

Copy `kVstSequencer.vst3` into `~/.vst3/` (or your DAW's VST3 folder). Make sure to add the **parent directory** containing `kVstSequencer.vst3` as a plug-in location in your DAW—not the `kVstSequencer.vst3` bundle folder itself.

## Windows (Visual Studio 2022 / MSVC)
Prerequisites: **Visual Studio 2022** (with *Desktop development with C++*), **CMake**, and **Git**.

~~~~
cd kVstSequencer
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel
~~~~

Built plugin:
~~~~
build\kVstSequencer_artefacts\Release\VST3\kVstSequencer.vst3
~~~~

Copy `kVstSequencer.vst3` into `C:\Program Files\Common Files\VST3\` (or your DAW's VST3 folder).

## macOS (Apple Silicon & Intel)
Prerequisites: **Xcode Command Line Tools** (`xcode-select --install`), **CMake**, and **Git**.

~~~~
cd kVstSequencer
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
~~~~

To build a Universal Binary (`arm64` + `x86_64`), add `-DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"` to the configure step.

Built plugins:
~~~~
build/kVstSequencer_artefacts/Release/VST3/kVstSequencer.vst3
build/kVstSequencer_artefacts/Release/AU/kVstSequencer.component
~~~~

Copy them to `~/Library/Audio/Plug-Ins/VST3/` and `~/Library/Audio/Plug-Ins/Components/` (or pass `-DKVST_COPY_PLUGIN_AFTER_BUILD=ON` to CMake to copy automatically).

## Optional CMake variables
- `-DJUCE_PATH=/path/to/JUCE`: Use an existing local JUCE checkout instead of fetching JUCE automatically.
- `-DKVST_FORMATS="VST3"` (or `"VST3;AU"` on macOS): Override which plugin formats to build.
- `-DKVST_COPY_PLUGIN_AFTER_BUILD=ON`: Automatically copy built plugins into your user plug-in directory after building.
- `-DUSE_SYSTEM_JUCE=ON`: (Linux) Use the system `juce-modules-source` + `libvst3sdk-dev` packages instead of upstream JUCE *(note: Debian/Ubuntu's `juce-modules-source` dynamically links `libjpeg.so.8`, which is missing inside Flatpak DAWs)*.

## Troubleshooting (Linux / Bitwig / Flatpak)
- **Plugin not appearing after a rebuild**: If a previous scan failed, Bitwig caches the failure and skips the plugin on normal rescans. Either go to **Settings → Plug-ins → Show plug-in errors** and click **Re-scan** for `kVstSequencer.vst3`, or close Bitwig, delete the cached metadata, and restart:
  ~~~~
  rm ~/.BitwigStudio/cache/vst3-metadata-* ~/.BitwigStudio/cache/vst-metadata-*
  ~~~~
- **Flatpak compatibility**: On Linux, the default CMake build uses upstream JUCE (bundling `libjpeg`/`libpng` statically rather than linking distro `libjpeg.so.8`) and wraps `atan2f`/`sqrtf` via `Source/glibc_compat.c` so the binary avoids `GLIBC_2.43`-only math symbols and loads cleanly inside Flatpak sandboxes (such as the Bitwig Studio Flatpak).
- **Bitwig not auto-detecting plugin changes (`Could not create inotify watcher`)**: If your Linux system hits the default `inotify` instance limit (`128`), raise it temporarily or via `/etc/sysctl.d/`:
  ~~~~
  sudo sysctl -w fs.inotify.max_user_instances=1024
  ~~~~

# How to use
## Creating a TB 303 style baseline

I have tested kVstSequencer under Linux with Bitwig and will show you briefly how this is done. Please note that some of the features I describe here are NOT possible in Bitwig 1.x, but Bitwig 2.x (or newer) can be downloaded and run for free in demo mode to try for yourself!
First you have to tell Bitwig where it can find the step sequencer plugin (unless you copied `kVstSequencer.vst3` into `~/.vst3/`), so on the right side of the screen, make the "Files Browser" appear, next right-click on "Library Locations" and then on "Add Plug-in Location" and select the correct path (e.g. `~/github/kohaerenzstifter/c/kVstSequencer/build/kVstSequencer_artefacts/Release/VST3`):

![1](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/1.jpg)

Next, select an instrument track as you see fit and within the Device Panel click on "+". In the device selection dialog that comes up, just enter "kVst" in the search bar at the top and then select "kVstSequencer" at the right:

![2](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/2.jpg)

We're not yet done setting up, so in case the step sequencer UI immediately opens up, just close it again for now:

![3](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/3.jpg)

Next we have to set up a separate instrument track to accomodate the synth to be played by the sequencer. The quickest way to do this is by clicking straight on the "+" below the last track and directly selecting the desired synth (Polysynth):

![4](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/4.jpg)

Polysynth still needs some fine-tuning, so let's first set Filter Cutoff and Resonance to around 50 percent:

![5](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/5.jpg)

Next, on the very right, enable all three of "MONO", "ST" and "FP to be able to emulate the TB-303s Slide (or Glide?) feature:

![6](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/6.jpg)

Also, set Glide intensity to around 50 percent:

![7](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/7.jpg)

In order to emulate the Accent feature, click on one of the three stacked "+" symbols at the left and insert a so-called "Expressions" modulator:

![8](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/8.jpg)

Next, click on the velocity expression (Vel) and let it control Filter Cutoff and Output Volume:

![9](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/9.jpg)



--------------------------------------------------------------------------------------------------
Note velocity will now influence the filter cutoff and volume of your synth. This is important, because by playing notes with different velocity, the step sequencer will emulate the TB 303's accent feature.
By enabling legato, we enabled the slide feature, which the step sequencer emulates by playing two notes consecutively and releasing the first *just after* the second is pressed.

We still need to hook up a so-called Note Receiver to make sure the notes played by our sequencer are received by our synth. Click on the + symbol right in front of the synth:

![10](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/10.jpg)

Next select a Note Receiver device:

![11](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/11.jpg)

Configure your Note Receiver's source to be the track in which the step sequencer is loaded:

![12](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/12.jpg)

Now change to the step sequencer's track and open the plugin GUI:

![13](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/13.jpg)

When you add kVstSequencer to your DAW's project, you find yourself at the root level. What do I mean by that? Well, a kVstSequencer pattern can be made up of several hierarchically dependent patterns. All that will make sense to you very soon. For now and for simplicity's sake, suffice it to say that you first need to add a child to the root pattern by clicking on "Children ...":

![14](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/14.jpg)

Now click on "Add" to set up a new child pattern:

![15](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/15.jpg)

As we are going to create a baseline pattern, we need to select "NOTE" for the pattern type. Let's call it "baseline" and assign MIDI channel 1:

![16](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/16.jpg)

Now enter your newly created pattern:

![17](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/17.jpg)

To demonstrate how a pattern's configuration can be changed even during playback, let's now start the playback in Bitwig:

![18](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/18.jpg)

Now let's create two note velocities, one for normal play and one for accentuated play, by clicking on velocities:

![19](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/19.jpg)

Now add two velocites by clicking on "Add". For normal play, let's assign a velocity value of 80, and for accentuated play, let it be 127:

![20](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/20.jpg)

Next, click on "Values" and create two randomly chosen notes eligible for playback:

![21](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/21.jpg)

Your pattern is currently one bar long with one step per bar. Clicking several times on that step lets you step through the various combinations of notes and velocities:

![22](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/22.jpg)

As you probably know, the TB 303 has 16 steps per bar, so let's change that by clicking on "Steps per Bar" and select 16. The step value assigned to your single step will now be copied to all 16 steps of your bar:

![23](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/23.jpg)

Of course, this sounds boring, so let's just create a random pattern by clicking on "Randomise":

![24](https://github.com/kohaerenzstifter/c/blob/master/kVstSequencer/24.jpg)

## Sequencing MIDI Controllers (CC Automation)
In addition to notes, kVstSequencer can drive any MIDI CC parameter (such as filter cutoff, resonance, decay, or pan) in sync with your note patterns:

1. Navigate to `<TOP>` (or to an existing pattern if you want the CC automation to only fire on active steps of that parent pattern) and click **`Children ...`** → **`Add`**.
2. Select **`CONTROLLER`** as the pattern type, give it a descriptive name (e.g. `cutoff`), choose the target **channel** (`1–16`), and pick the MIDI **controller** number (`1–127`). Click **`OK`**, then **`Enter`** the new pattern.
3. Click **`Values ...`** → **`Add`** to define the CC values you want to step through:
   - Enter an optional **name** (defaults to the numeric value if left blank).
   - Set **controller value** (`0–127`) using `-`/`+`, by clicking the number to type it directly, or by clicking **`Random`**.
   - Click **`Trigger`** to immediately send that MIDI CC message to your DAW/synth. This is handy both for previewing the sound and for using your DAW's MIDI Learn feature to map the CC number to a synth knob.
   - Click **`OK`** to save the value.
4. Set the desired **`Bars ...`** and **`Steps per Bar ...`**, then click individual steps to cycle through your defined CC values (or click **`Randomise!`**). Each active step's blue shading reflects its numeric CC value.

## Using Slide, Tied Notes, and Accent
For **`NOTE`** patterns, every active step (except the very last step of the pattern) provides a **`SLIDE`** button and a slide **`LOCK`** button underneath it:

- **Glide / Legato (different next pitch)**: When `SLIDE` is active (`!SLIDE`) and the following step plays a different note, kVstSequencer sends the new Note-On slightly before the previous Note-Off. On a monophonic/legato synth with glide enabled, this triggers a TB-303 style pitch slide.
- **Tied / Sustained Notes (same next pitch)**: When `SLIDE` is active and the following step has the exact same note, sharp state, and octave, both steps are merged into a single continuous note without re-triggering the synth's envelope. You can chain multiple slides across consecutive identical steps to hold a note for as long as you like.
- **Full-Gate Note (rest on next step)**: Normal (non-slide) notes end slightly before the next step (7/8 of a step duration). Turning on `SLIDE` before an empty step extends the note to the full step length.
- **Accent**: Define two (or more) presets under **`Velocities ...`** (e.g. `80` for normal and `127` for accent) and map velocity to filter cutoff and volume in your synth. Active step buttons are shaded according to their assigned velocity so accents stand out visually.

## Hierarchical Patterns & Dummy Patterns
All this was just a little teaser to help you get started. I'm sure your imagination reaches far enough to envision how to also set up a TR 808/909 style drum machine and stuff like this.
Let's now delve a little bit into theory.
In kVstSequencer, patterns are hierarchically organised, with the root pattern (`<TOP>`) at the very top. The root pattern is where you stand before setting up any pattern on your own. That's why you have to click on "Children" when adding a new pattern: You're adding a child pattern to the root pattern.

When setting up a new pattern, you can choose between three pattern types: **Note**, **Controller**, and **Dummy**. Note patterns play MIDI notes, Controller patterns send MIDI CC messages, and Dummy patterns send no MIDI output of their own—instead, they act as structural rhythmic masks for their children.

The parent→child relationship mandates that a step in a child pattern may only be set if the corresponding step in the parent pattern is also set. But what is the corresponding parent step for a child step?
- Imagine a parent pattern with 1 bar and 4 steps per bar, and a child pattern also with 1 bar and 4 steps per bar. Step 1 in the parent corresponds to step 1 in the child, step 2 to step 2, and so on.
- Now imagine the parent still has 1 bar and 4 steps per bar, while the child has 2 bars and 4 steps per bar. Step 1 in the parent corresponds to steps 1 and 5 in the child, step 2 to steps 2 and 6, etc.
- Finally, imagine the parent has 1 bar and 4 steps per bar, while the child has 2 bars and 8 steps per bar. Step 1 in the parent corresponds to steps 1, 2, 9, and 10 in the child, step 2 to steps 3, 4, 11, and 12, and so on.

The number of steps per bar in a child pattern is always guaranteed to be a power-of-two multiple of its parent's steps per bar, and the number of bars is always a multiple of its parent's bars. Because of this, you cannot change **`Bars ...`** or **`Steps per Bar ...`** on a pattern while it has children, nor can you delete a pattern while it still has children.

And by the way: the root pattern (`<TOP>`) is simply a `Dummy` pattern with 1 bar and 1 step per bar, where that single step is always set.

### Practical Example: Using a Dummy Pattern as a Shared Groove
1. Under `<TOP>`, add a **`DUMMY`** pattern called `groove` with `1` bar and `16` steps per bar, and activate the steps where you want musical activity (e.g. a syncopated rhythm).
2. Inside `groove`, click **`Children ...`** → **`Add`** to create a **`NOTE`** pattern (`bass`) and a **`CONTROLLER`** pattern (`filter`).
3. Now when you click **`Randomise!`** in `bass` or `filter`, notes and filter movements will only ever land on the steps enabled in `groove`—inactive parent steps are automatically locked out.
4. You can also set a **Shuffle** value on `groove` and enable **`Shuffle with parent`** on `bass` and `filter`, or use **`<< SHIFT`** / **`SHIFT >>`** on `groove` to shift the entire group of patterns together.
5. If you ever want to detach a child pattern from its parent's step restrictions, open that child pattern and click **`Promote`** to move it directly under `<TOP>`.

## Shuffle (Swing) & Parent Inheritance
kVstSequencer supports sample-accurate, bipolar per-pattern shuffle (swing) from **`-100%`** to **`+100%`** at either **`1/16`** or **`1/8`** swing rate:

- **Positive (`+1%` to `+100%`)** delays offbeats toward triplet timing (`66.7% / 33.3%` at `+100%`); **negative (`-1%` to `-100%`)** pulls offbeats forward (`33.3% / 66.7%` at `-100%`); **`0%`** is straight. Both halves of each swing cycle (including slides and note-offs) scale proportionally.
- **Swing Rate (`1/16` / `1/8`)**: Click the **`1/16`** / **`1/8`** toggle button to switch between classic 16th-note swing (`1/16`, default) and 8th-note swing (`1/8`).
- **Adjusting Shuffle**: Drag the horizontal Shuffle slider (`-100%` to `+100%`), or double-click it to type a percentage directly.
- **Inheriting Shuffle from a Parent**: On any non-root pattern, click **`Parent: OFF`** (changes to **`Parent: ON`**) to link its shuffle amount and swing rate to its parent pattern (recursively up the tree). While linked, the slider and rate button display the inherited settings and are disabled. Click **`Parent: ON`** again to unlink—the inherited values are copied into the pattern as your starting point.

## Live Mode & Pattern Banks (MIDI Triggering)
Once you have built one or more full pattern arrangements, you can store up to **60** complete pattern trees in banks across **5 octaves (`C-2` to `B+2`, MIDI notes `0–59`)** and trigger them live from a MIDI keyboard or DAW MIDI clip:

1. **Assign a pattern tree to a bank**:
   - Return to the root level by clicking **`Top!`**. At `<TOP>`, the top-left buttons change to **`Go Live!`** and **`Assign ...`**.
   - Click **`Assign ...`** to open the scrollable **5-octave Piano-Roll** dialog (`C-2` at the bottom up to `B+2` at the top, centred around `C0`).
   - Click any piano key to clone your current `<TOP>` pattern tree (including all children, values, velocities, and shuffle settings) into that bank (or replace an existing assignment). Occupied keys show an indicator dot and the pattern's name.
   - Repeat as needed for other variations (e.g. intro on `C0`, main groove on `C#0`, fill on `D0`).
2. **Enter Live Mode**:
   - At `<TOP>`, click **`Go Live!`** (enabled once at least one bank is occupied).
   - Editing buttons are disabled while in Live Mode, and the second button becomes **`Go Unlive and Edit ...`**.
3. **Trigger banks via MIDI**:
   - Route MIDI notes `C-2`–`B+2` (MIDI notes `0–59`) into the kVstSequencer track while the DAW transport is playing.
   - Pressing and holding a note activates the corresponding bank immediately (sending All Notes Off whenever the active bank changes).
   - **Note stack**: Up to 20 simultaneously held trigger notes are tracked—the most recently pressed note plays, releasing it reverts to the previously held note's bank, and releasing all notes stops output.
   - **Live Velocity Scaling**: The velocity of the incoming trigger Note-On scales the output velocity of all Note patterns in real time (`outputVelocity = (triggerVelocity * stepVelocity) / 127`).
4. **Return to Edit Mode**:
   - Click **`Go Unlive and Edit ...`** and click any occupied piano key in the bank piano roll. That bank is cloned back into the active editor as `<TOP>` (and global velocity scaling resets to `127`).

## Saving, Loading & Project Persistence
- **`.ksq` Pattern Files**:
  - Click **`Store ...`** to save the currently open pattern and its entire child subtree to a `.ksq` file (the `.ksq` extension is appended automatically).
  - Click **`Load ...`** to load a `.ksq` file into `<TOP>`. If the saved file was exported from `<TOP>` (a 1-step active dummy root), its children are merged directly into the current `<TOP>` pattern rather than creating an extra dummy layer.
- **DAW Project State**:
  - Saving your DAW project automatically persists your active pattern tree, Live Mode state, and all 60 pattern banks.

# UI & Controls Reference

## Status Header Bar
Displays the active pattern path from `<TOP>`, a colour-coded type badge (**`NOTE`**, **`CC`**, **`DUMMY`**, **`ROOT`**, or **`LIVE MODE`**), MIDI channel (and CC number for Controller patterns), current bar / total bars, steps per bar, and active swing percentage & rate.

## Top Control Row
- **`Parent!`** *(or **`Go Live!`** at `<TOP>`)*: Moves one level up to the parent pattern. At `<TOP>`, switches into Live Mode (enabled when at least one bank is populated).
- **`Top!`** *(or **`Assign ...`** at `<TOP>`, or **`Go Unlive and Edit ...`** in Live Mode)*: Jumps straight to `<TOP>`. At `<TOP>`, opens the 60-bank piano-roll assignment dialog. In Live Mode, opens the piano-roll dialog to pick an occupied bank to edit.
- **`Promote`**: Moves the current pattern directly under `<TOP>`, removing any step restrictions imposed by its previous parent. Disabled if the pattern is already a direct child of `<TOP>`.
- **`Load ...` / `Store ...`**: Load or save pattern trees as `.ksq` files via asynchronous file dialogs.
- **`Bars ...`**: Sets the number of bars (`1` to `512`, in multiples of the parent's bar count). Disabled while the pattern has children. Increasing bars repeats existing bars into the new ones.
- **`Steps per Bar ...`**: Sets the step resolution (power-of-two multiples of the parent's steps per bar, up to `16384` for Note patterns and `131072` for Controller/Dummy patterns). Disabled while the pattern has children. Increasing resolution expands existing steps across the new subdivisions; decreasing downsamples them.
- **`Parent: ON/OFF`**, **`1/16` / `1/8`**, & **Shuffle `-100%`–`+100%` Slider**: Toggles shuffle inheritance from the parent pattern, selects `1/16` or `1/8` swing rate, and adjusts this pattern's bipolar swing percentage.

## Second Control Row
- **`Children ...`**: Opens the scrollable child pattern list (`Enter`, `Delete` when childless, `+ Add`).
- **`Siblings ...`**: Opens the scrollable sibling pattern list (other children of the current pattern's parent) to quickly switch between parallel tracks or add/delete siblings.
- **`Previous` / `Next`**: Navigates between bars in multi-bar patterns.
- **`Values ...`**: Opens the scrollable values dialog for `Note` or `Controller` patterns (`Edit`, `Delete`, `+ Add`). Values currently assigned to any step have their `Delete` button disabled; editing a value updates all steps using it immediately.
  - **Batch Transposition** *(Note patterns only)*: Use **`-1 Oct`**, **`-1 Semi`**, **`+1 Semi`**, and **`+1 Oct`** at the bottom of the Note Values dialog to transpose all defined note values together across the entire pattern (standard auto-generated note names update automatically while custom names are preserved).
  - **Note Value Setup**: Configure an optional **name** (auto-named e.g. `c# 2` if blank), pitch (**`c`–`b`** and **`sharp`** where applicable), and **octave** (`-2` to `8`, where `c 0` = MIDI note `24`; resulting MIDI pitches are clamped to `0–127`). Use **`Don't Randomise`** to keep the note name fixed while randomising only the octave, adjust **`Octave Random Range`** (`1`–`11`, default `3`; `1` disables octave randomisation), and click **`Random`** to roll a random note within those bounds.
  - **Controller Value Setup**: Configure an optional **name**, **controller value** (`0–127`), click **`Trigger`** to send the CC immediately, or click **`Random`** to pick a random value `0–127`.
- **`Velocities ...`** *(Note patterns only)*: Opens the scrollable velocity presets dialog (`0–127`, custom name, `Random`, `Edit`, `Delete` when unused). Editing a velocity updates all steps using it immediately.
- **`Randomise!` & Probability `0–100%` Slider**: Randomises the **currently displayed bar** using the horizontal probability slider (`0–100%`, default `50%`) for how likely each unlocked step is to be active. Respects step locks, slide locks, parent restrictions, and child requirements. Unlocked active note steps (except the last step) have a 50% chance of receiving `SLIDE`.

## Step Grid
When a pattern has more than 16 steps per bar, the step grid becomes horizontally scrollable. Each step column contains (from top to bottom):
1. **Step number header & playhead indicator**: Shaded according to rhythmic subdivision (bar/beat/sub-beat boundaries) with a status LED. During playback, the active step column, header, and step pad light up in orange (following the pattern's active shuffle timing).
2. **`lock` / `LOCK`**: Manually locks or unlocks a step so clicking it or pressing `Randomise!` cannot change it. The button is disabled when a step is locked by hierarchy rules (inactive parent step, or required by an active child step when fewer than 2 value/velocity choices exist).
3. **Step pad button**: Click to cycle through the pattern's values (and value × velocity combinations for Note patterns) plus off/unset. Active steps are colour-coded by type (cyan for Note, purple for Controller, emerald for Dummy) with a bottom meter bar reflecting velocity or CC value.
4. **`slide` / `SLIDE`** *(Note patterns only)*: Toggles slide/tie/full-gate on the step (disabled on unset steps, slide-locked steps, and the final step of the pattern).
5. **Slide `lock` / `LOCK`** *(Note patterns only)*: Locks only the step's slide state (also respected by `Randomise!`).

## Bottom Control Row
- **`<< SHIFT` / `SHIFT >>`**: Rotates all steps in the current pattern one step to the left or right (wrapping around) and proportionally shifts all child patterns along with it. Disabled if the pattern has fewer than 2 steps or if any step is locked by its parent.

# Known Limitations
- **Separate plugin process per instance**: kVstSequencer stores its pattern state in process-global variables, so multiple instances must **not** share the same plugin host process. If you use more than one instance of kVstSequencer in a project, configure your DAW to host each plugin instance in its own separate process (for example, in Bitwig Studio enable *Individually* plug-in hosting mode in *Settings → Plug-ins*).

