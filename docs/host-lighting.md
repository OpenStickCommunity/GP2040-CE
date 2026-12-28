# Host Lighting Protocol

Host Lighting lets software on a connected PC drive a GP2040-CE board's RGB
LEDs and reactive LEDs in real time over USB, alongside the normal controller
function. Its wire protocol is the Host Lighting Protocol (HLP). A host
application can show game state, per-button effects or ambient scenes on the
board's lights. It can also read the board's configuration, change its settings
and input mode, and reboot it. The on-board animations return when the host
stops.

## Overview

- The Host Lighting add-on is disabled by default. Host Lighting is one of the
  board's optional USB functions, with the lighting report and the keyboard
  interface. While every USB function is disabled, every input mode presents
  USB descriptors byte-identical to stock firmware.
- XInput, Keyboard, Generic HID and SInput modes carry it. Console modes never
  do. In XInput mode a console sees a stock controller unless a USB function's
  XInput setting is Always On.
- The lighting report, its own add-on and off by default, gives software that
  drives lights through standard HID output values a red, green and blue
  value for each light. Each reactive LED has a level.
- A host can also light the reactive LEDs, the single-colour LEDs of the
  Reactive LED add-on. A reactive LED that no host lights reacts to its button
  as usual.
- The board's own animations return when the host releases control or
  disconnects. When the host stops or crashes they return within a timeout, 2 s
  by default.
- The board describes its LED layout, controls, keyboard mapping, profiles,
  animations and input modes from its live configuration, user remaps included.
  Host software needs no per-board configuration and no update when a new board
  is released.
- A host can also switch the input profile, animation, animation speed and
  brightness as the board's hotkeys do, and change the input mode. It can
  reboot the board, into the web configurator or its UF2 bootloader. It can
  set the codes the Keyboard input mode and the keyboard interface send when
  the user allows it.

Users need only this section, How it works, Supported modes and Lighting
report. Host developers continue with Discovery and Typical host flow, and use
the Protocol reference as needed.

## How it works

The add-on is disabled by default, like all GP2040-CE add-ons. Enable it in the
web configurator, under
`Configuration > Add-Ons Configuration > Host Lighting Configuration`. Board
makers can ship it enabled by defining `HOST_LIGHTING_ENABLED 1` in a board
config.

When enabled, supported input modes expose one extra vendor-defined HID
interface next to the regular controller interface. Hosts exchange fixed
64-byte reports on it.

- Lighting commands write into a **staged frame** on the board. A `COMMIT`
  publishes it to the LED render loop in one step, so a frame sent in several
  reports never tears.
- The render loop shows the host frame while the host keeps it fresh. The
  board's own animations resume when the host releases control, or when it
  sends no frame or keepalive for a configurable timeout (default 2 s). A
  crashed or disconnected host cannot leave the lights stuck.
- **Whole-frame** takeover replaces all RGB lighting. **Overlay** takeover
  replaces only the pixels the host has staged, and the running animations show
  on the rest.
- A reactive LED shows the host's level only while the host stages it, in
  either takeover. Those it does not stage react to their buttons, or show the
  lighting report's level when it sets one. All of them do so again when the
  host stops.
- `HELLO` and the capability pages report the LED map, colour order, board
  identity and current state from the board's live configuration, user remaps
  included. A host can subscribe to be told when they change.

Host software can read the codes the Keyboard input mode and the keyboard
interface send at any time. It can change them only while
`Allow Host Lighting apps to change the keyboard mapping`, in the web
configurator's Host Lighting section, is on. The setting is off by default. A
change applies only to the input profile active when it is made, and the other
profiles keep their codes. Board makers can ship it on by defining
`HOST_LIGHTING_ALLOW_KEYBOARD_MAPPING_CHANGES 1` in a board config.

## Supported modes

| Input mode | Lighting interface |
|---|---|
| XInput | Yes, see below |
| Keyboard | Yes |
| Generic HID | Yes |
| SInput | Yes |
| PS3/PS4/PS5, Switch, Xbox, other console modes | Never |

In XInput mode the `XInput Lighting` setting, in the web configurator's Host
Lighting section, decides when the board presents the lighting interface.

- **Auto** (default): The board boots with its stock identity, the one a
  console sees. A console starts authentication at once and the board stays
  stock. A PC sends no console authentication, so after ~4 seconds the board
  re-enumerates as a composite device, with the lighting interface beside the
  controller interface. The operating system's own Xbox 360 driver binds the
  controller interface, on Windows through MS OS descriptors and on Linux
  through the kernel's xpad vendor match. In this mode the lighting device
  appears a few seconds after plug-in. A bus reset that follows a suspend, as
  when a USB switch moves the board or some PCs resume from sleep, returns the
  board to its stock identity, and it detects the host again.
- **Always On**: The board presents the composite identity from boot. It works
  only on a PC while this is set.
- **Off**: XInput mode has no lighting interface. The board presents the stock
  XInput identity unless another USB function's XInput setting is Always On,
  or Auto on a PC.

Every USB function has an XInput setting, and they all take part in the same
choice. The lighting report's is its own XInput Lighting. The keyboard
interface's is XInput Keyboard, on the web configurator's Settings page. Each
setting counts only while its function is enabled. The board presents the
composite from boot when any setting is Always On. Otherwise it detects the
host as in Auto when any setting is Auto. The composite carries each interface
with a setting other than Off, in this order: the keyboard interface, the
lighting report, the lighting interface.

The composite presents its own USB identity, chosen so that Windows queries the
MS OS descriptors that bind its Xbox 360 driver. A user VID and PID override
replaces that identity. Windows caches the result of the query for each
VID:PID. A VID and PID the PC has already seen on a device without those
descriptors can leave the controller interface unbound on that PC.

The lighting interface is HID class and enumerates regardless, so Host Lighting
works under an overridden VID and PID. If the controller side fails after an
override in this mode, choose a VID and PID that PC has not seen before.

## Lighting report

The lighting report is a second lighting interface, for software that drives
lights through standard HID output values. It does not use the Host Lighting
Protocol and does not need the Host Lighting add-on. Enable the
`Lighting Report` add-on in the web configurator. It is off by default.
Keyboard, Generic HID and SInput modes then carry it. In XInput mode its
`XInput Lighting` setting works as Host Lighting's does, with Auto the
default. Board makers can ship it on by defining `LIGHTING_REPORT_ENABLED 1`
in a board config.

- Its top-level collection is usage page `0x01`, usage `0x00` (Generic
  Desktop, Undefined).
- Each light has a red, green and blue output value, 0-255, in the light order
  of page 12. An output report carries 21 lights, report ID 1 from the first
  light. Report 1 also carries one constant input byte.
- A string descriptor names each value by its light and channel, such as
  `B1 R` or `Case 2 B`. A light takes its control's button, numbered when
  several controls share the button. A control's later lights are `Light n`,
  and other lights `Turbo`, `Player n`, `Case n` or `Light n`. Lights past the
  79th have no names.
- Each reactive LED has one output value, its level, 0-255, in the order of
  page 14. They have an output report of their own. Its report ID follows the
  last one for the lights, or is 1 on a board with no lights. Level 0 is off
  and 255 is the Reactive LED add-on's full brightness.
- A reactive LED's level is named by its button, such as `B1 LED`, numbered
  when several reactive LEDs follow the button. One with no named button is
  `LED #n`, its number in the web configurator. String descriptors hold 239
  names, and the lights take theirs first.
- The board shows the values from the first report until USB suspends, unmounts
  or resets. The animations show until the next report, and lights it does not
  set are off. The reactive LEDs react to their buttons until their own report
  arrives.
- The board's brightness applies to the lights and not to the reactive LEDs. A
  Host Lighting takeover shows over the values. A reactive LED the takeover
  does not stage keeps its level from the report.

## Discovery

Do not match VID:PID. It varies by input mode and user override. Enumerate HID
devices and match the top-level collection:

- Usage page `0xFF47`, usage `0x0001`. The usage is the protocol major version
  (Compatibility and versioning).
- One 64-byte input report and one 64-byte output report, with no report IDs.
  Windows buffers are 65 bytes with a leading `0x00` report-ID byte.

Then send `HELLO`. Require the `GPHL` magic (GP2040-CE Host Lighting) and
protocol major version 1. Check that the reply lists the commands and pages the
host uses. Bind a board persistently by the factory-unique board ID in the
`HELLO` reply, never by device path. A device path changes with the USB port,
and with the lighting interface's number, which moves when another USB function
is turned on.

On Linux a board's hidraw node is open only to root until a udev rule grants
access. The [gp2040ce-hostlighting][tools] README gives a rule for the lighting
interface at the lighting modes' USB IDs.

Boards connected at once are independent lighting devices. Each has its own
interface and is addressed separately.

Each board serves one lighting host at a time. The board does not tell
applications apart. Every application that opens its interface shares:

- one staged frame and one takeover
- one set of `CONFIGURE` settings
- one event subscription
- one reply queue

Every application receives every reply and event. The operating system delivers
them. Windows queues each input report for every open handle (measured on
Windows 11), and Linux's hidraw driver does so by design. `hlp-conformance`
checks it on the system it runs on.

Applications coordinate through `CLAIM`, which records the holder's token
and name on page 1. An exclusive claim also has the board
refuse changes from applications that do not claim. The board cannot verify who
sends a request, so claims are cooperative between the applications that claim.

Assume nothing from an earlier USB session. Session state defines the USB
session and what a USB bus reset leaves for the next host.

## Typical host flow

The simplest host, alone on a board, takes three steps.

1. Discover the board and send `HELLO`.
2. `STAGE` colours by action, a control's `GpioAction`, with `COMMIT_AFTER`.
   To light reactive LEDs too, first `STAGE` the same actions by reactive LED
   action.
3. Repeat those `STAGE` reports at least twice per keepalive timeout (2 s by
   default) while the colours should stay.

When it stops, the board's animations return.

The full flow adds the page reads, the claim that coordinates applications
sharing a board, events and a clean shutdown.

1. Discover by usage page and usage. Send `HELLO`. Require the `GPHL` magic and
   major version 1, check the capabilities the host uses, and bind by the board
   ID.
2. Read page 8 with `GET_PAGE`. Read pages 0, 2-4 and 9-14 as the use case
   needs (table below).
3. Send `CLAIM`. Make it exclusive to keep applications that do not claim from
   changing the board.
   - If the reply shows another holder, show its name, then wait or take over.
     To wait, repeat `CLAIM` 0 with a reply. It changes nothing while another
     application holds the claim, and takes the claim as soon as the board is
     unclaimed.
   - Once holding, send the claim generation the reply shows on every request.
     Set `HOLDER` too while the claim is exclusive.
   - Repeat `CLAIM` with `NO_REPLY` and the same claim flags at least twice per
     keepalive timeout, streaming or not, to keep the claim.
   - Act on a status 4 reply as `CLAIM` sets out. A renewal sent with
     `NO_REPLY` shows nothing. When such a renewal takes a lapsed claim again,
     the next answered request is refused and shows the new generation.
   - Learn of a change of holder within each keepalive timeout. A `CLAIM`
     reply, a status 4 reply, `STATE_CHANGED` and a page 1 read each show it.
4. Send `CONFIGURE` for the takeover mode, timeout and brightness policy, after
   the claim (`CONFIGURE`).
5. `SUBSCRIBE` to `STATE_CHANGED`, then read page 1 once. Or poll page 1.
6. Stream. Stage each frame with `NO_REPLY` and set `COMMIT_AFTER` on its last
   report.
   - While the frame or an unsaved brightness step is shown, set `KEEPALIVE` on
     every repeated `CLAIM`. Otherwise each ends a keepalive timeout after its
     last refresh.
   - A host that stages only the pixels that change watches the takeover number
     (`COMMIT`).
7. When the state token changes, as an event or a page 1 poll shows, read the
   Summary. Read again the cached pages with a moved change counter, passing the
   new token as the expected one. For Lights, read groups 1-3 only. Stage the
   whole frame again when the Controls or Lights counter moved.
8. On shutdown, send `CLAIM` give up. When a host stops without a clean
   shutdown, the keepalive timeout restores the animations and the brightness
   and ends a claim.

A host either claims the board or does not. The simplest host above does not.
The two differ as follows.

