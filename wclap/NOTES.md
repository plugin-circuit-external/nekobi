# Nekobi

A WCLAP port of [DISTRHO Nekobi](https://github.com/DISTRHO/Nekobi) by Filipe Coelho, which is made from
[nekobee](https://github.com/gordonjcp/nekobee) by Sean Bolton and others (GPL-2.0-or-later). It is not an official build. The
original has no tags. This is commit 276f0c4 of 2026, version 1.1.0 as in its `getVersion()`.

Artwork by nieee, as the about picture says. The cat is from oneko by Masayuki Koba, which is in the public domain.

Build: `git submodule update --init dpf`, in `dpf` the same for `dgl/src/pugl-upstream`, then `scripts/build-port.sh ../nekobi` in
`circuit-forge`.

## What works

Tried by script in the kit's test page, in Chromium, WebKit and Firefox: the seven knobs by dragging, one with Ctrl (fine), by wheel and by
Shift and click (default), the waveform switch, the about picture, the cat (also hidden and after reopening), notes, saving and loading the
state with the editor open and after reopening. With the audio stopped by the host while a note is held: dragging a knob, loading,
reopening the editor, releasing the note.

The same drags give the same values as in the original's editor, run natively on a Mac at 100 % scaling. At 100 % the pictures differ from the ones the
original draws there by at most 2 of 255. At 200 % only fine shades differ.

`module.wasm` was compared with the original, built natively without `-ffast-math` and with the same maths library: eleven scenes of 30 s
at 44.1, 48 and 96 kHz (both waveforms, extreme settings, all keys, accents, overlapping notes, automation of every parameter, sustain and
the other controllers) are identical to the bit. The original's own Makefile uses `-ffast-math`. That build drifts away from it, up to -13 dB
at full resonance.

## What doesn't

- The about picture opens inside the editor, its two paragraphs side by side: a web page has no second window. A click or Escape closes it.

As in the original's CLAP:

- The parameters don't follow MIDI controllers. (The original suggests some to LV2 and VST3 hosts.) Pitch bend does nothing.
- One voice. Velocity only switches the accent, above 90.

Not tested: the page in a native host, touch.

## What was changed

- `DistrhoPluginNekobi`: `sampleRateChanged()`. The original takes the sample rate only when it is made. CLAP hosts tell it later, so the
  original's first instance there plays about 1.5 semitones too high at 48 kHz.
- `DistrhoUINekobi.hpp`: `NEKOBI_ABOUT_OVERLAY` puts `wclap/AboutOverlay.hpp` in the place of the about window.
- A drag turns the knobs as far at 200 % scaling as at 100 %. In the original they need twice the distance there, because DPF divides the mouse
  position by the scale factor twice (changed in the kit's copy of DPF).

New are this folder, the workflow, and a line in the README. The original's workflow is gone.
