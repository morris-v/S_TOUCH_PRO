# S_TOUCH_PRO

![S_TOUCH_PRO: keep your Bose SoundTouch ecosystem alive. LOCAL FIRST, PRESS & PLAY.](docs/social.png)

**Keep your Bose® SoundTouch® ecosystem alive: your speakers keep working on their own after the end of the cloud service, with a small ESP32 on your home network.**

*Works with Bose® SoundTouch® 10, 20, 30, Portable, Wave, the SoundTouch Wireless Link adapter and other SoundTouch Wi-Fi models. Independent project, not affiliated with Bose Corporation.*

[⚡ Web installer](https://morris-v.github.io/S_TOUCH_PRO/flash/) · [📖 User manual](MANUAL.md) · [🌐 Project page](https://morris-v.github.io/S_TOUCH_PRO/)

> **Independent project.** S_TOUCH_PRO is an independent, non-commercial project. Bose does not in any way endorse, approve of, or sponsor S_TOUCH_PRO. By using it you accept the [EULA](EULA.md).
> Bose and SoundTouch are trademarks of Bose Corporation. Spotify is a trademark of Spotify AB. They are used only to describe compatibility.
> The official name of this project is **S_TOUCH_PRO** (short form: **STPro**).

---

## What it does

S_TOUCH_PRO is firmware for an ESP32-C3 SuperMini or ESP32-S3 SuperMini board. Once installed and on your Wi-Fi, it gives your speakers back what they used to get from the internet:

- the six **preset buttons**, stored natively in each speaker and shared by the whole house;
- **Spotify** on the speakers' own Spotify module, without a phone;
- **internet radio** (Radio-Browser.info catalogue, custom stream URLs);
- **alarms** per speaker with a gentle volume ramp and auto-off;
- **multiroom** zones, **music transfer** between rooms (TRANSFER_NODE_), sleep timer, standby clock, safe volume, bass, Bluetooth pairing;
- automatic recovery after power cuts, router restarts and IP changes, with a status light and logs;
- a complete, mobile-friendly **WebApp** at `http://soundtouch.local`, with nothing to install;
- full compatibility with the original **Bose® SoundTouch® app**: you can keep using it. Both work side by side, independently, without affecting each other.

Everything runs inside your home network. No account on any server of this project, and no data collection.

### LOCAL FIRST

The whole ecosystem is run from inside your home. The speakers' server, accounts, presets, settings and logs live on the ESP32 on your own network, never on a server outside. There is no project cloud in between: the speakers only go out to the internet to fetch the music itself (Spotify and radio streams), exactly as before.

### PRESS & PLAY

No need to take out your phone, turn on your computer or open Spotify. **Just press & play.**

Your six preset buttons come back to life, just as they used to work: press one and the speaker plays it by itself, at once. And the classic **3 SECONDS TO BEEP & STORE** is back too: hold a preset for 3 seconds while something plays, hear the beep, and it is saved on that button and shared with every speaker in the house.

## See it in action

<table>
<tr>
<td width="50%"><img src="docs/media/preset-button.gif" alt="Pressing a preset button on a SoundTouch speaker; the WebApp follows"><br><b>Press & play.</b> A preset button on the speaker plays at once, and the WebApp follows.</td>
<td width="50%"><img src="docs/media/phone-preset-radio.gif" alt="Choosing a radio preset from the WebApp on a phone"><br><b>From your phone.</b> Choose a preset in the WebApp and the speaker switches to that radio station.</td>
</tr>
<tr>
<td><img src="docs/media/multiroom.gif" alt="Adding a second speaker to a multiroom zone"><br><b>Multiroom.</b> Add a speaker to the zone and both play the same song.</td>
<td><img src="docs/media/spotify-and-stpro.gif" alt="Spotify and the original SoundTouch app next to STPro"><br><b>Side by side.</b> Spotify and the original SoundTouch app keep working next to STPro.</td>
</tr>
<tr>
<td><img src="docs/media/webapp-spotify-radio.gif" alt="Switching from Spotify to a radio preset from the WebApp on a computer"><br><b>From your computer.</b> Switch from Spotify to a radio preset in the WebApp.</td>
<td align="center"><img src="docs/media/webapp-multiroom.png" width="150" alt="The S_TOUCH_PRO WebApp with a multiroom zone: presets, now playing, sources, group volume and the speaker list"><br><b>The WebApp.</b> A multiroom zone of two speakers.</td>
</tr>
</table>

## How it works: the speaker does its own work again

There are two ways to keep these speakers useful once their cloud is gone:

1. **A remote control box.** A device watches the speakers and keeps sending them commands: "play this URL", "switch to that source". It works, but the speakers become dumb receivers. Presets press into the void until the box reacts, everything depends on the box being fast and awake, and things like a preset saved on the speaker itself no longer exist.
2. **Give the speakers their server back.** This is what S_TOUCH_PRO does. A SoundTouch speaker was designed to talk to a server for its account, its presets, its sources and its streaming tokens. S_TOUCH_PRO **is that server, on your local network**. The speaker is pointed to it once, and from then on it behaves exactly as it did in the cloud era:
   - preset buttons are **native**: the speaker plays them by itself, immediately, even if the WebApp is closed;
   - holding a preset for 3 s saves what is playing **on the speaker**, with its beep, and S_TOUCH_PRO copies it to the other speakers of the house;
   - Spotify runs on the speaker's **own** Spotify module with the house account;
   - radio stations are stored as native radio presets.

**S_TOUCH_PRO does not play your music and does not drive the speakers command by command.** Each SoundTouch speaker already knows how to do its job: it has its own built-in Spotify client (Spotify eSDK) and its own internet-radio player. S_TOUCH_PRO gives them back what they used to get from the cloud (account, presets, sources, tokens) and lets them do that work by themselves, as they did before. The audio never passes through the ESP32.

The ESP32 only steps in where it adds value: discovering speakers, re-pointing them if its IP changes, reviving a Spotify session that went silent after a power cut, running alarms, and offering the WebApp.

In more detail:

| Piece | Role |
|---|---|
| Local server (port 80) | Answers the speaker requests that used to go to the cloud: account and device registration, presets, source providers, service availability, streaming tokens. |
| Server address | Each speaker keeps a setting with the address of its server. S_TOUCH_PRO changes **only that setting** (and returns it to the factory value on request). It goes from the Bose cloud to the STPro on your network (`s.t@<ip>`, 100% local, no internet needed). |
| Speaker setup socket (8080) | Used for first setup of new or reset speakers (Wi-Fi, name, account) and to listen to button presses in real time. |
| Spotify Connect (8200) | Hands the Spotify session to the speaker when needed, so its own Spotify module can play. |
| SSDP / UPnP | Speaker discovery; UPnP is the fallback for radio streams a speaker will not take natively. |
| Radar | Polls each speaker gently, detects IP changes, silent presets, offline speakers, and raises the status light. |

### No change to the speakers' firmware

Nothing is flashed or modified on the speakers. S_TOUCH_PRO only uses interfaces that the speakers' factory firmware exposes on the local network, and changes one setting: the address of the server the speaker talks to. That change can be undone at any time from the WebApp (**Factory**), which points the speaker back to the factory address.

### What Bose published

When cloud support ended (May 2026), Bose made the **SoundTouch Web API** documentation and technical specifications public, stating that the goal is to let independent developers create their own SoundTouch-compatible tools and features. See Bose's own notice: [bose.com/soundtouch-end-of-life](https://bose.com/soundtouch-end-of-life).

S_TOUCH_PRO is one of those independent tools. It controls the speakers through that Web API (port 8090). For the server address, first-time setup and the Spotify handover it also uses other local interfaces of the speaker's factory firmware that the published document does not cover. Bose does not in any way endorse, approve of, or sponsor S_TOUCH_PRO.

## What you need

- An **ESP32-C3 SuperMini** or an **ESP32-S3 SuperMini** board (4 MB flash), a USB data cable and a USB charger.

### Tested boards

These are the two boards S_TOUCH_PRO has been tested on. Other boards, such as Seeed Studio XIAO, have not been tested.

<table>
<tr>
<td width="50%"><img src="docs/media/c3-board.jpg" alt="ESP32-C3 SuperMini board"><br><b>ESP32-C3 SuperMini</b> (4 MB flash). The cheapest option.</td>
<td width="50%"><img src="docs/media/s3-supermini.jpg" alt="ESP32-S3 SuperMini board"><br><b>ESP32-S3 SuperMini</b> (4 MB flash, 2 MB PSRAM).</td>
</tr>
</table>

- A computer with **Chrome or Edge** for the first install.
- A **2.4 GHz** Wi-Fi network shared with the speakers.
- For Spotify: **Spotify Premium** and a free Spotify developer app (the manual walks you through it).

### Your own SoundTouch server for a few dollars

**For a few dollars and a try, you can bring your whole Bose® SoundTouch® ecosystem back to life, and more.**

An ESP32-C3 SuperMini costs about **3 to 5 USD** (search for "ESP32-C3 SuperMini" on [AliExpress](https://www.aliexpress.com/w/wholesale-esp32-c3-supermini.html) or [Amazon](https://www.amazon.com/s?k=esp32-c3+supermini); prices vary by store and country). For that you get your own server for your speakers, as Bose ran in the cloud before the shutdown:

- **minimal power use** (well under 1 W, about the same as a phone charger on standby);
- **100% independent**: no PC, no phone and no other device has to stay on;
- **no maintenance**: it starts on its own within seconds after a power cut and picks up where it left off.

### No soldering, no wires

The board needs no wires, no soldering and no other parts. Flash it once from the [web installer](https://morris-v.github.io/S_TOUCH_PRO/flash/), plug it into any USB charger (directly, with a small USB-C adapter as in the photos, or with a short cable) and that is all.

For a cleaner look, put it in a small case: you can 3D-print one from [Thingiverse](https://www.thingiverse.com/search?q=esp32-c3+supermini+case) or buy one on [Amazon](https://www.amazon.com/s?k=esp32-c3+supermini+case) or [AliExpress](https://www.aliexpress.com/w/wholesale-esp32-c3-supermini-case.html).

<table>
<tr>
<td width="25%"><img src="docs/media/c3-board.jpg" alt="The ESP32-C3 SuperMini board, smaller than a coin, with nothing soldered to it"><br><b>The board.</b> Nothing soldered.</td>
<td width="25%"><img src="docs/media/c3-on-charger.jpg" alt="The bare board plugged into a phone charger through a small USB-C adapter"><br><b>On a charger.</b> That is the whole setup.</td>
<td width="25%"><img src="docs/media/c3-case-on-charger.jpg" alt="The board inside a small black 3D-printed case on a phone charger"><br><b>In a case.</b> 3D-printed or bought.</td>
<td width="25%"><img src="docs/media/c3-case-in-wall.jpg" alt="The STPro in its case, plugged into a wall outlet, its red light on"><br><b>Running.</b> Plugged in and forgotten.</td>
</tr>
</table>

## Why is it free?

Like every Bose SoundTouch owner, I was left with speakers that lost their service when the cloud was shut down. With S_TOUCH_PRO I solved it at home: my whole ecosystem works again, just as it did before the shutdown.

The SoundTouch line is discontinued, so the best thing to do with these speakers is to give them back their full use. That is why I share it for free, with everyone who has the same problem I had.

It took several months of work, from version 1.0 to this V15.0, to make the experience as simple as possible: automatic, reliable and ready for any SoundTouch owner. New 15.x versions will come from your reports and suggestions: open an [issue](../../issues) if something fails or could be better.

### No technical experience needed

You do not need to know anything about boards, electronics or programming. Every step is simple and explained: install from the browser with one click, join a Wi-Fi network with your phone and follow the WebApp. If you can set up a new phone, you can do this.

## Quick start

1. **Flash**: open the [web installer](https://morris-v.github.io/S_TOUCH_PRO/flash/), choose your board, click *Connect & install*.
2. **Wi-Fi**: join the `S_TOUCH_PRO_Setup` network with your phone, choose your home Wi-Fi and its password.
3. **Open** `http://soundtouch.local` (or the board IP).
4. **Spotify**: create an app at developer.spotify.com (Premium account) with Redirect URI
   `https://morris-v.github.io/S_TOUCH_PRO/callback.html` and *Web API* ticked, **add your own Spotify email in its
   *User Management* tab** (otherwise Spotify answers 403), then paste its Client ID in *Settings > Spotify options*
   and click *Link*. No Client Secret is needed.
5. **Speakers**: in *Settings > Mode & speakers*, prepare or re-point each speaker (each restarts once).

The full walkthrough is in the [manual](MANUAL.md).

## Spotify sign-in and privacy

Spotify only redirects to an `https://` page, and an ESP32 on your network cannot have one. So this repository hosts a tiny static page, [`docs/callback.html`](docs/callback.html), on GitHub Pages:

1. The WebApp sends you to Spotify. The request carries a one-time `state` that contains your STPro local address and a random value.
2. Spotify returns to `callback.html` with a one-time code. The page checks that the address is a private one (`192.168.x.x`, `10.x.x.x`, `172.16-31.x.x` or `*.local`) and forwards the code straight to your STPro.
3. Your STPro checks the `state`, then exchanges the code **directly with Spotify** (PKCE without secret, or classic with your Client Secret). Tokens stay in the ESP32 memory.

The page has no server side: it stores nothing, logs nothing and loads nothing from third parties. If you fork the project, host your own copy and change `STPRO_OAUTH_REDIRECT` in `firmware/S_TOUCH_PRO/version.h`.

Two sign-in options exist:

- **Your own Spotify app** (always available): Client ID, with or without Client Secret.
- **1-Click** (optional): a build can embed a public Client ID (`STPRO_PUBLIC_SPOTIFY_CLIENT_ID`). Spotify apps in development mode accept only 5 users invited by their owner (Spotify's limit since March 2026), so the official build leaves it empty and the button is hidden.

## Building from source

Requirements: Arduino IDE 2.x or `arduino-cli`, with **esp32 by Espressif Systems 3.3.x** (tested with 3.3.12). No third-party libraries are needed: every library the sketch uses (WiFi, WebServer, HTTPClient, WiFiClientSecure, ESPmDNS, DNSServer, Preferences, Update, mbedTLS, lwIP) comes with the esp32 board package.

| Board | FQBN | Partition scheme |
|---|---|---|
| ESP32-C3 SuperMini | `esp32:esp32:esp32c3` | Minimal SPIFFS (`min_spiffs`), USB CDC On Boot: Enabled |
| ESP32-S3 | `esp32:esp32:esp32s3` | Minimal SPIFFS (`min_spiffs`), USB CDC On Boot: Enabled |

Both boards use **Minimal SPIFFS**: two 1.9 MB app slots, so the firmware can update itself over the air (OTA) from the WebApp. Do not use *Huge APP*: it has a single app slot and OTA updates would fail.

The WebApp is served gzipped from `web_ui_gz.h`, which is generated from `web_ui.h`. Regenerate it after any change to `web_ui.h` or `version.h` (the build stops with a clear error if it is out of date):

```sh
python3 firmware/S_TOUCH_PRO/tools/generate_webui_gz.py      # macOS / Linux / Windows
# or, on Windows: powershell -File firmware/S_TOUCH_PRO/tools/generate_webui_gz.ps1
```

Then build:

```sh
arduino-cli compile --fqbn esp32:esp32:esp32c3:PartitionScheme=min_spiffs,CDCOnBoot=cdc firmware/S_TOUCH_PRO
arduino-cli compile --fqbn esp32:esp32:esp32s3:PartitionScheme=min_spiffs,CDCOnBoot=cdc firmware/S_TOUCH_PRO
```

For the web installer, use the `*.merged.bin` file produced by the build (bootloader, partitions and app in one image, flashed at offset `0x0`). For OTA updates from the WebApp use the plain `S_TOUCH_PRO.ino.bin`.

### Serial log over USB

The firmware prints a detailed log on the board's USB port (115200 baud) from the first moment of boot: Wi-Fi, IP address, speakers found, Spotify, presets and alarms. Open any serial monitor (Arduino IDE, `arduino-cli monitor -p <port>`, PuTTY, screen) to follow it. It is the best place to start when something fails before the WebApp is reachable. To save about 24 KB of flash, build with `STPRO_SERIAL_LOG` set to `0` in `version.h`.

## Repository layout

```
firmware/S_TOUCH_PRO/     Arduino sketch (S_TOUCH_PRO.ino + headers)
  tools/                  WebApp gzip generator (Python and PowerShell)
docs/                     GitHub Pages site
  index.html              Project page
  callback.html           Spotify sign-in bridge
  flash/                  Web installer (ESP Web Tools) and manifests
  firmware/               Ready-to-flash merged binaries (C3 SuperMini, S3)
  media/                  Demo GIFs used in this README
MANUAL.md                 User manual
EULA.md                   End-user license agreement (Bose Web API minimum terms)
```

### A note on the code

S_TOUCH_PRO grew over many versions of testing on real speakers. Some ideas were tried and later left out, and the code may still hold traces of them: functions, settings or endpoints that the WebApp no longer uses (for example, a "presets mode" setting from the time presets could be set per speaker; today the six presets are one set for the whole house, as in the original cloud). They are harmless, and they will be cleaned up over time. Pull requests are welcome.

## Security notes

- The WebApp has no password. Keep the STPro on a trusted home network and do not expose it to the internet.
- Spotify tokens and your Wi-Fi password are stored in the ESP32 flash (NVS). A factory reset of the ESP32 erases them.

## License

[MIT](LICENSE) © 2026 morris-v. You can use, modify and share it freely; please keep the copyright notice and credit the project.

The MIT license covers this project's code only. It grants no rights to the Bose or SoundTouch trademarks. Using the Application with Bose® SoundTouch® products is subject to the [EULA](EULA.md), which includes the minimum terms required by the Bose SoundTouch Web API terms of use.

## Credits

- Developer: [morris-v](https://github.com/morris-v): idea, architecture, testing on real speakers and project direction.
- AI-assisted engineering: Antigravity (Google DeepMind) and Claude (Anthropic).
- The SoundTouch reverse-engineering community, for years of shared research.
- [Radio-Browser.info](https://www.radio-browser.info/), for its open radio catalogue.
- [ESP Web Tools](https://esphome.github.io/esp-web-tools/), used by the web installer.
- With respect to the engineers who designed the SoundTouch speakers: this project exists to keep them playing.

## Grow your SoundTouch ecosystem with STLink

*A separate project · 100% S_TOUCH_PRO compatible*

**All the power of S_TOUCH_PRO, on every speaker with an AUX input.**

That bookshelf speaker, the old stereo in the living room, the amplifier in the garage: with STLink they become SoundTouch speakers. Press a preset and they play. Group them with your SoundTouch 10, 20 and 30, and the whole house plays the same song, in sync.

[STLink](https://github.com/morris-v/STLink) is a DIY SoundTouch Wireless Link built from two small boards: an **ESP32-S3 N16R8** (it must be the N16R8: 16 MB flash and 8 MB PSRAM are required for audio) and a PCM5102A DAC, for a fraction of the original's price. It adds physical buttons the original never had: presets 1-6, POWER, VOL+, VOL- and AUX. And even without S_TOUCH_PRO, it is a Spotify Connect speaker.

<p align="center"><b><a href="https://github.com/morris-v/STLink">Go to the STLink project →</a></b></p>

---

*S_TOUCH_PRO is provided as is, without any warranty. You use it at your own risk. It is not affiliated with Bose Corporation or Spotify AB.*