| | A host that claims | A host that does not claim | See |
|---|---|---|---|
| Generation in the request flags | The one it was last shown, on every request while it holds the claim. 0 while it does not | 0 | `CLAIM` |
| `HOLDER` flag | On every request while its claim is exclusive | Never | `CLAIM` |
| Keeping a frame or an unsaved brightness step shown | Repeats `CLAIM` with `KEEPALIVE` at least twice per keepalive timeout | Repeats its `STAGE`, or sends `HELLO` with `KEEPALIVE` and `NO_REPLY`, at least twice per timeout | Session state |
| `CONFIGURE` | After its claim, never before | Only while the board is unclaimed. The settings last until the next change of holder | `CONFIGURE` |
| While another application holds the claim | Shows the holder's name, then waits or takes over | Reads page 1 and waits. Sends no `CONFIGURE` and does not drive the LEDs | `CLAIM` |
| Under another application's exclusive claim | Its changes are refused with status 4 until it holds the claim | Its changes are refused with status 4. `HELLO`, `GET_PAGE` and `SUBSCRIBE` without `COMMIT_AFTER` or `KEEPALIVE` still work | `CLAIM` |
| Learning of a change of holder | Within each keepalive timeout | Within each keepalive timeout | Step 3 |
| Shutdown | `CLAIM` give up | `RELEASE` and `SET_BRIGHTNESS` 0xFF, unless another application holds the claim | Step 8 |

Repeat from step 1 after a replug, reboot or input-mode change, and in XInput
Auto after a suspend and bus reset (Supported modes). Drop the cached pages and
their change counters, which start again at 0 with each boot.

| Use case | Commands and pages |
|---|---|
| Light a control by name | `HELLO`, then `STAGE` by action, and by reactive LED action for its reactive LEDs. No pages |
| Stream a whole frame | 8 |
| Per-light effects with geometry | 8, 12 |
| Light single reactive LEDs | `STAGE` by reactive LED; 14 |
| Light only the reactive LEDs and leave the lights as they are | `CONFIGURE` for overlay takeover, then `STAGE` by reactive LED; 14 |
| Hand single lights back to the animation | `UNSTAGE` in overlay takeover. No pages |
| Configure host inputs from the board | 9, 10 |
| Read or set the codes the Keyboard input mode and the keyboard interface send | `SET_KEYBOARD_MAPPING`, when `HELLO` lists it; 1, 10, 11 |
| Find the buttons the keyboard interface sends as keys, which leave the controller's input | 10, 11 |
| Switch the input profile | `SET_PROFILE`; 9 |
| Dim for a session, or set the brightness | `SET_BRIGHTNESS`, unsaved or saved; 1 for the step shown, 8 for the step count |
| Set an animation's speeds | `SET_ANIMATION_SPEED`; 13 for the speeds, 8 for the step count |
| Switch the input mode | `SET_INPUT_MODE`; 2, 4 |
| Reboot the board, into the web configurator or its UF2 bootloader | `REBOOT`. No pages |
| Show what each input mode needs and supports | 2, 3 |
| Name actions, light kinds and the other values the pages carry | 3 |
| Full inventory and UI | 0, 2-4, 8-14 |
| Share a board with other applications | `CLAIM`, the generation; 1 |
| Keep applications that do not claim off the board | `CLAIM` exclusive, `HOLDER` and the generation; 1 |
| Stay current | `SUBSCRIBE`, or poll 1 |

## Protocol reference

The wire protocol on this interface is HLP. The `GPHL` magic in `HELLO` replies
and the `hlp-` prefix of the reference tools name it. This section describes
HLP 1.0. Multi-byte fields are little-endian.

In the Protocol reference and the sections after it, the words must, must not,
should, should not and may have the meanings RFC 2119 gives them. They are
written in lower case. They state what a host is required to do. What the board
does is stated as fact.

### Reports

All transfers are 64-byte reports:

    request  [0] command       [1] sequence  [2] flags   [3..63] payload
    reply    [0] command+0x80  [1] sequence  [2] status  [3..63] payload
    event    [0] 0x80          [1] event     [2] 0       [3..63] payload

The host chooses the sequence byte and the reply echoes it. There is no command
0x00, so `[0]` = 0x80 always marks an event. The board ignores a report if
`[0]` is 0x00 or has bit 7 set, and sends no reply to it.

Request flags, the same on every command:

| Bit | Name | Effect |
|---|---|---|
| 0 | COMMIT_AFTER | Publish the staged frame after this command succeeds, as `COMMIT` does |
| 1 | NO_REPLY | Send no reply to this command, whatever its status |
| 2 | KEEPALIVE | Refresh the keepalive of a live takeover and of an unsaved brightness step after this command succeeds. It starts neither |
| 3 | HOLDER | Set by the holder of an exclusive claim on every request. Ignored while no exclusive claim is held (`CLAIM`) |
| 4-6 | Generation | The claim generation the sender acts under, 1-7; 0 none (`CLAIM`) |
| 7 | - | Reserved for extending the request flags. A host must send it as zero unless `HELLO` `[18]` lists it. A board that does not list it ignores it |

Status: `0` OK, `1` unsupported command, `2` invalid argument, `3` stale (see
Pages and `SET_KEYBOARD_MAPPING`), `4` claimed (see `CLAIM`).

- A command with a status other than 0 changes nothing, answered or not, and
  neither `COMMIT_AFTER` nor `KEEPALIVE` applies.
- On `CLAIM` they apply as `CLAIM` sets out.
- A status 2 reply carries at `[3]` the offset of the invalid request byte, the
  lowest when several are invalid.
- A status 4 reply carries at `[3..24]` the holder, laid out as page 1's
  Holder group.

### Field widths

Each quantity has one width wherever it appears:

| Width | Quantities |
|---|---|
| 3-bit | Claim generation (request flags bits 4-6; the low bits of its Holder byte) |
| 4-bit | Addressing mode, pixel format (`[3]` of `STAGE`, `UNSTAGE` and `FILL`) |
| 8-bit | Pin, key, kind, grid coordinate, enumerated value, string byte; sequence, takeover number, versions, page, profile, brightness, animation speed, player, palette slot, reactive LED ordinal, button layout, keyboard code, change counter, reply queue limit; counts, offsets and strides within one report |
| 16-bit | LED index and count, light ordinal and count, animation ordinal, record index and count, control instance and instances, grid size, render rate, time in ms |
| 16-bit, signed | Action, page 3 value |
| 32-bit | State token, host token |
| 64-bit | Board ID, boot hold pin mask |
| 1 bit per member | Bitmaps: request flags (bits 0-3 and 7), claim flags (8), addressing modes (16), pixel formats (16), events (16), pages (32), commands (128), field groups (16), `STAGE` and `UNSTAGE` outcome (32), authentication methods (8), device types (16) |
| Per format | Pixel: 24, 32 or 16 bits (Pixel formats) |

Strings are UTF-8, byte for byte as the board stores them. Every string length
is in bytes. A string cut to fit its field can end in a partial character, so a
host must decode leniently.

### Replies

The board queues each reply until the IN endpoint takes it. `HELLO` reply
`[17]` states how many replies the queue holds.

- A host that keeps no more requests unanswered than that limit never loses a
  reply. Applications sharing a board share the limit.
- A request that needs a reply and arrives while the queue is full is
  discarded. It is neither executed nor answered, and its sequence number is
  missing from the replies.
- A request sent with `NO_REPLY` needs no place in the queue and is never
  discarded.
- A USB bus reset and the end of a USB session empty the queue. A reply still
  waiting then is lost.

The board executes requests in the order they arrive and sends their replies in
the same order. Commands can be pipelined. A host must match each reply by its
command byte and sequence number. An event can arrive between two replies, and
a discarded request leaves a gap.

A reply that matches none of a host's requests is another application's, and
the host must ignore it. A reply with a host's command and sequence can still
be another application's. Each reply carries the following to tell them apart.

| Reply | Identified by |
|---|---|
| `GET_PAGE` | Command and sequence; the echoed page, start and field groups (page and start alone in a status 3 reply) |
| `CLAIM` | Command and sequence; the echoed action and token |
| Status 4, to any command | Command and sequence; the holder shown refusing the request (below) |
| Every other reply | Command and sequence only |

A status 4 reply answers a host's request only when the holder and generation
it shows refuse that request, in either of these cases:

- the request carried a generation other than 0 and the one shown
- the claim shown is exclusive, the request carried no `HOLDER` with the
  generation shown, and it is not `HELLO`, `GET_PAGE` or `SUBSCRIBE` without
  `COMMIT_AFTER` or `KEEPALIVE`

`CLAIM` is never refused with status 4.

A host may send a request again when its reply does not come, under the same
sequence or a new one. Every command but two has the same effect sent twice as
once.

| Commands | Sent twice |
|---|---|
| Staging, `COMMIT`, `RELEASE`, `CLAIM`, `CONFIGURE`, `SUBSCRIBE`, `HELLO`, `GET_PAGE` | Leave the same state |
| Board features (0x30-0x4F) | Write nothing for a value already in effect |
| `SET_INPUT_MODE`, `REBOOT` | Reboot the board again. A host must confirm these by the re-enumeration instead |

When a streaming host's frame acknowledgement does not come, the host acts in
this order.

1. It sends that report once more.
2. If that too goes unanswered, it takes the frame as not shown and stages the
   next frame whole.
3. It treats the board as lost only when a `HELLO` then goes unanswered, or the
   operating system reports the device removed. A reply of any status is an
   answer.

Replies wait in each application's input buffer until it reads them, other
applications' replies included. Before sending a request, a host must read the
reports already waiting, keep the events and the replies it still awaits, and
discard the rest. An idle application would otherwise take another's earlier
reply with the same command and sequence for its own. A host should start its
sequence numbers at a random value, so that two applications seldom send the
same one.

A command and its reply typically complete in about 2 ms, one USB frame out and
one back on a 1 ms interrupt endpoint in each direction.

While the board writes its settings flash it answers nothing for about 200 ms.
A request sent meanwhile is not lost. The board takes it when the write ends
and answers in order. The host's call that sends the next request can block
until then. A host must set request timeouts of 250 ms or more, or it takes
such a write for a lost board.

The board writes about a second after a change of animation, animation speed or
saved brightness. It writes at once after a profile switch, a keyboard mapping
change or another setting a hotkey changes. This holds whether a host or the
board's own hotkeys made the change.

A streaming host should send each frame's staging reports with `NO_REPLY` and
set `COMMIT_AFTER` on the last one, without `NO_REPLY`. That report stages,
publishes and is the frame's only acknowledgement.

### Session state

The board holds the state below for its hosts. The command descriptions have
the detail.

| State | Starts | Kept by | Ends on | Not ended by |
|---|---|---|---|---|
| Takeover | `COMMIT` or `COMMIT_AFTER` when none is live | A successful staging or lifecycle command (0x10-0x2F), or any successful command with `COMMIT_AFTER` or `KEEPALIVE`, a `CLAIM` only when it leaves the sender holding the claim | `RELEASE`; the keepalive timeout; a change of holder; USB suspend; the end of the USB session | A USB bus reset while no claim is held |
| Staged frame | `STAGE`, `FILL` | - | `CLEAR`; `RELEASE`; the end of a takeover; a change of holder; USB suspend; the end of the USB session | `COMMIT`; a USB bus reset while no claim is held |
| Unsaved brightness step | `SET_BRIGHTNESS` with save 0 | What keeps a takeover, and another unsaved `SET_BRIGHTNESS` | The keepalive timeout; a change of holder; a saved step; step 0xFF; a brightness hotkey; USB suspend; the end of the USB session | `RELEASE`; a USB bus reset while no claim is held |
| Claim | `CLAIM` 0 on an unclaimed board, or `CLAIM` 1 | The holder's own `CLAIM` 0 or 1, and nothing else | `CLAIM` 2 by the holder; the keepalive timeout; `CLAIM` 1 by another; a USB bus reset; the end of the USB session | `RELEASE`; requests with `HOLDER`; USB suspend |
| `CONFIGURE` settings | `CONFIGURE` | - | A change of holder; the end of the USB session | `RELEASE`; USB suspend; a USB bus reset while no claim is held |
| Subscription | `SUBSCRIBE` | - | The end of the USB session | `RELEASE`; the keepalive timeout; a change of holder; USB suspend; a USB bus reset |

