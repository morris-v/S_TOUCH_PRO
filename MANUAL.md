# S_TOUCH_PRO user manual

Version V15.0.2. This manual covers every screen and option of the S_TOUCH_PRO WebApp.
In the WebApp and in this manual, **STPro** is short for S_TOUCH_PRO.

**No technical experience needed.** You do not need to know anything about boards or programming: follow the steps in order and everything is explained. If you can set up a new phone, you can do this.

> S_TOUCH_PRO is an independent, non-commercial project. Bose does not in any way endorse, approve of, or sponsor it. Use is subject to the [EULA](EULA.md).
> Bose and SoundTouch are trademarks of Bose Corporation and are named here only to describe compatibility.

## Contents

1. [Before you start](#1-before-you-start)
2. [Install the firmware](#2-install-the-firmware)
3. [First Wi-Fi setup](#3-first-wi-fi-setup)
4. [Open the WebApp](#4-open-the-webapp)
5. [Link Spotify](#5-link-spotify)
6. [Connect your speakers (Native mode)](#6-connect-your-speakers-native-mode)
7. [Main screen](#7-main-screen)
8. [Presets](#8-presets)
9. [Spotify search and playlists](#9-spotify-search-and-playlists)
10. [Internet radio](#10-internet-radio)
11. [Multiroom (Link Node)](#11-multiroom-link-node)
12. [Options and comfort](#12-options-and-comfort)
13. [Settings (gear menu)](#13-settings-gear-menu)
14. [Status light, logs and alerts](#14-status-light-logs-and-alerts)
15. [Updating the firmware](#15-updating-the-firmware)
16. [Troubleshooting](#16-troubleshooting)
17. [Going back to factory](#17-going-back-to-factory)

---

## 1. Before you start

You need:

| Item | Notes |
|---|---|
| ESP32 board | **ESP32-C3 SuperMini** or **ESP32-S3 SuperMini** (4 MB flash). These are the tested boards; see the photos in the [README](README.md#tested-boards). Other boards, such as Seeed Studio XIAO, have not been tested. |
| USB cable | It must carry data, not only power. |
| USB power | Any phone charger. The board stays plugged in all the time. |
| Computer | Chrome or Edge, only for the first install. |
| Wi-Fi | 2.4 GHz. The board and the speakers must be on the same network. |
| Spotify (optional) | Spotify Premium, plus a free app at developer.spotify.com (see section 5). |

No soldering, no wires and no other parts: flash the board once from the web installer, plug it into a USB charger and that is all. See the photos in the [README](README.md#no-soldering-no-wires).

Supported speakers are the SoundTouch family on Wi-Fi (for example SoundTouch 10, 20, 30, Portable, Wave, the SoundTouch Wireless Link adapter and the SoundTouch-based home theatre models). The OLED clock only exists on models with a display.

## 2. Install the firmware

1. Open **https://morris-v.github.io/S_TOUCH_PRO/flash/** in Chrome or Edge on a computer.
2. Choose your board (C3 SuperMini or S3).
3. Plug the board in with the USB cable.
4. Click **CONNECT & INSTALL**, pick the serial port and choose **erase** on a first install.
5. Wait about one minute until the installer says it is done.

If the board is not listed: unplug it, hold the **BOOT** button, plug it in again, release BOOT and retry.

If you prefer to build it yourself, see [Building from source](README.md#building-from-source).

## 3. First Wi-Fi setup

1. Power the board. On first start it creates a Wi-Fi network called **S_TOUCH_PRO_Setup**.
2. Join it from your phone. The setup page opens by itself; if not, go to `http://192.168.4.1`.
3. Pick your home network (2.4 GHz) and type its password.
4. Optional: change the local name (default `soundtouch`, which gives `http://soundtouch.local`).
5. Save. The board restarts and joins your network.

If the board cannot join your network, it opens **S_TOUCH_PRO_Setup** again so you can correct the details.

## 4. Open the WebApp

On any phone or computer on the same network open `http://soundtouch.local`.
If your device does not support `.local` names (some Android phones), open the IP address your router gave to the board. The IP is also shown in **Settings > Direct IP address**, with a copy button.

Tip: add the page to your phone home screen. It then works like an app.

## 5. Link Spotify

Spotify is optional. Radio, presets of other types, alarms and the rest work without it.

### 5.1 Your own Spotify app (recommended)

Do every step. If one is missing, Spotify refuses the link or answers 403 and nothing plays.

1. Go to **developer.spotify.com/dashboard** and sign in with your Spotify account. It must be **Premium**.
2. Click **Create app** and fill in:
   - **App name** and **description**: anything, for example `S_TOUCH_PRO`.
   - **Redirect URI**: `https://morris-v.github.io/S_TOUCH_PRO/callback.html`, exactly, then click **Add**
     (the WebApp shows the same address with a copy button in **Settings > Spotify options**).
   - **Which API/SDKs are you planning to use?**: tick **Web API**.
3. Accept the terms and **Save**.
4. **Required:** open the **User Management** tab of your app and add **your own name and the email of your
   Spotify account**. Add anyone else who will link the same app too (Spotify allows up to 5 users per app in
   development mode). Creating the app does **not** add you automatically: without this step Spotify answers
   **403** when the STPro tries to play.
5. In **Basic Information** copy the **Client ID**.
6. In the WebApp open **Settings > Spotify options > Link Spotify**:
   - paste the **Client ID** (Step 1);
   - leave the **Client Secret** empty: it is not needed (the secure PKCE sign-in is used);
   - click **Save credentials in the ESP32** (Step 3), then **Link Spotify account** (Step 4).
7. Spotify asks you to accept: accept **every** permission (one of them lets the STPro hand your Spotify session
   to the speakers). You come back to the STPro and see a confirmation.

How the sign-in works: Spotify sends a one-time code to the bridge page on GitHub Pages. That page only forwards the code to your STPro on your home network (its address travels inside the sign-in request). Your STPro exchanges the code with Spotify directly and keeps the tokens in its own memory. Nothing is stored on GitHub.

Notes:

- The phone or computer you use for the sign-in must be on the same Wi-Fi as the STPro.
- A Spotify app in development mode accepts up to **5 users** (Spotify's limit since March 2026) that you add in its **User management** page. Your own account always works.

### 5.2 Unlink

**Settings > Spotify options > Unlink Spotify account** removes the tokens from the STPro.

## 6. Connect your speakers (Native mode)

S_TOUCH_PRO works by letting each speaker behave as it did when its cloud service was online. The STPro acts as the speaker's server on your local network; the speaker then plays its native presets and its own Spotify by itself.

The **Mode & speakers** section of the settings shows one line per speaker, with a colour:

| Colour | Meaning |
|---|---|
| 🟡 | Native mode ready: the speaker points to the STPro and has its own Spotify. |
| 🔵 | Connected to the STPro (plain IP form, or without its own Spotify yet). |
| 🟠 | Points to an old IP of the STPro. Use **Re-point**. |
| ⚪ | Still on the factory cloud address. |

Actions per speaker:

- **Re-point**: points the speaker to this STPro. Its account is not changed. The speaker restarts once (~90 s).
- **Prepare**: pairs the speaker with the house account and points it to the STPro. If any speaker still has its original account, the STPro adopts that account and gives it to the others; otherwise it uses its own. The speaker restarts (~1 min) and has its own Spotify about two minutes later. A confirmation warns you when a speaker's original account would be replaced.
- **Factory**: points the speaker back to the factory cloud address. Without the STPro its Spotify/radio presets and alarm will not play.

Options in this section:

- **Speakers use the STPro as their server**: when on, the STPro points each speaker to itself, one at a time and only while it is in standby. If the router gives the STPro a new IP, it re-points the speakers automatically too. When off, it returns all speakers to the factory address.
- **Network police**: after a modem restart or Wi-Fi drop, the STPro waits for a stable network (~2.5 min) before acting.

What changes in the speaker: only the address of its server. It goes from the Bose cloud to the STPro on your home network (`s.t@<STPro IP>`), 100% local. There is nothing else to choose or configure.

### New or factory-reset speakers

**A speaker that is already on your home Wi-Fi needs nothing**: the STPro finds it and sets it up automatically.

A new or factory-reset speaker must first join your Wi-Fi. You can do it with the original **Bose SoundTouch app**, as always, or from the STPro:

**Mode & speakers > New or reset speaker > Scan for speakers in setup mode**:

1. Factory-reset the speaker (see [section 17](#17-going-back-to-factory)). It starts its own setup Wi-Fi.
2. Click **Scan**. The speaker appears in the list. Optionally type a name.
3. Click **Set up**. The STPro joins the speaker network, gives it a language and your Wi-Fi, comes back home, names it, pairs it and points it to itself.
4. During this (~2 min) the STPro is off your network. Progress is shown in the list and in the log.

The older manual wizard (**Wizard: add new speaker**) is still available for speakers set up with a phone.

## 7. Main screen

From top to bottom:

- **Speaker selector**: the speaker you control. The list is found automatically (SSDP); opening the WebApp, or coming back to it, also starts a search. A speaker that is unplugged leaves the list after a short while and returns by itself when it is back. If it is the selected one, it stays in grey until you choose another.
- **Power** button (⏻): turns the selected speaker on or off.
- **Now playing**: cover, title, artist and source. A ⏰ badge appears when that speaker has an alarm on; tap it to see or change the alarm.
- **Playback**: previous, play/pause, next, shuffle and repeat (Spotify), and a time bar you can hide.
- **Volume**: − / + steps.
- **Sources**: Spotify, Radio, Bluetooth and AUX. The active source is lit.
- **Physical presets (1–6)** and, if enabled, **Extra presets (11–66)**. The extra presets exist only in the WebApp, not on the speaker buttons.
- **SET** button: save mode for presets (see section 8).
- **Spotify search** and **My playlists**.
- **Link Node** panel: multiroom zones (hidden automatically with only one speaker). Tap its title to move the music to another speaker (see section 11).
- **🎛️ Options & comfort**: sleep timer, alarm, clock, safe volume, bass and Bluetooth.
- **⚙ Settings**.

## 8. Presets

### Physical presets 1–6

These are the speaker's own buttons. In Native mode they are stored **natively** in the speaker, which plays them by itself, even if the WebApp is closed.

The six presets are **one set for the whole house**, exactly as in the original cloud era: every speaker of the same account shares the same six presets. Save a preset on one speaker and all the others get it.

### Saving a preset

- **From the speaker**: while something plays (Spotify or radio), hold a preset button for **3 s** until the beep. It is saved there and copied to the other speakers of the same account. A speaker that was off gets it when it comes back.
- **From the WebApp**: hold **SET** for 1 s until it turns red, then tap the preset to save into. The speaker beeps to confirm.
- **From search, playlists or radio**: use the save buttons in those lists (section 9 and 10).

Spotify presets always belong to the Spotify account linked to the STPro. If someone plays music on a speaker from a **different** Spotify account (with Spotify Connect) and you save it **from the WebApp**, the playlist is saved under the STPro account. A long press on the speaker only saves Spotify music from the linked account.

### Extra presets 11–66

Six more presets that live only in the WebApp (the speaker buttons only have 1–6). Turn them on in **Settings > Extra presets**. They can be enabled for all speakers or per speaker (*Same as general / On / Off*).

## 9. Spotify search and playlists

- **🔎 Search** finds tracks and playlists. Tap a result to play it on the selected speaker, or save it to a preset.
- **My playlists** lists your playlists (yours are marked *Created by you*). Open one to see its tracks; *Load more* pages through long lists.
- Playlist names on presets are taken from Spotify, so a preset shows the real playlist name.

## 10. Internet radio

Open **Radio** from the sources:

- **Global radio (12 slots)**: pick a country or region and get twelve popular stations, or type a search (genre, name, city). Station data comes from the open Radio-Browser.info catalogue.
- Tap a station to play it. Use the preset buttons in the list to save it to a preset.
- **Radio by URL (custom preset)**: type a name, a stream URL and, optionally, a logo URL, choose a preset and save. Use `http://` streams (MP3/AAC) when possible; some speakers cannot open `https://` streams.

Radios are saved as **native** radio presets when the speaker accepts them, so the speaker plays them by itself. Otherwise the STPro sends the stream with UPnP.

## 11. Multiroom (Link Node)

The **Link Node** panel groups speakers into a zone:

- The first speaker you tap is the master; tap others to add or remove them.
- If a slave switches to Bluetooth or AUX it leaves the zone cleanly; if the master does, the zone is dissolved.
- A slave that drops because of a short Wi-Fi glitch is re-joined automatically.
- Turning the master off turns the zone off.
- While a zone lasts, the speaker power saving is turned off on the slaves and restored afterwards.

**Settings > Multiroom & Link Node > Link Node panel**: *Automatic* (hidden with only one speaker), *Always visible* or *Always hidden*.

### Move the music to another speaker (TRANSFER_NODE_)

1. Select the speaker that is playing.
2. Tap the **LINK_NODE_** title. It changes to **TRANSFER_NODE_** and the other speakers get an amber frame.
3. Tap the speaker that should continue. It takes over the same track at the same position (or the same radio station), and the first speaker goes to standby.

The transfer takes about 15 seconds; the WebApp does not respond during that time. Tap the title again to go back to **LINK_NODE_** without moving anything. Bluetooth and AUX cannot be transferred, and neither can a speaker that is a slave in a zone. If the panel is set to *Always hidden*, this function is hidden too.

## 12. Options and comfort

Open **🎛️ Options & comfort** on the main screen.

### Sleep timer

Turns the selected speaker off after 15, 30 or 60 minutes. **Cancel timer** stops it.

### Standby OLED clock

Shows the time on the speaker display while in standby (models with a display). The time comes from the STPro.

The **time zone** of the STPro is set here too (it is used by alarms and the speaker clock): pick your zone from the list, or choose *Custom* and type a POSIX TZ string such as `CET-1CEST,M3.5.0,M10.5.0/3`.

### Autonomous alarm

Each speaker can have its own alarm, run by the STPro (no phone needed):

- **Wake-up time** (HH:MM), **preset** to play and **target volume** (25 % to 60 %).
- **Safe ramp**: it starts at 25 % and rises gently to the target.
- **Recurrence**: every day, Monday to Friday, or once (it disables itself).
- **Auto-off if nobody attends it**: 15, 30 or 60 minutes, or never. Touching the speaker (or setting a manual sleep timer) cancels the auto-off.
- **Save & activate**, **Turn off** or **Delete alarm**.

### Acoustic comfort (safe volume)

When a speaker goes to standby, the STPro sets its volume to a safe level (20 % to 40 %), so it never starts too loud.

### Bass control and night mode

*Normal (0 dB)*, *Night (−6 dB)* or *Min (−9 dB)* on speakers that support bass adjustment.

### Bluetooth

- **Pair** puts the speaker in pairing mode (blinking blue light) without touching its button.
- **Clear paired** forgets every phone stored in the speaker.

## 13. Settings (gear menu)

| Section | What it does |
|---|---|
| **Direct IP address / Local domain** | Shows the STPro IP (with copy) and its `.local` name (with edit). |
| **Manual & guide** | Short built-in guide. |
| **Spotify options** | Section 5. Shows the Redirect URI to copy into your Spotify app. |
| **Extra presets (11–66)** | Section 8. |
| **Multiroom & Link Node** | Section 11. |
| **Mode & speakers** | Section 6. |
| **Tools & recovery** | Selected speaker, **Rename speaker**, *Clear the yellow alert automatically after 6 h*, the recovery aid below, speaker power options and **Reboot speaker**. |
| **Network speakers data** | Live list of the speakers found on the network (name, IP, MAC, model) and **Rescan network (SSDP)**. |
| **Live ESP32 telemetry** | Free RAM, minimum RAM, Wi-Fi signal, chip temperature, CPU use, flash, uptime and network. **View logs**. |
| **OTA firmware updater** | Section 15. |
| **Wi-Fi network** | Change the Wi-Fi (empty SSID = no change) and the `.local` name. |
| **Factory reset ESP32** | Weekly preventive reboot (Sundays 04:00, postponed while music plays), **Reboot ESP32** (keeps memory) and **Factory reset ESP32** (erases Wi-Fi, presets and Spotify, then opens S_TOUCH_PRO_Setup). |
| **Project credits** | Credits and trademark notice. |

### Speaker power (Tools & recovery)

- **STPro auto-off**: turns a speaker off when it stays on without playing for the chosen time.
- **Speaker power saving**: the speaker's own power-saving setting, as in the original app.

### Recovery aid (Tools & recovery)

- **Revive silent preset (zombie)**: if a Spotify preset is still silent after ~14 s (typical after a power cut or router restart), the STPro hands the Spotify session to the speaker again and plays it.

## 14. Status light, logs and alerts

The bar at the top of **Live ESP32 telemetry** is a traffic light:

- 🟢 everything is fine;
- 🟡 an aid acted or a problem fixed itself (cleared automatically after 6 h if enabled);
- 🔴 something failed and needs a look (stays until you clear it).

Tap the bar to open the log page (`/logs`): system log, activity log (who pressed what, from where) and preset log (each preset, its result: *PLAYED*, *PLAYED LATE*, *NO AUDIO*, *OFF*...). **Clear alert** resets the light; the log itself is kept. Check the log before clearing.

💡 suggestions appear when the STPro detects something you can improve, for example turning on *Revive silent preset*.

## 15. Updating the firmware

- **From the WebApp**: **Settings > OTA firmware updater**, choose the new `.bin` and **Install firmware**. Use the normal app binary (`S_TOUCH_PRO.ino.bin` from a build), not the merged one.
- **Emergency page**: `http://soundtouch.local/update` (or the IP) works even if the WebApp does not load.
- **From the web installer**: section 2. Without *erase*, your settings are kept.

## 16. Troubleshooting

| Problem | What to try |
|---|---|
| `soundtouch.local` does not open | Use the IP address (router list or Settings). Some Android phones do not resolve `.local`. |
| I cannot find the board's IP / I need to see what it is doing | Connect the board to a computer with a USB data cable and open a serial monitor at **115200** baud (Arduino IDE *Serial Monitor*, PuTTY...). The board logs everything from boot, including `Local IP` and the Wi-Fi it joined. |
| The board never shows S_TOUCH_PRO_Setup | Reflash with *erase*. Check the USB power supply. |
| A Spotify preset stays silent | Turn on *Revive silent preset*. If it persists, unplug the speaker for 15 s, plug it in and play anything from the Spotify app for 2 s. |
| The log shows `HTTP 403` when playing Spotify | Your Spotify account is not in the **User Management** tab of your app at developer.spotify.com, or the account is not Premium. Add your name and Spotify email there and link again. |
| A Spotify preset stays in buffering and the speaker never appears in Spotify | The Spotify link is missing the session-handover permission (for example, an old link). **Unlink and link Spotify again**, accepting every permission on the Spotify page. |
| Spotify sign-in says the session expired | Start the sign-in again from the WebApp; each sign-in can be used only once. |
| Spotify sign-in page cannot reach the STPro | The phone must be on the same Wi-Fi as the STPro (not on mobile data). |
| A speaker shows 🟠 | The STPro IP changed. Use **Re-point**, or keep *Speakers use the STPro as their server* on so it is done automatically. Reserving a fixed IP for the STPro in your router avoids it. |
| Wrong alarm time | Set your **time zone** in Options & comfort > Standby OLED clock. |
| Radio does not play | Try an `http://` stream; older speakers may fail with `https://`. |

## 17. Going back to factory

- **One speaker**: **Factory** in *Mode & speakers* points it back to the factory cloud address. Its account is not changed.
- **All speakers**: turn off *Speakers use the STPro as their server*.
- **Speaker factory reset** (erases its Wi-Fi and presets): SoundTouch 10/20/30: hold **1** and **Volume −** for 10 s. Portable: **AUX** and **Volume −**. Wave / ST300: **Volume −** and **Mute**.
- **The STPro itself**: **Settings > Factory reset ESP32**.
