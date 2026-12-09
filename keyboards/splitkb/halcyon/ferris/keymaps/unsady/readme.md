# unsady's Halcyon Ferris keymap

QWERTY on 34 keys for macOS, without a Halcyon module.

## Build and flash

```sh
qmk config user.qmk_home=/path/to/qmk_firmware   # upstream qmk/qmk_firmware
qmk config user.overlay_dir=/path/to/qmk_userspace
qmk userspace-compile                            # targets come from qmk.json
```

Double-tap reset on a half and copy `splitkb_halcyon_ferris_rev1_unsady.uf2` to the `RPI-RP2` drive.

## Backspace

The left outer thumb is a plain Backspace: it fires on press and repeats while held. Shift then Backspace deletes a word (one-shot Shift works), and so does `_NAV` + `,`.

The left inner thumb switches the input language on tap and is `_NAV` on hold.

## Layers

| Layer       | How to reach                     | Contents                                                         |
| ----------- | -------------------------------- | ---------------------------------------------------------------- |
| `_QWERTY`   | base                             | Letters; thumbs: Backspace, Language/NAV, Space/SYM, one-shot Shift |
| `_NAV`      | hold left inner thumb            | Vim arrows, one-shot mods, Cmd+Z/X/C/V, Tab/Esc/Enter, Caps Word, Alt+Backspace (`,`) |
| `_SYM`      | hold Space, or D+F / J+K / J+L   | Brackets and symbols                                              |
| `_NUM`      | NAV + right inner thumb          | Digits on the home row: `7 5 3 1 9 · 8 0 2 4 6`                   |
| `_WIN`      | NAV + right outer thumb, or H+J  | Cmd held: app/window switching                                    |
| `_LEADER`   | X+C, keys glow orange            | One-shot actions: Raycast, voice, save, build, tabs, one digit    |
| `_TABS`     | Leader, then T; keys glow purple | Cmd+digit browser tabs, new/close tab                             |
| `_ADJUST`   | Z+P                              | RGB and mouse keys                                                |
| `_GAME`     | Q+/                              | Plain keys, no combos; Esc thumb gives digits                     |

## Lighting

On layers that stay on after their key is released (`_LEADER`, `_TABS`, `_ADJUST`, `_GAME`) the keys that return to `_QWERTY` glow red. `_LEADER` and `_TABS` also tint the board orange and purple and darken keys that do nothing there.

## Combos

| Keys       | Output                      |
| ---------- | --------------------------- |
| Q+W        | Esc                         |
| D+F        | Esc on tap, `_SYM` on hold  |
| J+K        | Tab on tap, `_SYM` on hold  |
| J+L        | `'` on tap, `_SYM` on hold  |
| D+K        | Switch input language       |
| X+C        | Leader                      |
| U+O        | `=>`                        |
| Y+P        | RGB toggle                  |
| NAV + key  | Digit at that key on `_NUM` |

## Key log

The firmware prints every key event to the QMK console. To collect and review it:

```sh
tools/keylog/record.sh             # keep running; writes ~/.local/share/ferris-keylog/YYYY-MM-DD.log
tools/keylog/analyze.py            # layer use, deletions, digit entry, combos, same-finger bigrams
```