A **USB session** ends when the host deconfigures the board, or when the board
reboots or loses power. A bus-powered board loses power when it is unplugged.
The next session starts unclaimed and unsubscribed, with the default
`CONFIGURE` settings.

A USB bus reset and the enumeration after it do not end the session. A board
that keeps power behind a hub or switch sees no end of session when its cable
is pulled. It sees a USB suspend, then a bus reset at the next plug-in. While
no claim is held, a bus reset drops only the replies still waiting. The
subscription and the `CONFIGURE` settings then pass to the next host.

A change of holder is any of the following:

- a first claim
- a take over
- a give up
- a lapse
- a USB bus reset or end of the USB session that ends a claim

The keepalive timeout keeps running through a USB suspend, so a claim ends
during a suspend that outlasts it. Time the board spends writing its settings
flash counts toward no timeout.

### Commands

| Cmd | Name | Request `[3..]` | Reply `[3..]` |
|---|---|---|---|
| | **Session and discovery (0x01-0x0F)** | | |
| 0x01 | HELLO | - | `[3..6]="GPHL"`, `[7]` major, `[8]` minor, `[9..16]` board ID, `[17..46]` limit, capabilities and session (below) |
| 0x02 | GET_PAGE | `[3]` page, `[4..5]` start record, `[6..9]` expected state token (0 = no check), `[10..11]` field mask (0 = all) | See Pages |
| 0x03 | CLAIM | `[3]` action (0 claim, 1 take over, 2 give up), `[4..7]` host token, `[8..23]` application name, `[24]` claim flags (bit 0 exclusive) | `[3..7]` action and host token as sent; `[8..11]` holder token, `[12..27]` holder name, `[28]` holder's claim flags, `[29]` claim generation |
| 0x04 | CONFIGURE | `[3]` takeover (0 whole-frame, 1 overlay), `[4..5]` keepalive timeout ms (0 = 2000, clamped to 100-10000), `[6]` apply board brightness (0 no, 1 yes) | The settings applied, same layout |
| 0x05 | SUBSCRIBE | `[3..4]` event mask | `[3..4]` events enabled |
| | **Frame staging (0x10-0x1F)** | | |
| 0x10 | STAGE | See Staging | `[3]` applied, `[4]` skipped, `[5..8]` outcome mask |
| 0x11 | UNSTAGE | See Staging | `[3]` applied, `[4]` skipped, `[5..8]` outcome mask |
| 0x12 | FILL | `[3]` bits 4-7 pixel format, bits 0-3 zero; `[4..]` one pixel | - |
| 0x13 | CLEAR | - | - |
| | **Frame lifecycle (0x20-0x2F)** | | |
| 0x20 | COMMIT | - | - |
| 0x21 | RELEASE | - | - |
| | **Board features (0x30-0x4F)** | | |
| 0x30 | SET_PROFILE | `[3]` profile number | - |
| 0x31 | SET_ANIMATION | `[3..4]` index | - |
| 0x32 | SET_ANIMATION_SPEED | `[3..4]` index, `[5]` idle, `[6]` pressed, `[7]` case speed (0xFF unchanged) | - |
| 0x33 | SET_BRIGHTNESS | `[3]` brightness step (0xFF the saved step), `[4]` save (0 no, 1 yes) | - |
| 0x34 | SET_KEYBOARD_MAPPING | `[3]` expected profile, `[4..5]` first record, `[6]` count, `[7..]` one code per record | - |
| | **Privileged management, magic-guarded (0x70-0x7F)** | | |
| 0x70 | SET_INPUT_MODE | `[3]` InputMode, `[4..7]="MODE"` | - |
| 0x71 | REBOOT | `[3]` target (0 saved input mode, 1 web configurator, 2 UF2 bootloader), `[4..7]="BOOT"` | - |

`HELLO` reply:

    [3..6]   "GPHL"                    [7]      major    [8] minor
    [9..16]  board ID                  [17]     reply queue limit
    [18]     request flags             [19..34] commands
    [35..38] pages                     [39..40] addressing modes
    [41..42] pixel formats             [43..44] events
    [45..46] events enabled now

The board ID is the board's 8-byte factory-unique ID. `[18..44]` are capability
bitmaps. Bit n set means the board implements request flag n, command n, page
n, addressing mode n, pixel format n or event n. Request flag bits 4-6 stand
for the claim generation. `[45..46]` are the events this USB session is
subscribed to. The capability bitmaps are fixed for a boot. The commands bitmap
also depends on the `Allow Host Lighting apps to change the keyboard mapping`
setting (`SET_KEYBOARD_MAPPING`), which only the web configurator changes. A
host must check the capabilities it uses (Compatibility and versioning).

`GET_PAGE` reads a page (Pages).

`CLAIM` records which application controls the board.

| `[3]` | Action | Effect |
|---|---|---|
| 0 | Claim | Takes the claim when the board is unclaimed. Keeps it when the token already holds it |
| 1 | Take over | Always takes the claim |
| 2 | Give up | Clears a claim held under the same token |

In every other case nothing changes, and the reply still has status 0. A
host must pick a random non-zero 32-bit token when it starts. Its name is up
to 16 bytes, NUL-padded. A token of 0 or an unknown action is an invalid
argument.

The reply echoes the action and token sent. It then shows the holder now,
laid out as page 1's Holder group. A holder token of 0 means unclaimed.
A host must take as its own only a reply that echoes what it sent, and must
compare the holder's token with its own. An invalid-argument reply has no
echo.

A claim is a lease. Each claim (0) or take over (1) that leaves the sender
holding it restarts the lease and records the name and claim flags sent. No
other command extends it, whatever its flags. Session state lists what ends
a claim.

Every change of holder, as Session state defines it, does the following.

- changes page 1 and raises `STATE_CHANGED`
- ends the takeover and an unsaved brightness step
- clears the staged frame
- returns the `CONFIGURE` settings to their defaults
- steps the claim generation

The claim generation is a number from 1 to 7. After 7 it steps to 1. The
`CLAIM` reply, a status 4 reply and page 1 show it.

- The holder must send the generation it was shown in bits 4-6 of every
  request's flags.
- An application that holds no claim must send 0. This includes one that
  never claims, one that gave its claim up, and one that was refused and
  found another holder.
- A request other than `CLAIM` with a generation that is neither 0 nor the
  current one is refused with status 4. This applies to every command, reads
  included, whether or not a claim is held.
- `CLAIM` ignores the generation.

Claim flag bit 0 makes the claim exclusive. The board ignores the other
bits.

The board does not enforce a shared claim. Every application's commands
still act. While another application holds the claim, a host must not send
`CONFIGURE` or drive the LEDs.

While an exclusive claim is held, a request without both `HOLDER` and the
current generation is refused with status 4 unless it is `CLAIM`, or
`HELLO`, `GET_PAGE` or `SUBSCRIBE` without `COMMIT_AFTER` or `KEEPALIVE`.
The holder of an exclusive claim must set `HOLDER` on every request.

The `COMMIT_AFTER` and `KEEPALIVE` of a `CLAIM` act only when it leaves the
sender holding the claim, under a shared claim as under an exclusive one.

Under either rule a command `HELLO` does not list still returns status 1, and a
refused request's arguments are not checked. The board's own hotkeys are not
subject to a claim.

A status 4 reply shows the holder. A host must act on it as follows.

| The reply shows | Meaning | The host |
|---|---|---|
| Another token | It no longer holds the claim | Sends generation 0 from then on. Shows the holder's name. Waits or takes over |
| Token 0 | Its claim lapsed, or a bus reset ended it | Claims again |
| Its own token, another generation | Its claim lapsed and its own renewal took it again | Takes the generation shown. Sends `CONFIGURE` again. Stages the whole frame |
| Its own token and generation, once | The reply answers another application's request | Ignores it |
| Its own token and generation, every time | It holds an exclusive claim without sending `HOLDER` | Sets `HOLDER` |

A host that does not claim sends generation 0, so it receives status 4 only
under another application's exclusive claim. The reply then shows that
application's token. The host does as the first row says. It sends generation
0, shows the holder's name and waits.

`CONFIGURE` sets the takeover mode, the keepalive timeout and whether host
pixels are scaled by the board's brightness. A takeover or brightness value
above 1 is an invalid argument.

Each setting applies at once, to a live takeover too. The timeout also applies
to the claim's lease and to an unsaved brightness step. The settings start as
whole-frame, 2000 ms and brightness applied. Page 1 shows those in force.
Session state lists what returns them to the defaults.

- A host that claims must not send `CONFIGURE` before its claim.
- Settings sent while the board is unclaimed belong to no holder. They last
  until the next change of holder or the end of the USB session, through a
  crash of their sender and a USB bus reset. A host that needs known settings
  must claim.

`SUBSCRIBE` enables events (Events).

Each pixel and reactive LED of the staged frame is staged or unstaged.

| Command | Effect |
|---|---|
| `STAGE`, `UNSTAGE` | Change chosen LEDs and reactive LEDs (Staging) |
| `FILL` | Stages every LED below the addressable LED limit with one pixel, and no reactive LED |
| `CLEAR` | Unstages every pixel and reactive LED, and sets every pixel to off |

To fill the lights of one kind, send `STAGE` by kind with one entry. An
unstaged pixel shows off in whole-frame takeover and the on-board animation in
overlay. An unstaged reactive LED shows its modes (page 14) in either, or the
lighting report's level when it sets one. The takeover mode decides nothing
else.

In whole-frame takeover, a frame that stages only reactive LEDs turns the
lights off. In overlay it leaves them as they are.

`COMMIT` publishes the staged frame in one step and starts a takeover when none
is live. The staged frame is kept while the takeover lasts, so the next frame
can stage only the pixels that change. A host that does so must:

- stage whole frames until page 1 shows its takeover live, then note the
  takeover number (State `+7`)
- stage the whole frame again when page 1 shows flag bit 0 clear or another
  number

Either means that the takeover ended. The host's next frame can already have
started a new one.

`RELEASE` at once returns the LEDs to the on-board animations and the reactive
LEDs to what they show unstaged. It clears the staged frame, even when no
takeover is live. A claim survives it.

The following refresh the keepalive of a live takeover and of an unsaved
brightness step when they succeed, answered or not:

- a staging or lifecycle command (0x10-0x2F)
- any command sent with `COMMIT_AFTER` or `KEEPALIVE`, a `CLAIM` only when it
  leaves the sender holding the claim

An unsaved `SET_BRIGHTNESS` also restarts its own step's keepalive. No other
command refreshes either. `HELLO` and `CLAIM` without these flags do not.

When a takeover ends, the board returns to its animations and the reactive LEDs
to what they show unstaged. It clears the staged frame as `CLEAR` does, so
every takeover starts from an empty frame. Session state lists what ends a
takeover.

`SET_PROFILE` selects the input profile as GP2040-CE's profile hotkeys do. The
choice is applied live and saved. A profile that does not exist or is not
enabled is an invalid argument. Page 9 lists the profiles. A switch, from
`SET_PROFILE` or any other source such as a profile hotkey, applies at the
board's next main-loop pass. State `+2` then changes, with pages 10 to 12 and
the state token where they differ.

`SET_ANIMATION` selects the on-board animation, which shows outside a takeover
and under unstaged pixels in overlay. The index is a page 13 ordinal, or 0xFFFF
for off. Off is the state GP2040-CE's animation hotkeys reach after the last
enabled animation. In it the board's LEDs are dark, except RGB player lights
that show the light bar colour a game sets in PS4 mode. The choice is applied
live and saved. The index of the animation shown changes nothing, and does not
wake the animations from the idle timeout.
Any other index at or above the page's total, or of an animation not enabled
(page 13 flag bit 0), is an invalid argument.

`SET_ANIMATION_SPEED` sets the idle, pressed and case speeds of one on-board
animation. These are the speeds the web configurator's LED page shows and
GP2040-CE's animation speed hotkeys step. They are applied live and saved. The
index is a page 13 ordinal. A speed of 0xFF leaves that speed as it is. An
index at or above the page's total, or a speed other than 0xFF above the
Summary's speed steps (`+10`), is an invalid argument. The speeds are on page
13, so a change also changes the state token.

`SET_BRIGHTNESS` sets the brightness step the board shows, live.

| `[4]` | Step | Effect |
|---|---|---|
| 1 | Saved | Shown and saved, as GP2040-CE's brightness hotkeys save it. It replaces an unsaved step |
| 0 | Unsaved | Shown only. The saved step stays and nothing is written to flash |

