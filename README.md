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

If the fingerprint matches but `sudo` still shows `[sudo] password for
localhost:`, an optional KDE Wallet module (`pam_kwallet5.so`) is asking for a
password to unlock the wallet after fingerprint authentication. Remove its
optional `auth` line from `common-auth`:

```bash
sudo cp /etc/pam.d/common-auth /etc/pam.d/common-auth.bak
sudo sed -i '/^auth[[:space:]]\+optional[[:space:]]\+pam_kwallet5\.so/d' /etc/pam.d/common-auth
```

Then verify again:

```bash
grep -n 'pam_fprintd\|pam_kwallet5' /etc/pam.d/common-auth
sudo -k
sudo true
```

This keeps KWallet's session auto-start and the wallet `auth` lines in
graphical display-manager PAM files such as `/etc/pam.d/sddm` and
`/etc/pam.d/kde`.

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
