<p align="center">
  <img src="https://github.com/user-attachments/assets/de954dac-edfa-4551-89bd-b109aba07e55" alt="elanpress - Linux fingerprint driver for ASUS VivoBook 16 M1603QA" width="600">
</p>

# Linux fingerprint support for the ASUS VivoBook 16 M1603QA

A minimal [libfprint](https://gitlab.freedesktop.org/libfprint/libfprint) tree
containing the `elanpress` driver configured for the fingerprint sensor in the
**ASUS VivoBook 16 M1603QA** (`VivoBook_ASUSLaptop M1603QA_M1603QA`).

| | |
|---|---|
| **Laptop** | ASUS VivoBook 16 M1603QA |
| **Sensor** | ELAN press-type (touch) fingerprint sensor |
| **USB ID** | `04f3:0903` (`Elan Microelectronics Corp. ELAN:Fingerprint`) |
| **Driver** | `elanpress` |

## What this provides

The sensor in this laptop streams 80×80 raw frames. The `elanpress` driver
captures full frames, stores processed images during enrollment, and matches
with normalized cross-correlation including rotation search. It supports
enroll, verify, and identify, and integrates with `fprintd` and PAM for login,
screen lock, `sudo`, and `su`.

This repository is a stripped libfprint tree: it includes only the `elanpress`
driver, its matching code, and the libfprint core needed to build the shared
library. Other upstream drivers, tests, examples, documentation, and CI files
have been removed.


## Build and install

Install build dependencies using your distribution's package manager. Common
examples:

Debian / Ubuntu / Kali / Linux Mint:

```bash
sudo apt install build-essential meson ninja-build pkg-config \
    libglib2.0-dev libgusb-dev libudev-dev
```

Fedora / RHEL / AlmaLinux / Rocky Linux:

```bash
sudo dnf install gcc meson ninja-build pkgconf-pkg-config \
    glib2-devel libgusb-devel systemd-devel
```

Arch Linux / Manjaro:

```bash
sudo pacman -S base-devel meson ninja pkgconf glib2 libgusb systemd
```

openSUSE / SLES:

```bash
sudo zypper install gcc meson ninja pkg-config \
    glib2-devel libgusb-devel systemd-devel
```

On other distributions, install the equivalent C toolchain, Meson, Ninja,
pkg-config, GLib development files, libgusb development files, and udev
development files.

Build:

```bash
meson setup build
meson compile -C build
```

Install over the distribution `libfprint` so `fprintd` loads this driver. Keep
an existing root shell open while doing this:

```bash
sudo meson install -C build
sudo ldconfig
```

If your distribution uses the systemd hwdb, update it as well:

```bash
sudo systemd-hwdb update
```

Restart `fprintd` if it is already running (use your distribution's service
manager; with systemd):

```bash
sudo systemctl restart fprintd
```

## Use on the VivoBook M1603QA

Install `fprintd` and its PAM integration using your distribution's package
manager:

| Distribution family | Package(s) |
|---|---|
| Debian / Ubuntu / Kali / Mint | `fprintd`, `libpam-fprintd` |
| Fedora / RHEL / AlmaLinux / Rocky Linux | `fprintd`, `fprintd-pam` |
| Arch Linux / Manjaro | `fprintd` |
| openSUSE / SLES | `fprintd`, `fprintd-pam` |

On distributions that split out the PAM module, make sure the package that
provides `pam_fprintd.so` is installed as well.

Then enroll a fingerprint for your user:

```bash
fprintd-enroll
fprintd-verify
```

Enable fingerprint authentication for PAM prompts (login, screen lock, `sudo`,
`su`). On Debian/Ubuntu/Kali/Mint this can be done with:

```bash
sudo pam-auth-update --enable fprintd
```

On Fedora/RHEL-based systems, use `authselect` or enable the fingerprint
provider for PAM. On Arch, openSUSE, and other distributions, add a line such
as the following to the relevant PAM service files under `/etc/pam.d/`:

```text
auth        sufficient    pam_fprintd.so
```

The exact file and stack layout differ per distribution; keep password
authentication as a fallback so a failed sensor read does not lock you out.

### Use the fingerprint sensor instead of a terminal password

Test `sudo` with fingerprint authentication. `sudo -k` clears any cached
password timestamp so the next command must authenticate again:

```bash
sudo -k
sudo true
```

When `Place your right index finger on the fingerprint reader` appears, touch
the sensor. On a match, `sudo` runs the command without asking for a password.

`sudo` authenticates the invoking user, so enroll the fingerprint as your
normal user. For `su -` to root, enroll a fingerprint for root as well:

```bash
sudo fprintd-enroll root
```

Keep password fallback enabled in PAM so a failed sensor read does not lock you
out.

### Stop KWallet from prompting after fingerprint authentication

When a fingerprint scan succeeds there is no password in `PAM_AUTHTOK`. The
optional KDE Wallet PAM module (`pam_kwallet5.so`) then prompts for a wallet
password in its `auth` stage. Depending on the PAM service, this appears as:

- `sudo` or `su` still asking `[sudo] password for localhost:` after a valid
  fingerprint scan.
- The KDE lock screen showing the password input panel (or staying on the lock
  screen) after a valid fingerprint scan until Enter is pressed.

Remove the optional `auth` line for `pam_kwallet5.so` from `common-auth` and
from the KDE lock-screen services (`kde`, `kde-fingerprint` and
`kde-smartcard`). Keep the `session ... pam_kwallet5.so auto_start` lines so
KWallet still starts with the session:

```bash
for f in /etc/pam.d/common-auth /etc/pam.d/kde \
         /etc/pam.d/kde-fingerprint /etc/pam.d/kde-smartcard; do
    sudo cp "$f" "$f.bak"
    sudo sed -i '/^auth[[:space:]]\+optional[[:space:]]\+pam_kwallet5\.so/d' "$f"
done
grep -n 'pam_fprintd\|pam_kwallet5' /etc/pam.d/common-auth \
    /etc/pam.d/kde /etc/pam.d/kde-fingerprint /etc/pam.d/kde-smartcard
sudo -k
sudo true
```

This leaves KWallet's session auto-start and the wallet `auth` lines in
display-manager PAM files such as `/etc/pam.d/sddm` intact, so password login
can still unlock the wallet. The `kde*` files are used by `kscreenlocker`, not
by the login greeter, so removing their `auth` lines stops the lock screen from
prompting for a wallet password after fingerprint authentication. Restore any
file from its `.bak` copy to revert.

## KDE Plasma fingerprint lockscreen patch

The stock KDE Plasma lockscreen can require a mouse movement or Enter press
after a valid fingerprint scan when only the wallpaper is shown. Stock
`onSucceeded()` only calls `Qt.quit()` when `authenticator.hadPrompt` is true;
`pam_fprintd` can authenticate without a text prompt, so the greeter opens
`NoPasswordUnlock.qml` and waits for Enter or a click. The stock greeter can
also stop scanning while the display is off because the interactive
`pam_fprintd` attempt times out after 10 seconds.

This patch makes promptless fingerprint success call `Qt.quit()` immediately and
keeps unattended authentication cycling while the UI is hidden. It preserves
password fallback, `Unlocking failed` notifications, and the grace-lock timer.

Before applying it, remove the optional `pam_kwallet5.so` `auth` lines from the
KDE PAM services as described in the previous section. Otherwise
`pam_kwallet5.so` prompts for a password after a valid fingerprint match and
the lock screen still waits for Enter even with this QML patch.

The fix is installed as a user-level KPackage shell override (tested with
`kscreenlocker` 6.7.4). A ready-to-use copy of the patch is included in this
repository as `kde-lockscreen.patch`.

#### How to apply the lockscreen patch

1. Make sure the `pam_kwallet5.so` `auth` lines are removed from the KDE PAM
   services first, as described in the previous section.

2. Copy the stock shell package as real files, not symlinks:

   ```bash
   mkdir -p ~/.local/share/plasma/shells
   cp -a /usr/share/plasma/shells/org.kde.plasma.desktop \
       ~/.local/share/plasma/shells/org.kde.plasma.desktop
   ```

3. Get the patch. If you are in this repository, use the included file
   `kde-lockscreen.patch`. Otherwise save the unified diff from the block below
   as `kde-lockscreen.patch`, or extract it directly from this README:

   ```bash
   awk '/^```diff$/{f=1;next} /^```$/{if(f)exit} f' \
       README.md > kde-lockscreen.patch
   ```

4. Apply the patch to the user-level shell package:

   ```bash
   patch -p1 -d ~/.local/share/plasma/shells/org.kde.plasma.desktop \
       < kde-lockscreen.patch
   ```

5. Verify that the patched files are in place:

   ```bash
   grep -n 'tryStartAuthentication\|Qt.quit' \
       ~/.local/share/plasma/shells/org.kde.plasma.desktop/contents/lockscreen/LockScreenUi.qml
   ```

   You should see `tryStartAuthentication()` and `Qt.quit()` in `onSucceeded()`.

The next lockscreen instance loads the override. To revert the QML patch:

```bash
rm -rf ~/.local/share/plasma/shells/org.kde.plasma.desktop
```

### Stop light-locker from conflicting on KDE

Some distributions install `light-locker`, whose
`/etc/xdg/autostart/light-locker.desktop` entry also runs under KDE Plasma. It
is redundant with KDE's built-in `kscreenlocker` and may abort with
`session_id is not set`. Mask it at the user level without removing the
package:

```bash
mkdir -p ~/.config/autostart
cat > ~/.config/autostart/light-locker.desktop <<'EOF'
[Desktop Entry]
Type=Application
Name=Screen Locker
Exec=/usr/bin/light-locker
Hidden=true
EOF
systemctl --user daemon-reload
```

<details>
<summary>KDE Plasma lockscreen patch (unified diff)</summary>

```diff
--- a/contents/lockscreen/LockScreenUi.qml
+++ b/contents/lockscreen/LockScreenUi.qml
@@ -36,15 +36,88 @@
         }
     }
 
+    function tryStartAuthentication() {
+        if (authenticator.unlocked || authenticator.state !== 0) {
+            return;
+        }
+        const wait = PasswordSync.nextAttemptAt - Date.now();
+        if (wait > 0) {
+            restartTimer.interval = wait + 50;
+            restartTimer.restart();
+            return;
+        }
+        PasswordSync.autoRestarting = false;
+        authenticator.startAuthenticating();
+    }
+
+    function cancelDrainPrompt() {
+        PasswordSync.drainCancelPending = true;
+        drainCancelTimer.restart();
+    }
+
+    function maintainUnattendedAuthentication() {
+        if (PasswordSync.autoRestarting || authenticator.unlocked) {
+            return;
+        }
+        if (PasswordSync.uiVisibleCount > 0 || PasswordSync.password.length > 0) {
+            return;
+        }
+        if (lockScreenRoot.blockUI || mainBlock.mainPasswordBox.text.length > 0
+                || graceLockTimer.running || Date.now() < PasswordSync.nextAttemptAt) {
+            return;
+        }
+        if (authenticator.state === 0) {
+            tryStartAuthentication();
+            return;
+        }
+        if (PasswordSync.authStartedAt <= 0) {
+            PasswordSync.authStartedAt = Date.now();
+            return;
+        }
+        if (PasswordSync.awaitingPrompt
+                && Date.now() - PasswordSync.authStartedAt >= 10500
+                && (authenticator.prompt.length > 0 || authenticator.promptForSecret.length > 0)) {
+            PasswordSync.awaitingPrompt = false;
+            PasswordSync.autoRestarting = true;
+            PasswordSync.drainCancelPending = false;
+            authenticator.cancel();
+        }
+    }
+
     Kirigami.Theme.inherit: false
     Kirigami.Theme.colorSet: Kirigami.Theme.Complementary
 
     Connections {
         target: authenticator
+        function onStateChanged() {
+            if (authenticator.state === 1) {
+                PasswordSync.authStartedAt = Date.now();
+                PasswordSync.autoRestarting = false;
+                PasswordSync.drainCancelPending = false;
+                PasswordSync.nextAttemptAt = 0;
+            }
+            PasswordSync.awaitingPrompt = false;
+        }
+
+        function onLoginFailedDelayStarted(what, auth, uSecDelay) {
+            const delayMs = Math.ceil(uSecDelay / 1000);
+            if (what === 0 && delayMs > 0) {
+                PasswordSync.nextAttemptAt = Math.max(PasswordSync.nextAttemptAt,
+                                                       Date.now() + delayMs + 100);
+            }
+        }
+
         function onFailed(kind) {
             if (kind != 0) { // if this is coming from the noninteractive authenticators
                 return;
             }
+            PasswordSync.awaitingPrompt = false;
+            if (PasswordSync.autoRestarting) {
+                const delay = Math.max(0, PasswordSync.nextAttemptAt - Date.now()) + 50;
+                restartTimer.interval = delay;
+                restartTimer.restart();
+                return;
+            }
             const msg = i18ndc("plasma_shell_org.kde.plasma.desktop", "@info:status", "Unlocking failed");
             lockScreenUi.handleMessage(msg);
             graceLockTimer.restart();
@@ -53,17 +126,13 @@
         }
 
         function onSucceeded() {
-            if (authenticator.hadPrompt) {
-                Qt.quit();
-            } else {
-                mainStack.replace(null, Qt.resolvedUrl("NoPasswordUnlock.qml"),
-                    {
-                        userListModel: users
-                    },
-                    StackView.Immediate,
-                );
-                mainStack.forceActiveFocus();
-            }
+            PasswordSync.awaitingPrompt = false;
+            PasswordSync.autoRestarting = false;
+            PasswordSync.drainCancelPending = false;
+            PasswordSync.nextAttemptAt = 0;
+            restartTimer.stop();
+            drainCancelTimer.stop();
+            Qt.quit();
         }
 
         function onInfoMessageChanged() {
@@ -75,9 +144,19 @@
         }
 
         function onPromptChanged(msg) {
+            if (PasswordSync.autoRestarting) {
+                cancelDrainPrompt();
+                return;
+            }
+            PasswordSync.awaitingPrompt = true;
             lockScreenUi.handleMessage(authenticator.prompt);
         }
         function onPromptForSecretChanged(msg) {
+            if (PasswordSync.autoRestarting) {
+                cancelDrainPrompt();
+                return;
+            }
+            PasswordSync.awaitingPrompt = true;
             mainBlock.showPassword = false;
             mainBlock.mainPasswordBox.forceActiveFocus();
         }
@@ -125,7 +204,10 @@
         }
         onUiVisibleChanged: {
             if (uiVisible) {
+                PasswordSync.uiVisibleCount += 1;
                 Window.window.requestActivate();
+            } else {
+                PasswordSync.uiVisibleCount = Math.max(0, PasswordSync.uiVisibleCount - 1);
             }
 
             if (blockUI) {
@@ -133,7 +215,7 @@
             } else if (uiVisible) {
                 fadeoutTimer.restart();
             }
-            authenticator.startAuthenticating();
+            lockScreenUi.tryStartAuthentication();
         }
         onBlockUIChanged: {
             if (blockUI) {
@@ -181,7 +263,48 @@
             interval: 3000
             onTriggered: {
                 root.clearPassword();
-                authenticator.startAuthenticating();
+                lockScreenUi.tryStartAuthentication();
+            }
+        }
+
+        Timer {
+            id: keepAuthAliveTimer
+            interval: 500
+            repeat: true
+            running: !authenticator.unlocked
+                     && PasswordSync.uiVisibleCount === 0
+                     && PasswordSync.password.length === 0
+                     && mainBlock.mainPasswordBox.text.length === 0
+                     && !lockScreenRoot.blockUI
+            onTriggered: lockScreenUi.maintainUnattendedAuthentication()
+        }
+
+        Timer {
+            id: restartTimer
+            interval: 50
+            repeat: false
+            onTriggered: lockScreenUi.tryStartAuthentication()
+        }
+
+        Timer {
+            id: drainCancelTimer
+            interval: 0
+            repeat: false
+            onTriggered: {
+                if (!PasswordSync.drainCancelPending) {
+                    return;
+                }
+                PasswordSync.drainCancelPending = false;
+                if (PasswordSync.autoRestarting && !authenticator.unlocked
+                        && authenticator.state === 1) {
+                    authenticator.cancel();
+                }
+            }
+        }
+
+        Component.onDestruction: {
+            if (uiVisible) {
+                PasswordSync.uiVisibleCount = Math.max(0, PasswordSync.uiVisibleCount - 1);
             }
         }
 
@@ -194,7 +317,10 @@
             duration: Kirigami.Units.veryLongDuration * 2
         }
 
-        Component.onCompleted: launchAnimation.start();
+        Component.onCompleted: {
+            launchAnimation.start();
+            lockScreenUi.tryStartAuthentication();
+        }
 
         WallpaperFader {
             anchors.fill: parent
@@ -291,6 +417,7 @@
                 }
 
                 onPasswordResult: password => {
+                    PasswordSync.awaitingPrompt = false;
                     authenticator.respond(password)
                 }
 
--- a/contents/lockscreen/PasswordSync.qml
+++ b/contents/lockscreen/PasswordSync.qml
@@ -10,4 +10,11 @@
 
 QtObject {
     property string password
+
+    property int uiVisibleCount: 0
+    property bool awaitingPrompt: false
+    property bool autoRestarting: false
+    property bool drainCancelPending: false
+    property double authStartedAt: 0
+    property double nextAttemptAt: 0
 }
```

</details>

## Driver tuning

Optional environment variables for this sensor:

- `FP_ELANPRESS_THRESHOLD` - match threshold (default `0.95` for `04f3:0903`)
- `FP_ELANPRESS_SCORE_MODE` - 0 peak NCC, 1 peak − sidelobe, 2 peak / sidelobe,
  3 peak × peak / sidelobe (default `3` for `04f3:0903`)
- `FP_ELANPRESS_ENROLL_STAGES` - enrollment touches (default `40`)
- `FP_ELANPRESS_IMAGES_PER_TOUCH` - images kept per enrollment touch
- `FP_ELANPRESS_ROT_RANGE`, `FP_ELANPRESS_ROT_STEP` - rotation search bounds
- `FP_ELANPRESS_DUMP_DIR` - directory for raw/processed frame dumps
- `FP_ELANPRESS_SIMD` - `sse2`, `avx2`, or `avx512`

## Supported hardware

The driver registers these ELAN press-type USB fingerprint sensors:

| USB ID | Framebuffer | Known laptop / notes |
|---|---|---|
| `04f3:0903` | 80×80 | ASUS VivoBook 16 M1603QA |
| `04f3:0c3d` | 64×88 | ELAN press-type sensor |
| `04f3:0c4b` | 80×80 | ELAN press-type sensor |
| `04f3:0c4d` | 150×52 | ELAN press-type sensor |
| `04f3:0c63` | 80×80 | ELAN press-type sensor |
| `04f3:0c6e` | 150×52 | Lenovo IdeaPad 5 14ITL05 |

Check the USB ID of your fingerprint sensor with:

```bash
lsusb | grep -i 04f3
```

## License

LGPL-2.1-or-later. See `COPYING`.