Step 0xFF shows the saved step at once, whatever `[4]`. A brightness hotkey
steps from the saved step and ends an unsaved one. Session state lists what
else ends an unsaved step, and the board then shows the saved step again. A
step other than 0xFF above the Summary's step count (`+9`), or a save above 1,
is an invalid argument.

Page 1 shows the step shown (State `+6`), the saved step (State `+8`) and
whether the two differ (State flag bit 1). Host pixels follow the step shown
when `CONFIGURE` `[6]` is 1.

A board without LED output reports no brightness steps, no speed steps and no
animations (Summary `+9`, `+10`, page 13 empty). On it `SET_BRIGHTNESS` accepts
only 0 and 0xFF, `SET_ANIMATION` only 0xFFFF and `SET_ANIMATION_SPEED` no
index.

`SET_KEYBOARD_MAPPING` sets the codes of consecutive page 11 records in the
active profile's mapping, the one the web configurator edits for that profile.
`[3]` is the profile the host expects, as State `+2` shows it. It sets `[6]`
records from record `[4..5]`, one code per byte from `[7]`. The codes apply at
once and are saved. Any 8-bit code is accepted. A count of 0, or records past
the page's total, is an invalid argument. One command can set the whole
mapping, which writes the flash once. Other profiles' mappings are unchanged.
A host sets another profile's codes by selecting it with `SET_PROFILE` first.

The board implements `SET_KEYBOARD_MAPPING` only while the web configurator's
`Allow Host Lighting apps to change the keyboard mapping` setting is on (How it
works).
While it is off, `HELLO` does not list 0x34 and the command returns status 1.
Page 11 reports the codes either way.

A valid command returns status 3 and changes nothing while a profile switch is
pending (see `SET_PROFILE`) or when `[3]` is not the active profile. A status 3
reply carries nothing more. The `STATE_CHANGED` event for a switch follows its
application when it changes page 1, and a host must read page 1 and page 11
again before it sends the command again. That answers either cause, so a host
need not tell them apart.

`SET_PROFILE`, `SET_ANIMATION`, `SET_ANIMATION_SPEED`, `SET_KEYBOARD_MAPPING`
and a saved `SET_BRIGHTNESS` write the board's settings flash.

- A value equal to the current one succeeds and writes nothing. For
  `SET_PROFILE` the current value is the profile last selected, a switch still
  to apply included. For `SET_BRIGHTNESS` it is the saved step, and a saved
  step still ends an unsaved one.
- Any other value is saved, a profile and a keyboard mapping at once and the
  others about a second later. The board answers nothing for about 200 ms
  while it writes (Replies).
- Every write wears the flash. A host should send these commands for a user's
  choice and not as an effect. To dim the animations for a session, it sends an
  unsaved `SET_BRIGHTNESS`, which writes nothing. To dim or animate its own
  pixels, it scales them.

Commands 0x70 to 0x7F are privileged management commands. They reboot the
board or change how it runs, so each is magic-guarded. `SET_INPUT_MODE` needs
`MODE` in `[4..7]`, and `REBOOT` needs `BOOT`. Without it the request is an
invalid argument and changes nothing. The guard stops a stray or corrupted
report from rebooting the board. It is not a security check.

`SET_INPUT_MODE` takes a value of the running firmware's `InputMode` enum
(`proto/enums.proto`). A mode page 2 does not list, or lists without flag bit
2, is an invalid argument. The config mode (`INPUT_MODE_CONFIG`) is not listed.
`REBOOT` target 1 enters it. The board saves the mode and reboots into it. It
does not write the current mode again, but still reboots.

A mode without the lighting interface is left only through the web
configurator, a boot hold (page 4), the reboot hotkeys or, on a board with a
display, its menu. Page 2 flag bit 0 marks the modes with the interface. Into a
mode with page 2 flag bit 1, the interface can take a few seconds and a second
re-enumeration to return (Supported modes).

`REBOOT` targets are the web configurator's reboot modes (its `/api/reboot`
`bootMode`), as the running firmware defines them: 0 into the saved input mode,
1 into the web configurator, 2 into the UF2 bootloader. An unknown target is an
invalid argument. The board sends the reply to `SET_INPUT_MODE` or `REBOOT`
before it reboots. A host must confirm success by the device re-enumerating.

### Pages

`GET_PAGE` reads a capability page.

| Page | Name | What it is for | Read it |
|---|---|---|---|
| | **Board (0-7)** | | |
| 0 | Identity | The board and its firmware: label, board config, platform, version and build | For display and diagnostics. It changes only with the firmware |
| 1 | State | What is happening now: input mode, profile, player, animation, brightness, takeover and its `CONFIGURE` settings, the D-pad mode, the application holding `CLAIM` and the claim generation | To poll, or as the `STATE_CHANGED` payload. It changes at any time |
| 2 | Input modes | Every input mode but the config mode: value, name, whether `SET_INPUT_MODE` accepts it, its lighting interface, and what it needs and supports: USB host peripheral, authentication, device types | Before `SET_INPUT_MODE`, or to show what each mode offers. It changes only with the firmware and its settings |
| 3 | Names | The names of the GP2040-CE enum values the pages carry: actions, light kinds, authentication methods, device types, D-pad modes, button layouts and their orientation, animation effects and reactive LED modes, as GP2040-CE's `proto/enums.proto` gives them | To name those values. It changes only with the firmware |
| 4 | Boot holds | The buttons or pins held at plug-in that boot an input mode, the web configurator or the UF2 bootloader | With page 2, to show how to reach a mode without a host, above all one without the lighting interface. It changes only with the firmware and its settings |
| 5-7 | - | Free for board pages | - |
| | **Configuration (8-15)** | | |
| 8 | Summary | The sizes a host needs: LED extent and limit, render rate, colour format and white channel, brightness, grid size, the record counts of pages 9, 10 and 12 to 14, the animation speed steps and the display's button layouts and orientation. Also a change counter for each configuration page | First, after `HELLO`, and after each change of the state token |
| 9 | Profiles | The input profiles: number, enabled, label | To show or switch profiles (`SET_PROFILE`) |
| 10 | Controls | Every control in the active profile, lit or not. A control is a GPIO pin or add-on input with an action. Each record gives which instance of its action it is, where it sits, and its lights | To configure host inputs, or to show where each control sits |
| 11 | Keyboard mapping | The code the Keyboard input mode and the keyboard interface send for each button, from the active profile, and which buttons the keyboard interface sends as keys | To find the code each control sends (with page 10 and page 1's D-pad mode), which buttons leave the controller's input, or set the codes (`SET_KEYBOARD_MAPPING`, when `HELLO` lists it) |
| 12 | Lights | Every light: its LEDs, kind, owning pin and action, grid position, palette slot | For per-light effects and geometry |
| 13 | Animations | The on-board animations: enabled, idle, pressed and case effects, and their speeds | To show or pick the idle animation (`SET_ANIMATION`) or set its speeds (`SET_ANIMATION_SPEED`) |
| 14 | Reactive LEDs | Every reactive LED: its GPIO pin, action and modes | To light the reactive LEDs one by one, or show them |
| 15 | - | Free for configuration pages | - |
| | **Diagnostics (16-23)** | None in 1.0 | - |
| | **Reserved (24-31)** | For new groups (see Number spaces) | - |

A host should cache the configuration pages. The state token changes whenever
anything on them changes, a change by a profile switch or an animation speed
included. A D-pad mode change (State `+9`) changes page 11's flags, and the
state token with them. The Summary's change counters say which pages changed.

Every reply has the same header:

    [3]      page, echoed             [4..5]   start record, echoed
    [6..7]   total records            [8]      records in this reply
    [9]      record stride in bytes   [10..11] field groups returned
    [12..59] records                  [60..63] state token

The page, start and field groups sit where the request has them. Pages 0, 1 and
8 are tables of one record. A start at or past the total returns no records,
with the field groups and stride a record would have. An unknown page is an
invalid argument.

Each page defines its record as an ordered list of **field groups**, one mask
bit per group. The reply takes the requested groups in bit order and returns
each one that fits in what remains of the 48-byte record area. It echoes the
groups returned at `[10..11]` and sets the stride to their total width. It
carries as many records as fit in the record area, from the start record up to
the total.

- Mask 0 requests every group.
- Bits the board does not define are ignored and never echoed.
- A mask naming no group the page defines returns the total, no records and an
  empty echo.
- A group missing from the echo was not returned and can be requested on its
  own. Only page 0's strings can fail to fit.
- Page 9 has one group, bit 0.

`[60..63]` of every reply carries the current **state token**.

- It changes whenever anything a configuration page (8-15) reports changes, and
  for nothing else. Board and diagnostics pages are not covered.
- It is opaque and never 0. A host must compare it for equality only.
- It is computed from what those pages report, the Summary's change counters
  apart, so the same configuration gives the same token.

A request naming an expected token that is no longer current returns status 3
with the page and start echoed, no records, no field groups and the current
token. A host must then restart a walk that spans several reads, so that it
does not mix two states.

**Page 0 - Identity** holds the board and build identification the firmware
carries (`headers/version.h.in`, the board config and the build), one string of
up to 48 bytes per group. It is static for the life of the firmware. The web
configurator's `/api/getFirmwareVersion` returns all but the version ID.

| Bit | Group | Example |
|---|---|---|
| 0 | Board label | `Haute42 COSMOX M Ultra` |
| 1 | Board config | `Haute42COSMOXMUltra` |
| 2 | Platform | `rp2040` |
| 3 | Firmware version | `v0.7.12-88-g8c5a8da` |
| 4 | Version ID | `0.7.12` |
| 5 | Build ID | `8c5a8da` |
| 6 | Build type | `Release` |
| 7 | Firmware file name | `GP2040-CE_0.7.12_Haute42COSMOXMUltra` |

A string shorter than 48 bytes is NUL-terminated. A string of 48 bytes fills
the group, and a longer one is cut to 48. Each string starts after the previous
one's NUL, or after its 48th byte. Mask 0 returns the groups that fit, in bit
order. The echo shows which, and the rest are read by their own bits. The board
ID is in the `HELLO` reply.

**Page 1 - State**, one record in three field groups:

| Bit | Group | Bytes |
|---|---|---|
| 0 | State | 10 |
| 1 | Holder | 22 |
| 2 | Settings | 4 |

State:

| Off | Field |
|---|---|
| +0 | Flags: bit 0 a host frame is shown; bit 1 the brightness step shown is unsaved; bit 2 the animations are idle; rest zero |
| +1 | Current InputMode |
| +2 | Active input profile (page 9), the one pages 10 to 12 report. 1 is the base mapping |
| +3 | Player number the host assigned, 0 none (below) |
| +4..5 | Current animation index; 0xFFFF off (`SET_ANIMATION`) |
| +6 | Brightness step shown, 0 to the Summary's step count |
| +7 | Takeover number, incremented at every takeover start |
| +8 | Saved brightness step. The board returns to it when an unsaved step ends. Equal to `+6` otherwise |
| +9 | Current D-pad mode (`DpadMode`), verbatim |

A held `SUSTAIN_DP_MODE_*` button sets the D-pad mode, `SUSTAIN_DP_MODE_DP`
before `SUSTAIN_DP_MODE_LS` and `SUSTAIN_DP_MODE_RS`. With none held it is
`GamepadOptions.dpadMode`, which the D-pad hotkeys change and save.
`proto/enums.proto` lists the modes, and page 3 names them. Which controls send
page 11's D-pad codes depends only on whether the mode is `DPAD_MODE_DIGITAL`.
Flag bit 0 of page 11's D-pad records depends on the same condition.

The player number is the one the input mode's driver records.

| Input mode | Player |
|---|---|
| XInput | 1-4, or 0 while the host's LED pattern names no player |
| Keyboard, Generic HID | Always 0. The driver records none |
| SInput | The player byte the host sent |

Holder, the application holding `CLAIM`:

| Off | Field |
|---|---|
| +0..3 | Holder token; 0 unclaimed |
| +4..19 | Application name, up to 16 bytes, NUL-padded |
| +20 | Claim flags: bit 0 exclusive; rest zero |
| +21 | Claim generation, 1-7 (`CLAIM`); rest zero |

Settings, as `CONFIGURE` last set them, or the defaults:

| Off | Field |
|---|---|
| +0 | Takeover: 0 whole-frame, 1 overlay |
| +1..2 | Keepalive timeout in ms |
| +3 | Board brightness applied to host pixels: 0 no, 1 yes |

State flag bit 0 is set while a takeover is live, from the `COMMIT` that starts
it until it ends (Session state). Bit 1 is set while the step shown differs
from the saved step, from an unsaved `SET_BRIGHTNESS` until the step ends.
Bit 2 is set while the animations' idle timeout
(`AnimationOptions.autoDisableTime`) has the on-board animations off. A press
of a lit control (page 10 flag bit 1), an animation hotkey, or `SET_ANIMATION`
changing the animation to one other than off, wakes them and restarts the
timeout. Frames, takeovers and other commands do not.
During the timeout, an overlay's unstaged pixels show only the board's RGB
player and turbo indicators. Going idle and waking each raise `STATE_CHANGED`.

**Page 2 - Input modes**, one record per value of `InputMode`, in `InputMode`
order, the config mode excluded (`REBOOT` target 1 enters it). The records are
fixed while the interface exists.

| Bit | Group | Bytes |
|---|---|---|
| 0 | InputMode, flags | 2 |
| 1 | Name | 22 |
| 2 | Capabilities | 3 |
| 3 | USB host and authentication | 3 |
| 4 | Device type | 3 |

All groups make a 33-byte record, one per reply. Bits 0 and 1 give 24 bytes,
two per reply. Bit 0 alone gives 24 per reply.

| Field | Meaning |
|---|---|
| InputMode | The mode's value, verbatim |
| Flags | Bit 0 lighting; bit 1 detected; bit 2 accepted; rest zero (below) |
| Name | The firmware's name for the mode, as its display menu shows it; up to 22 bytes, NUL-padded |

Capabilities:

| Off | Field |
|---|---|
| +0 | Lighting interface: 0 never, 1 always, 2 by the `XInput Lighting` setting |
| +1 | Category, as the web configurator groups the mode: 0 primary, 1 console mini, 2 Sony, 3 Nintendo, 4 Microsoft |
| +2 | Bit 0 player: page 1's player field carries a number in the mode; bit 1 keyboard codes: the mode sends page 11's codes; rest zero |

USB host and authentication:

| Off | Field |
|---|---|
| +0 | USB host peripheral: 0 not used, 1 optional, 2 required |
| +1 | Authentication methods the mode supports: bit n set for `InputModeAuthType` value n; 0 none |
| +2 | Authentication method selected, `InputModeAuthType` verbatim; 0xFF none |

Device type:

| Off | Field |
|---|---|
| +0..1 | Device types the mode supports: bit n set for `InputModeDeviceType` value n; 0 none |
| +2 | Device type selected, `GamepadOptions.inputDeviceType` verbatim; 0xFF none |

Flag bit 0, lighting, is set for a mode that presents this interface. XInput
presents it when the `XInput Lighting` setting is Auto or Always On. Flag bit
1, detected, marks a mode if its interface appears only once the board has
detected a PC, a few seconds after it enumerates. XInput under Auto is such a
mode, unless another USB function's XInput setting is Always On. Flag bit 2,
accepted, is set for a mode `SET_INPUT_MODE` accepts: one the firmware has a
driver for, and one that requires the USB host peripheral only while it is
enabled (page 8 flag bit 1), as the web configurator allows.

Capability bit 0, player, follows page 1's player table: XInput and SInput.
The selected authentication method is `GamepadOptions.ps4AuthType` for PS4,
`ps5AuthType` for PS5 and `xinputAuthType` for XInput. One device type setting
serves every mode that supports one, so the selected value can be one a mode
does not support.

A host that offers a mode switch should list the modes with flag bit 2, warn
for one without flag bit 0, and show how to return from it (page 4). A host
must treat a category it does not know as unknown.

**Page 3 - Names**, one record per value of `GpioAction` (pages 4, 10 to 12
and 14), then of `LightType` (page 12), `InputModeAuthType` and
`InputModeDeviceType` (page 2), `DpadMode` (page 1), `ButtonLayout`,
`ButtonLayoutRight` and `ButtonLayoutOrientation` (page 8),
`AnimationNonPressedEffects` and `AnimationPressedEffects` (page 13), and
`ReactiveLEDMode` (page 14), each in the order `proto/enums.proto` gives. The
records are fixed for the firmware.

| Bit | Group | Bytes |
|---|---|---|
| 0 | Enum, value | 3 |
| 1 | Name | 40 |

All groups make a 43-byte record, one per reply. Bit 0 alone gives 16 per
reply.

| Field | Meaning |
|---|---|
| Enum | 0 `GpioAction`, 1 `LightType`, 2 `InputModeAuthType`, 3 `InputModeDeviceType`, 4 `DpadMode`, 5 `ButtonLayout`, 6 `ButtonLayoutRight`, 7 `ButtonLayoutOrientation`, 8 `AnimationNonPressedEffects`, 9 `AnimationPressedEffects`, 10 `ReactiveLEDMode` |
| Value | The value, signed 16-bit, verbatim |
| Name | The value's name in `proto/enums.proto`; up to 40 bytes, NUL-padded |

A host names each of those values from these records. A value with no record
has no name in the board's firmware.

**Page 4 - Boot holds**, one record per hold that boots the board into an input
mode, the web configurator or the UF2 bootloader when held at plug-in, in the
order the board checks them. The records are fixed while the interface exists.

| Bit | Group | Bytes |
|---|---|---|
| 0 | Target | 4 |
| 1 | Hold | 15 |

All groups make a 19-byte record, two per reply. Bit 0 alone gives 12 per
reply.

Target:

| Off | Field |
|---|---|
| +0 | Kind: 0 input mode, 1 web configurator, 2 UF2 bootloader (as `REBOOT` targets 1 and 2) |
| +1 | `InputMode`, verbatim, for kind 0; 0xFF none |
| +2 | Profile the board boots into, a page 9 profile number; 0xFF the saved profile |
| +3 | Flags: bit 0 locked: the forced setup option makes the board ignore the hold; rest zero |

Hold:

| Off | Field |
|---|---|
| +0 | Source: 0 buttons, 1 GPIO pins |
| +1..6 | Source 0: the actions of the buttons held, three signed 16-bit `GpioAction` values, 0x8000 in an unused slot. Source 1: 0x8000 in each |
| +7..14 | Source 1: the pins held, a 64-bit mask with bit n for GPIO pin n. Source 0: zero |

With `BootModeOptions.enabled` the board reads pins: `usbModePinMask` (the UF2
bootloader), `webConfigPinMask` (the web configurator), then each
`BootModeOptions.inputModeMappings` entry, with its profile. A pin hold matches
only when exactly its pins are held. Otherwise the board reads buttons: S1, S2
and Up (the UF2 bootloader), S2 (the web configurator), then B1, B2, B3, B4,
L1, L2, R1 and R2, each into the mode `GamepadOptions.inputModeB1` to
`inputModeR2` gives. S1, S2 and Up match whatever else is held. B1 to R2 match
only with no other of B1-B4, L1, R1, L2, R2, S1, S2, L3, R3 and A1-A4 held,
whatever the D-pad holds. The board takes the first hold that matches. The
buttons are the controls with those actions (page 10). The board applies its
D-pad mode first, so in the analog modes the Up of S1, S2 and Up is a
`DIGITAL_DIRECTION_UP` control, as on page 11.

A disabled hold (a mode below zero, or a pin mask of zero or below) has no
record. A hold into the config mode (`INPUT_MODE_CONFIG`) is a web configurator
hold, kind 1. The forced setup option's mode switch lock covers B1 to R2, and
its web configurator lock covers S2. A host must treat a kind it does not know
as unknown.

An `inputModeMappings` entry can name no profile, or one that does not exist or
is not enabled. The board then keeps the saved profile, and the record gives
0xFF.

**Page 8 - Summary**, one record in three field groups:

| Bit | Group | Bytes |
|---|---|---|
| 0 | Summary | 30 |
| 1 | Changes | 8 |
| 2 | Reactive LEDs | 2 |

Summary:

| Off | Field |
|---|---|
| +0..1 | LED extent: the highest LED index below the limit in use, plus one |
| +2..3 | Addressable LED limit: `STAGE`, `UNSTAGE` and `FILL` write below it |
| +4..5 | Render rate in Hz; 0 not stated |
| +6 | Colour format (the firmware's `LEDFormat`): 0 GRB, 1 RGB, 2 GRBW, 3 RGBW |
| +7 | Flags: bit 0 white channel, set when the chain has a white emitter, as GRBW and RGBW chains do; bit 1 USB host: the board's USB host peripheral is enabled; rest zero |
| +8 | Brightness maximum, 0-255; at least the step count |
| +9 | Brightness steps: the highest State brightness step |
| +10 | Animation speed steps: the highest speed. Speeds run from 0 to it. GP2040-CE's speed hotkeys step from 0 to one below it, and its web configurator sets 1 to it |
| +11 | Button layout, left: `DisplayOptions.buttonLayout` (`ButtonLayout`), verbatim |
| +12 | Button layout, right: `DisplayOptions.buttonLayoutRight` (`ButtonLayoutRight`), verbatim |
| +13 | Button layout orientation: `DisplayOptions.buttonLayoutOrientation` (`ButtonLayoutOrientation`), verbatim |
| +14..15 | Grid width: the highest light grid X, plus one; 0 when there are no lights |
| +16..17 | Grid height, likewise |
| +18..19 | Profiles: page 9's total |
| +20..21 | Controls: page 10's total |
| +22..23 | Lit controls |
| +24..25 | Unlit controls |
| +26..27 | Lights: page 12's total |
| +28..29 | Animations: page 13's total |

Changes:

| Off | Field |
|---|---|
| +0..7 | Change counters of pages 8 to 15, 8-bit each (below) |

Reactive LEDs:

| Off | Field |
|---|---|
| +0..1 | Reactive LEDs: page 14's total |

A host should size its frame buffer from the extent. The extent is not the sum
of the lights' LED counts, since a chain can have gaps. LEDs from the extent up
to the limit can be staged but are never shown. The lit and unlit counts come
from the same walk as the Controls records and carry the same token.

The button layouts are the ones the board's display draws, set by the board's
configuration or its user. Page 3 names them. The orientation says
where the display draws them, each in one half of the display: 0 each in its
own half, 1 southpaw, each in the other half and flipped left to right within
it, and 2 switched, each in the other half. A host that draws the display's
layouts needs it. It changes only the display: the light positions (Grid) do
not follow it. The layouts hint at the board's shape,
such as a stick, an all-button layout, a dance pad or a drum. A host can use
them to draw or describe the board and should not depend on them. A board
without a display still carries its configuration's values.

A change counter steps, 255 back to 0, when the board finds that anything its
page reports has changed. Page 8's counter covers its Summary and Reactive LEDs
groups.

- A counter steps only when the state token changes, and once however much of
  its page changed since the token before.
- A page the board does not have keeps counter 0.
- A read steps no counter.
- The counters start at 0 with each boot. The same configuration still gives
  the same token, so a cached page and its counter are good for one connection
  only.

After the state token changes, a host reads again the cached pages with a
counter that differs from the one it read with its copy. It needs no read
while the token is the one it holds.

Positions are cells of GP2040-CE's LED layout **grid**, as the web
configurator's LED Configuration page shows it. Cell (0,0) is at the top left,
X runs right and Y runs down, and the cells are square. Positions give the
lights' arrangement, not distances. Where a board's configuration gives only
per-button LED indexes, GP2040-CE approximates the grid from the button layout.
Nothing reports which boards those are, since the user can edit either grid
afterwards.

**Page 9 - Profiles**, one 18-byte record per input profile, in profile order.
Input profiles are GP2040-CE's button mappings. Profile 1 is the base mapping,
and each other profile remaps the pins and has its own keyboard mapping.

| Off | Field |
|---|---|
| +0 | Profile number, as GP2040-CE numbers them |
| +1 | Flags: bit 0 enabled; rest zero |
| +2..17 | Label, up to 16 bytes, NUL-padded |

Every defined profile is listed, enabled or not. Profile 1 is always enabled.
`SET_PROFILE` selects one and State `+2` shows the active one. The Controls,
Keyboard mapping and Lights pages report the active profile's mappings. Add-on
inputs have one mapping for every profile.

**Page 10 - Controls**, one record per input with an action greater than zero,
lit or not, in key order. An input is a GPIO pin or an add-on input. An add-on
input is a Hall-effect trigger or an I/O-expander pin.

| Bit | Group | Bytes |
|---|---|---|
| 0 | Key, action (signed 16-bit), flags | 4 |
| 1 | Instance, instances (16-bit each) | 4 |
| 2 | Position: first LED (16-bit), grid rectangle | 6 |
| 3 | First light ordinal, light count (16-bit each) | 4 |

All groups make an 18-byte record, two per reply. Bits 0-2 give three per
reply, bits 0 and 1 six, and bit 0 alone twelve.

| Field | Meaning |
|---|---|
| Key | The input (table below). An input carries one action |
| Action | The input's action now, verbatim: a GPIO pin's from the active profile, an add-on input's as its add-on resolves it |
| Flags | Bit 0 duplicated: another control has the same action; bit 1 lit: at least one Lights record carries this key as owner pin; rest zero |
| Instance | This control's place among the controls with its action, from 1, in key order |
| Instances | How many controls have this action, lit or not; 1 when not duplicated |
| First LED | The first LED of the control's first light; 0xFFFF when unlit |
| Grid rectangle | Min X, min Y, max X, max Y of the control's lights (Grid, under page 8), 8-bit each; a point for one light. Valid when lit (flag bit 1); zero otherwise |
| First light ordinal | The lowest ordinal among those lights; 0xFFFF when unlit |
| Light count | How many lights carry this key as owner pin |

| Key | Input |
|---|---|
| 0-47 | GPIO pin, by number, below the chip's GPIO count |
| 0x80-0x9F | Hall-effect trigger n = key - 0x80: `HETriggerOptions.triggers[n]` |
| 0xC0-0xCF | PCF8575 pin n = key - 0xC0: `PCF8575Options.pins[n]` |

Other keys are free or reserved (Number spaces). A host must treat a key it
does not know as a control it cannot name.

- A GPIO pin's action comes from the active profile.
- An add-on input's action comes from its add-on and not from the profile. The
  state token changes whenever it does. The input is listed while its add-on
  runs.
- The Hall Effect Trigger add-on runs while enabled, with `muxChannels` 1, 4,
  8 or 16. It reads `muxChannels` triggers on each mux it scans that has an ADC
  pin, 32 at most. Only those triggers are listed, and none under another
  `muxChannels`.
- The PCF8575 add-on runs when it is enabled and its chip is found on I2C at
  boot. An expander pin set as an output mirrors a button and is not an input.
- A light follows a GPIO pin or a Hall-effect trigger. An I/O-expander
  control is never lit and has no position.

A control has a position when it is lit, through its lights, and only then. The
rectangle covers all of them, so the Controls page alone says where every lit
control sits. A control's lights need not be consecutive. Where the count
exceeds one, the Lights page has each one by owner pin. Instances above 1 is
the same fact as flag bit 0. The numbering holds while the state token is
unchanged.

`NONE`, `RESERVED` and `ASSIGNED_TO_ADDON` are not greater than zero, so I2C,
USB-host and LED-data pins never appear. Modifiers and alternate-direction
actions appear, with the action verbatim. A host filters on the actions it
uses. A control absent from this page does not exist, so a host can configure
its inputs from this page alone. The page comes from the pin map and the add-on
settings, so a board with no lights still lists every control, unlit and
without a position.

**Page 11 - Keyboard mapping**, one record per button of the Keyboard input
mode's mapping (`KeyboardMapping`), in `KeyboardMapping` field order, from the
active profile. The records' actions and total are fixed for the firmware, and
only their codes and flags change. Page 8 does not count them. Each reply gives
the total.

| Bit | Group | Bytes |
|---|---|---|
| 0 | Action (signed 16-bit), code | 3 |
| 1 | Flags | 1 |

All groups make a 4-byte record, twelve per reply. Bit 0 alone gives 16 per
reply.

| Field | Meaning |
|---|---|
| Action | The `GpioAction` of the button, verbatim: `BUTTON_PRESS_UP` for `keyDpadUp` to `BUTTON_PRESS_E12` for `keyButtonE12` |
| Code | The code the Keyboard input mode and the keyboard interface send for the button, 8-bit, as `KeyboardDriver` presses it. 4-0xE7 a HID keyboard usage (usage page 0x07, the modifiers 0xE0-0xE7 included). 1-3 HID's keyboard error usages, which are not keys. Above 0xE7 a media key where GP2040-CE defines one (`KEYBOARD_MULTIMEDIA_*`) and none otherwise. 0 none |
| Flags | Bit 0 sends key: the keyboard interface sends the button's code in place of its controller input in the current D-pad mode (below); rest zero |

Profile 1 has the base mapping and each other profile its own. The page gives
the active profile's codes in every input mode, so a host can read them before
it switches to the Keyboard input mode. A profile switch or
`SET_KEYBOARD_MAPPING` can change them, and the state token with them.

The Keyboard input mode presses the code of each button the gamepad holds
after GP2040-CE's D-pad mode, 4-way mode, axis inversion, SOCD cleaning and
add-ons have run. Field order differs from action order, with L3 and R3 before
A1 and A2. Each action appears at most once, so a host finds the code of a
control's button by joining page 10's action to it, never by ordinal. A
control sends that code while the gamepad holds its button, with these
exceptions.

- `BUTTON_PRESS_UP` to `BUTTON_PRESS_RIGHT` on a GPIO pin or a Hall-effect
  trigger hold their D-pad direction only in `DPAD_MODE_DIGITAL` (State `+9`).
  In the analog modes they move a stick and send no code.
- `DIGITAL_DIRECTION_*` on a GPIO pin holds the D-pad direction of that name in
  every D-pad mode, unless an add-on that runs later sets the D-pad, which no
  page reports.
- `BUTTON_PRESS_DDI_*`, `BUTTON_PRESS_MACRO*` and `CUSTOM_BUTTON_COMBO` on a
  GPIO pin hold the buttons their own settings give, which no page reports.
- A Hall-effect trigger holds the button of any action this page lists. An
  I/O-expander pin holds only the buttons of `BUTTON_PRESS_UP` to
  `BUTTON_PRESS_R3`, the page 11 actions `PCF8575Addon` reads, and holds its
  D-pad directions in every D-pad mode. Other actions on an add-on input hold
  no button this page lists.

The keyboard interface sends a button's code from the same gamepad state, with
the same exceptions, while the button is in the active profile's keyboard
button mask and its code is not 0. In the analog modes it sends no code for
the buttons of `BUTTON_PRESS_UP` to `BUTTON_PRESS_RIGHT`. Their directions stay
on the controller, on the stick or the D-pad as the exceptions above give.

Flag bit 0 marks the buttons the keyboard interface sends. They leave the
controller's input, so a host that reads the controller can tell from the flag
which buttons it will not see.

The flag is clear in every record while the keyboard interface is not present,
in these cases:

- the keyboard interface is disabled
- the input mode is Keyboard
- the input mode is XInput and XInput Keyboard is Off

A profile switch or `SET_KEYBOARD_MAPPING` can change the flag, and the state
token with it. So can a D-pad mode change (State `+9`).

Media keys held together are sent together. A code above 0xE7 that is not a
media key sends nothing. A pending volume step of the Rotary Encoder add-on
sends its volume key with them.

**Page 12 - Lights**, one record per light. A light is one entry of the board's
LED layout, a run of LEDs with a kind and a grid position. A button or turbo
light is tied to a pin. A case or player light takes a palette slot instead. A
light's identity is its record ordinal, which is also its `STAGE` address.

The page is complete whenever the lighting interface exists. A board with no
LED output has no lights (Summary `+26..27` is 0). LEDs at or past the
addressable LED limit (Summary `+2..3`) are never written and not counted in
the extent, so a host must clip a light's LEDs to the limit. An address with
all its lights at or past it is skipped (Staging).

| Bit | Group | Bytes |
|---|---|---|
| 0 | First LED, LED count (16-bit each) | 4 |
| 1 | Kind, flags | 2 |
| 2 | Owner pin, owner action (signed 16-bit) | 3 |
| 3 | Owner instance, owner instances (16-bit each) | 4 |
| 4 | Grid X, grid Y | 2 |
| 5 | Palette slot | 1 |

All groups make a 16-byte record, three per reply. Positions alone (bit 4) give
24 per reply, LED ranges alone (bit 0) 12, and owner, instance and position
(bits 2-4) five.

| Field | Meaning |
|---|---|
| First LED | First LED index on the chain. It is not a key, since two lights can start at the same index |
| LED count | LEDs in this light |
| Kind | See Actions and kinds |
| Flags | Bit 0 duplicated: the owner pin is a control with an action another control also has; rest zero |
| Owner pin | The page 10 key of the input a button or turbo light is tied to, a GPIO pin or a Hall-effect trigger; 0xFF none |
| Owner action | The owner's action as page 10 gives it, verbatim: from the active profile for a GPIO pin, from its add-on for a Hall-effect trigger; 0x8000 none |
| Owner instance, instances | The owning control's instance and instances (Controls group 1); 0 when there is no owner pin or it is not a control |
| Grid X, Y | The light's cell (Grid, under page 8) |
| Palette slot | The light's slot in the animation profile's non-button colour palette (case and player lights); opaque, not unique; 0xFF none |

An owner pin that is not on the Controls page carries no action (`NONE`,
`RESERVED` or `ASSIGNED_TO_ADDON`). The owner action says which. Where a
control owns several lights, several records carry its pin and action, in
ordinal order.

The lights are fixed while the interface exists. A profile switch changes only
the owner action, the owner instances and flag bit 0. After a token change a
host reads groups 1-3 again and keeps the rest.

**Page 13 - Animations**, one record per on-board animation, the board's stored
animation profiles. The ordinal is the `SET_ANIMATION` and
`SET_ANIMATION_SPEED` index.

| Bit | Group | Bytes |
|---|---|---|
| 0 | Flags, effects | 4 |
| 1 | Speeds | 3 |

All groups make a 7-byte record, six per reply. Bit 0 alone gives twelve per
reply, and bit 1 alone sixteen.

| Field | Meaning |
|---|---|
| Flags | Bit 0 enabled; rest zero |
| Idle, pressed and case effect | `AnimationNonPressedEffects`, `AnimationPressedEffects` and `AnimationNonPressedEffects`, verbatim, 8-bit each |
| Idle, pressed and case speed | The speeds the web configurator's LED page shows, as GP2040-CE stores them, 8-bit each; 0 to the Summary's speed steps (`+10`) |

The total is what the board offers, which varies by board and configuration.
Actions and kinds lists the effects.

**Page 14 - Reactive LEDs**, one record per reactive LED. A reactive LED is a
single-colour LED on its own GPIO pin, which the Reactive LED add-on lights as
its button is pressed and released. A reactive LED's identity is its record
ordinal, which is also its `STAGE` address.

The page lists the add-on's LEDs that have a pin, in the add-on's order. It is
complete and fixed whenever the lighting interface exists. A board without the
add-on enabled has no reactive LEDs (Summary Reactive LEDs `+0..1` is 0).

| Bit | Group | Bytes |
|---|---|---|
| 0 | Pin, action (signed 16-bit), flags | 4 |
| 1 | Down mode, up mode | 2 |

All groups make a 6-byte record, eight per reply. Bit 0 alone gives 12 per
reply, and bit 1 alone 24.

| Field | Meaning |
|---|---|
| Pin | The GPIO pin the LED is on |
| Action | The `GpioAction` of the button the LED follows, verbatim |
| Flags | Bit 0 shared: an earlier record's LED is on the same PWM output, and both show this LED's level; rest zero |
| Down mode, up mode | `ReactiveLEDMode`, verbatim, 8-bit each: what the LED shows while its button is pressed and while it is released |

A reactive LED shows its modes unless a live host frame stages it (Staging) or
the lighting report sets it. Page 3 names the modes.

### Actions and kinds

Lights and controls are named by GP2040-CE's own values, reported verbatim.

- An **action** is a control's `GpioAction` (`proto/enums.proto`), signed
  16-bit. An add-on can define values of its own for its inputs. A button or
  turbo light carries the action of the pin it is tied to. A reactive LED
  carries the action of the button it follows.
- A **kind** is a light's `LightType` (`proto/enums.proto`) from the LED
  configuration.

| Action | Control |
|---|---|
| 1-4 | Up, Down, Left, Right |
| 5-8 | B1-B4 |
| 9-12 | L1, R1, L2, R2 |
| 13-14 | S1, S2 |
| 15-16 | A1, A2 |
| 17-18 | L3, R3 |
| 32 | Turbo |
| 41-42 | A3, A4 |
| 43-54 | E1-E12 |

| Kind | Light |
|---|---|
| 0 | Button |
| 1 | Case |
| 2 | Turbo |
| 3-6 | Player LEDs 1-4 |

Page 13's effects are GP2040-CE's own values too, named by page 3. The
idle and case effects are `AnimationNonPressedEffects` values. The pressed
effect is an `AnimationPressedEffects` value.

| Idle or case effect | Animation |
|---|---|
| 0 | Static colour |
| 1-2 | Rainbow: synced, rotating |
| 3-4 | Chase: by index, sequential |
| 5-6 | Chase: circle clockwise, anticlockwise |
| 7-10 | Chase: left to right, right to left, top to bottom, bottom to top |
| 11-15 | Chase, back and forth: by index, sequential, circle, horizontal, vertical |
| 16 | Chase: random |
| 17-18 | Jiggle: one colour, two colours |
| 19 | Rain |

| Pressed effect | Animation |
|---|---|
| 0 | Static colour |
| 1 | Random |
| 2-3 | Jiggle: one colour, two colours |
| 4-5 | Burst, small burst |

Page 14's modes are `ReactiveLEDMode` values, named by page 3.

| Mode | Reactive LED |
|---|---|
| 0-1 | Off, on |
| 2-3 | Fade in, fade out |

The tables list the values today, and page 3 names every one. All are
reported as the running firmware defines them. An action, kind, effect or mode
that GP2040-CE adds later is reported with no protocol change, and such an
action or kind is addressable. A host must treat a kind it does not know as a
plain light. Page 3 names an action, effect or mode it does not know.

An action is not unique. A board can wire two buttons to one action, a second
Up for example, and both lights carry it. Flag bit 0 on the Controls and Lights
records marks such controls and their lights, and the Controls page numbers
them. `STAGE` by action stages every light carrying it, and by reactive LED
action every reactive LED. To colour one light of several, stage it by pin or
by ordinal.

A turbo light is tied to a pin as a button light is, normally the turbo
button's. `STAGE` by action 32 reaches it together with any button light on a
turbo pin. `STAGE` by kind 2 reaches every turbo light, whatever its pin.

### Staging

`STAGE` request:

    [3]  bits 0-3 addressing, bits 4-7 pixel format
    runs, addressing 0-3:     [4..5] first  [6] count  [7..] count x pixel
    entries, addressing 4-15: [4] n  [5..] n x (address, pixel)

| Addressing | Address | Stages |
|---|---|---|
| 0 LED run | First LED index, 16-bit | `count` consecutive LEDs |
| 1 light run | First light ordinal, 16-bit | `count` consecutive lights |
| 4 light | Light ordinal, 16-bit | That light |
| 5 pin | Page 10 key of a GPIO pin or a Hall-effect trigger, 8-bit | Every light with that owner pin in its Lights record |
| 6 action | Action, signed 16-bit | Every light with that owner action in its Lights record |
| 7 kind | Kind, 8-bit | Every light of that kind |
| 8 reactive LED | Reactive LED ordinal, 8-bit | That reactive LED |
| 9 reactive LED action | Action, signed 16-bit | Every reactive LED with that action in its Reactive LEDs record |

A light's pixel goes to every LED of the light. Entries apply in order, so
where lights share an LED the later entry wins. `STAGE` resolves its addresses
to LEDs when it executes. The staged frame holds LED values, so a later profile
switch moves no staged pixel. The token changes then, and the host stages
again.

A reactive LED takes one level from its pixel, the highest of the pixel's
channels. Level 0 is off and 255 is the Reactive LED add-on's full brightness.
A reactive LED is never scaled by the board's brightness. To set a level, a
host sends it in every channel of an RGB pixel. RGB565 cannot carry every
level.

Pixel formats:

| Format | Bytes | Layout |
|---|---|---|
| 0 RGB | 3 | `R, G, B` |
| 1 RGBW | 4 | `R, G, B, W` |
| 2 RGB565 | 2 | 16-bit value: red bits 11-15, green bits 5-10, blue bits 0-4; each widened to 8 bits by repeating its high bits |

Pixels are always sent in the order shown. A pixel format is how a colour
travels and is not an LED type. Every format works on every chain, and the
board converts each pixel to its chain's colour format (Summary `+6`). The
board applies no gamma correction. Pixel values drive the LEDs as its own
animations' values do. `FILL` takes the same pixel formats.

When `CONFIGURE` `[6]` is 1, LED pixels are scaled by the board's brightness as
its animations are. The scale is step x (maximum / steps, rounded down) / 255,
from State `+6` and Summary `+8` and `+9`. When it is 0 they are sent at full
value.

RGBW pixels may be sent to any chain. The W byte renders only on a chain with a
white emitter, as the Summary's flag bit 0 shows.

- On such a chain an RGBW pixel renders as sent, whatever its W, with R, G and
  B on the colour emitters and W on the white one. With the subtractive
  conversion (W = min(R,G,B), RGB reduced by W), each colour lands on the
  emitters that produce it.
- A pixel with no W is any RGB or RGB565 pixel. The board maps its achromatic
  colours (R=G=B) to the white emitter, as it does for the on-board animations.
  Few RGB565 greys widen to R=G=B, so a host sends RGBW to choose the emitters.

`UNSTAGE` takes the same addressing with no pixels, `[3]` bits 4-7 zero:

    runs, addressing 0-3:     [4..5] first  [6] count
    entries, addressing 4-15: [4] n  [5..] n x address

Each LED it reaches becomes as after `CLEAR`, unstaged and off. In overlay
takeover the on-board animation shows there again. Each reactive LED it reaches
shows its modes again, or the lighting report's level when it sets one.

Capacity per report:

| Addressing | RGB | RGBW | RGB565 | `UNSTAGE` |
|---|---|---|---|---|
| LED run, light run | 19 | 14 | 28 | 32 |
| Light, action, reactive LED action | 11 | 9 | 14 | 29 |
| Pin, kind, reactive LED | 14 | 11 | 19 | 32 |

The reply to `STAGE` or `UNSTAGE` sets bit n of the outcome mask when entry n
applied. For a run, bit n is the nth LED or light of the run, and every LED of
a valid LED run applies.

An address is skipped, which is not an error, in these cases:

- no light or reactive LED is behind it, as with an ordinal past its page's
  total or an action, pin or kind none carries
- its lights all lie at or past the addressable limit

The none values, pin 0xFF and action 0x8000, match no light or reactive LED.
Nor does a page 10 I/O-expander key. A skip on an address that used to apply
means the Lights page changed. The state token has changed with it.

The following are invalid arguments, and nothing is staged or unstaged:

- an unknown addressing mode or pixel format
- a count or `n` of 0 or above the capacity
- an LED run reaching past the addressable LED limit (Summary `+2..3`)

For such a run the invalid byte is its first LED when that lies at or past the
limit, and otherwise its count. Every write stays within that limit.

### Events

`SUBSCRIBE` `[3..4]` is an event mask. Bit n enables event n, and event numbers
run 0-15. HLP 1.0 defines event 0, `STATE_CHANGED`.

- The subscription is shared, so `SUBSCRIBE` only adds events. None is enabled
  by default and no command disables one.
- The reply gives the events now enabled.
- A change before the subscription raises no event, so a host must read page 1
  once after subscribing.
- A subscription lasts until the USB session ends (Session state). It is never
  stored, so a host must send `SUBSCRIBE` at every connect. `HELLO` `[45..46]`
  shows the current subscription.
- A change during a USB suspend is sent after resume.

`STATE_CHANGED` (event 0) carries at `[3..63]` what a page 1 reply with mask 0
carries, which is every page 1 group and the current state token.

- The board sends one when any page 1 field or the token changes.
- At most one is pending at a time, and it carries the state at the moment it
  is sent.
- An event is sent only while no reply is waiting, so it delays a reply by at
  most one IN transfer.

Polling page 1 remains supported.

### Keys and joins

| Entity | Key | Appears on | Join |
|---|---|---|---|
| Board | Factory-unique ID | `HELLO` | Bind persistently by it |
| Input mode | `InputMode` | Page 2 records, page 4 target, State `+1`, `SET_INPUT_MODE` | Page 4 target `InputMode` = page 2 `InputMode` |
| Boot hold | Page 4 ordinal | Page 4 records | Page 4 hold action = page 10 action |
| Profile | Profile number | Page 9 records, State `+2`, `SET_PROFILE`, `SET_KEYBOARD_MAPPING` `[3]` | - |
| Control | Page 10 key: GPIO pin or add-on input | Page 10 records, page 12 owner pin, `STAGE` by pin | Page 12 owner pin = page 10 key |
| Keyboard mapping record | Page 11 ordinal, the `KeyboardMapping` field order | Page 11 records, `SET_KEYBOARD_MAPPING` | Page 11 action = page 10 action |
| Light | Page 12 ordinal | `STAGE` light and light run, page 10 first light ordinal | - |
| LED | Chain index | Page 12 first LED and count, page 8 extent, `STAGE` LED run | A light covers its first LED and the `count - 1` after it |
| Animation | Page 13 ordinal | `SET_ANIMATION`, `SET_ANIMATION_SPEED`, page 1 animation index | - |
| Reactive LED | Page 14 ordinal | Page 14 records, `STAGE` reactive LED | Page 14 action = page 10 action |
| Holder | Host token | `CLAIM`, page 1 Holder | - |

An action and a kind are attributes and not keys. Page 11 carries each action
at most once, so a page 10 action finds its keyboard code there, if it has one.
`STAGE` by an action or a kind reaches every light carrying it, and by reactive
LED action every reactive LED carrying it. `UNSTAGE` takes the same addresses.
Player, turbo and case lights are lights, keyed by ordinal. Player and case
lights have no pin. A turbo light is tied to a pin as a button light is, and
joins its control by that pin. An I/O-expander control has no lights. No join
uses a sentinel.
0xFF, 0xFFFF and 0x8000 mean none and never equal a key.

### Number spaces

Every numbered space is grouped by function, with spare numbers in each group.
An addition takes the next free number in its group. A new group takes a
reserved range.

| Space | Groups | Free today |
|---|---|---|
| Request flags, bits 0-7 | 0-3 flags, 4-6 the claim generation | 7 |
| Status, 0-255 | - | 5-255 |
| Claim flags, bits 0-7 | - | 1-7 |
| Commands | `0x01-0x0F` session and discovery, `0x10-0x1F` frame staging, `0x20-0x2F` frame lifecycle, `0x30-0x4F` board features, `0x50-0x6F` reserved for new groups, `0x70-0x7F` privileged management; `0x00` is never a command | `0x06-0x0F`, `0x14-0x1F`, `0x22-0x2F`, `0x35-0x4F`, `0x72-0x7F` |
| `HELLO` reply | `[3..16]` identity, `[17]` limits, `[18..44]` capabilities, `[45..46]` session | `[47..63]` |
| Pages, 0-31 | 0-7 board, 8-15 configuration, 16-23 diagnostics, 24-31 reserved for new groups | 5-7, 15, 16-23 |
| Page 2 categories, 0-255 | - | 5-255 |
| Page 3 enums, 0-255 | - | 11-255 |
| Page 4 kinds, 0-255 | - | 3-255 |
| Field groups, bits 0-15 of each page | In the order of the page's record | After each page's last group |
| Addressing (`STAGE`, `UNSTAGE`), 0-15 | 0-3 runs, 4-15 entries | 2-3, 10-15 |
| Page 10 keys, 0-254 | `0x00-0x7F` GPIO pins, `0x80-0xBF` Hall-effect triggers, `0xC0-0xDF` I/O-expander pins, `0xE0-0xFE` reserved for new groups; `0xFF` is never a key | `0x30-0x7F`, `0xA0-0xBF`, `0xD0-0xDF` |
| Pixel formats, 0-15 | - | 3-15 |
| Events, 0-15 | - | 1-15 |

The bitmaps in `HELLO` cover these ranges.

### Worked examples

Captured from a Haute42 COSMOX (16 LEDs) in XInput mode, with
`Allow Host Lighting apps to change the keyboard mapping` off. Bytes are in hex.
Each report is 64 bytes, and every byte not shown is zero.

`HELLO`:

    request  01 41 00                 HELLO, sequence 0x41, no flags
    reply    81 41 00                 its reply: sequence 0x41, status 0
             47 50 48 4c 01 00        [3..8]   "GPHL", major 1, minor 0
             xx xx xx xx xx xx xx xx  [9..16]  board ID
             10 7f                    [17..18] queue limit 16; flags 0-3 and
                                               the claim generation
             3e 00 0f 00 03 00 0f 00  [19..34] commands 0x01-0x05, 0x10-0x13,
             00 00 00 00 00 00 03 00           0x20-0x21, 0x30-0x33, 0x70-0x71
             1f 7f 00 00              [35..38] pages 0-4 and 8-14
             f3 03 07 00 01 00        [39..44] addressing 0, 1 and 4-9; pixel
                                               formats 0-2; event 0
             00 00                    [45..46] no events enabled

`GET_PAGE` 8, the Summary:

    request  02 42 00                 GET_PAGE, sequence 0x42, no flags
             08 00 00                 [3..5]   page 8, start record 0
             00 00 00 00 00 00        [6..11]  no token check; mask 0, all
    reply    82 42 00                 its reply: sequence 0x42, status 0
             08 00 00 01 00           [3..7]   page 8, start 0, total 1
             01 28 07 00              [8..11]  1 record, stride 40, groups 0-2
             10 00 64 00 28 00        [12..17] LED extent 16, limit 100, 40 Hz
             00 00                    [18..19] GRB, no white channel
             63 0a 0a                 [20..22] brightness maximum 99,
                                               10 steps; 10 speed steps
             1b 1f 00                 [23..25] button layouts 27 and 31, the
                                               board's own, orientation 0
             11 00 09 00              [26..29] grid 17 x 9
             01 00 15 00 10 00 05 00  [30..37] 1 profile; 21 controls, 16 lit
                                               and 5 unlit
             10 00 04 00              [38..41] 16 lights, 4 animations
             00 00 00 00 00 02 00 00  [42..49] change counters, pages 8-15,
                                               page 13's at 2
             00 00                    [50..51] no reactive LEDs
             xx xx xx xx              [60..63] state token

`STAGE` of LEDs 0-3 as red, green, blue and white, published by
`COMMIT_AFTER`:

    request  10 43 01                 STAGE, sequence 0x43, COMMIT_AFTER
             00                       [3]      addressing 0 (LED run), RGB
             00 00 04                 [4..6]   first LED 0, count 4
             ff 00 00 00 ff 00        [7..18]  four pixels
             00 00 ff ff ff ff
    reply    90 43 00                 its reply: sequence 0x43, status 0
             04 00                    [3..4]   4 applied, 0 skipped
             0f 00 00 00              [5..8]   outcome: LEDs 0-3 of the run

The reply is the frame's acknowledgement. The four LEDs are staged, the
frame is published, and a takeover starts when none is live.

`STAGE` by action, of B1 red and E1 blue, on a board with no E1 light:

    request  10 44 00                 STAGE, sequence 0x44, no flags
             06 02                    [3..4]   addressing 6 (action), RGB; 2
                                               entries
             05 00 ff 00 00           [5..9]   action 5 (B1), red
             2b 00 00 00 ff           [10..14] action 43 (E1), blue
    reply    90 44 00                 its reply: sequence 0x44, status 0
             01 01                    [3..4]   1 applied, 1 skipped
             01 00 00 00              [5..8]   outcome: entry 0 applied

`CLAIM` by an application named Beta while Alpha holds an exclusive claim:

    request  03 45 00                 CLAIM, sequence 0x45, no flags
             00 b2 00 00 00           [3..7]   action 0 (claim), token 0xB2
             42 65 74 61              [8..23]  name "Beta"
             00                       [24]     claim flags: shared
    reply    83 45 00                 its reply: sequence 0x45, status 0
             00 b2 00 00 00           [3..7]   action and token as sent
             a1 00 00 00              [8..11]  the holder's token, 0xA1, not
                                               Beta's. Beta does not hold
             41 6c 70 68 61           [12..27] the holder's name, "Alpha"
             01 02                    [28..29] exclusive; generation 2

Beta then takes over (action 1) and the generation becomes 3. Alpha has not
yet seen the change, and its next frame is refused:

    request  10 46 29                 STAGE, sequence 0x46; COMMIT_AFTER,
                                      HOLDER, generation 2
             00 00 00 01 ff 00 00     [3..9]   LED run: LED 0, red
    reply    90 46 04                 its reply: sequence 0x46, status 4
             b2 00 00 00              [3..6]   the holder's token, 0xB2
             42 65 74 61              [7..22]  the holder's name, "Beta"
             00 03                    [23..24] shared; generation 3

`STATE_CHANGED`, sent when that take over happened:

    event    80 00 00                 event 0, STATE_CHANGED
             01 00 00 01 00           [3..7]   page 1, start 0, total 1
             01 24 07 00              [8..11]  1 record, stride 36, groups 0-2
             00 00 01 02              [12..15] no frame shown; XInput; profile
                                               1; player 2
             00 00 0a 01 0a 00        [16..21] animation 0; brightness step 10;
                                               takeover number 1; saved step
                                               10; digital D-pad mode
             b2 00 00 00              [22..25] the holder's token, 0xB2
             42 65 74 61              [26..41] the holder's name, "Beta"
             00 03                    [42..43] shared; generation 3
             00 d0 07 01              [44..47] whole-frame; 2000 ms; brightness
                                               applied
             xx xx xx xx              [60..63] state token

`GET_PAGE` 12 with a field mask, for the kind and flags of every light:

    request  02 47 00                 GET_PAGE, sequence 0x47, no flags
             0c 00 00                 [3..5]   page 12, start record 0
             00 00 00 00 02 00        [6..11]  no token check; mask: group 1
    reply    82 47 00                 its reply: sequence 0x47, status 0
             0c 00 00 10 00           [3..7]   page 12, start 0, total 16
             10 02 02 00              [8..11]  16 records, stride 2, group 1
             00 00 00 00 00 00 00 01  [12..43] kind 0 (button) and flags of
             00 00 00 00 00 00 00 00           each light. 3, 12, 13 and 15
             00 00 00 00 00 00 00 00           carry flag bit 0, duplicated
             00 01 00 01 00 00 00 01
             xx xx xx xx              [60..63] state token

`GET_PAGE` 9 naming an expected token that is no longer current:

    request  02 48 00                 GET_PAGE, sequence 0x48, no flags
             09 00 00                 [3..5]   page 9, start record 0
             44 33 22 11 00 00        [6..11]  expected token; mask 0
    reply    82 48 03                 its reply: sequence 0x48, status 3
             09 00 00                 [3..5]   page 9, start 0, as sent
             00 00 00 00 00 00        [6..11]  no total, records or groups
             xx xx xx xx              [60..63] the current state token

## Compatibility and versioning

- The top-level usage is the protocol major version. A 1.x board presents usage
  `0x0001` on usage page `0xFF47`, and a later major presents its own number,
  so a host finds only boards of a major it speaks. `HELLO` `[7]` confirms it.
  A host can tell the user that a board runs another major by matching the
  usage page alone.
- A host must check `HELLO`'s capability bitmaps for what it uses and gate on
  nothing else. The minor version counts additions, for display and support.
  The major version changes only if the report framing or the meaning of a
  `HELLO` byte changes.
- A command ID, page number, field group and HLP-defined value keeps its
  meaning and layout for good. Additions are new commands, pages, field groups,
  request flags, values and trailing fields. A change of meaning or layout
  takes a new ID or page number.
- A field group's width never changes once it ships. Page 1's groups together
  never exceed the 48-byte record area, since `STATE_CHANGED` carries all of
  them.
- Values carried from GP2040-CE are those of the running firmware: actions,
  keyboard codes, kinds, `InputMode`, authentication methods, device types,
  `DpadMode`, colour format, effect IDs, button layouts and their orientation,
  reactive LED modes and reboot targets.
- A host must send unused and reserved bytes and bits as zero. The board
  ignores unknown flag bits, mask bits, bits and bytes a layout marks zero, and
  trailing payload bytes. It zeroes every unused reply byte and bit.
- Additions take free numbers as Number spaces sets out. Bit 7 of `[0]` stays
  the reply flag and `0x80` the event marker.
- An unknown command (0x01-0x7F) returns status `1` and an unknown page status
  `2`. `HELLO`'s bitmaps say in advance which exist, so no host needs to probe.
- The addressable LED limit (Summary `+2..3`, 100 today) follows the render
  pipeline, so raising it needs no protocol change.

## Performance

The LED render loop's rate is the ceiling for visible updates, and the board
renders at 40 Hz today. A host should read the rate from the Summary page
(`+4..5`) and not assume one. A host that streams faster than the board renders
causes no error, and nothing reports it. The extra frames are never shown.

### Input sampling cost

Measured on a Haute42 COSMOX M Ultra (RP2040, 46 LEDs, three reports per frame)
in Generic mode. The input loop was instrumented to report its average pass
time, the input sampling interval, over 100,000 passes. Every build carries the
same instrumentation.

Absolute pass times move by several microseconds between builds as code shifts
in the RP2040's flash cache. Builds of this firmware with the add-on off
measured 26.1 to 32.3 us, and stock upstream 28.8 us. The cost of Host Lighting
is therefore measured against the same build with the add-on off.

| Host Lighting | Input sampling interval | Added |
|---|---|---|
| Add-on off | 32.27 us | - |
| On, no host | 32.70 us | 0.43 us |
| On, a host subscribed to events | 32.88 us | 0.61 us |
| Streaming at 60 fps | 34.08 us | 1.81 us |
| Streaming at 100 fps | 34.41 us | 2.14 us |

At 100 fps the board still samples its inputs about 29 times per 1 ms USB poll.
With the add-on off, the lighting code costs a flag test per pass. The page
tables and the state token are built on the USB core, never on the render path.

### Protocol throughput

Measured on the M Ultra and a 16-LED Haute42 COSMOX in XInput, Keyboard,
Generic and SInput, streaming whole frames as `STAGE` LED runs with `NO_REPLY`
and `COMMIT_AFTER` on the last report. With one frame in flight, the next frame
is sent when the previous one is acknowledged.

| Board | Reports per frame | Round trip, median | 60 fps, frames acknowledged | One frame in flight |
|---|---|---|---|---|
| 46 LEDs | 3 | 2.00 ms | 180 of 180 | 250 frames/s |
| 16 LEDs | 1 | 2.00 ms | 180 of 180 | 500 frames/s |

The 1 ms polling interval of each endpoint sets these figures. A report goes
out at one poll and its reply comes back at the next, so a three-report frame
and its acknowledgement take 4 ms and a one-report frame 2 ms.

## Host implementations

Any application that can read and write HID reports can implement the protocol.
Examples:

- [gp2040ce-hostlighting][tools] is the reference host for HLP, built alongside
  the firmware to show how an application talks to a board. Applications can
  use it as a Python library, installed with
  `pip install gp2040ce-hostlighting`, or read its code as a worked example.
  Its `hlp` app runs on Windows, macOS and Linux with no Python needed. It can
  light a board, show and change its settings, switch the input mode, reboot
  it and check it against this specification.
- [MESH][mesh] (Modern Emulator State Hub) lights a controller to match each
  game's button colours. It reacts to game combos and in-game events with its
  own lighting effects. It can also switch the input mode and reboot the board,
  including into the UF2 bootloader for a firmware update. When the user allows
  it, it can change the keyboard mapping too.
- [hlp-spice2x][spice2x] shows the cabinet lighting of games running under
  spice2x on a GP2040-CE controller's buttons.

[tools]: https://github.com/djGLiTCH/gp2040ce-hostlighting
[mesh]: https://github.com/djGLiTCH/MESH
[spice2x]: https://github.com/djGLiTCH/hlp-spice2x

## Changelog

Versions are the Host Lighting Protocol version `HELLO` reports, not the
GP2040-CE firmware version. A minor version adds capabilities (Compatibility
and versioning).

### v1.0

First release, in GP2040-CE v0.8.0.
