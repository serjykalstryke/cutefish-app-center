# Using Cutefish App Center

[Install App Center](../README.md#install) · [Software sources](SOURCES.md) ·
[Keyboard shortcuts](#keyboard-shortcuts) · [Troubleshooting](#troubleshooting)

## Verify a download

Before installing, save the `.deb` and `SHA256SUMS` from the
[same release](https://github.com/serjykalstryke/cutefish-app-center/releases)
in one folder. Open a terminal there and run

```sh
sha256sum --check --ignore-missing SHA256SUMS
```

Look for your package’s exact filename followed by `OK`. The command skips
the package for the other architecture if you didn’t download it. If your file
is missing from the output or the check fails, download both files again
before continuing.

## Find and install an app

1. Open **Catalog** and search by name or category. Try `Krita` for a specific
   app or `image editors` to compare alternatives.
2. Select a result. When the catalogs identify the same app, **Software source**
   lists its available formats together. Switch sources to see the version,
   publisher, screenshots, and installation status each one provides.
3. Select **Install** to [review the proposed changes](screenshots/install-review.png).
   Check the source and any permissions or dependencies listed. Choose **Cancel**
   to go back or confirm the installation. The desktop may ask for authorization.
4. Open the app from the launcher or use **Open** on its details page. Libraries
   and services without a launcher won’t have an **Open** button.

For AppImages, **Open download page…** opens the AppImageHub listing in
your browser. Follow the publisher’s download link, then
[import the file](#install-a-local-file).

### Enable Flatpak or Snap

Open **Settings → Software Sources**. If support is missing, choose
**Install Flatpak Support** or **Install Snap Support** and review the change.

- **Flatpak** — To add Flathub, choose **Add Flatpak Source… → Flathub (stable)**,
  then **Only my account** or **All users**. Select **Review Source**, check
  the address and scope, then **Apply Source Change**. Use
  **Software → Refresh Flatpak Catalog** in the top bar to load the listings.
- **Snap** — If the service is stopped, select **Start Snap Support**. The
  **Release channel** menu on an app’s details page lists the channels its
  publisher offers. Use **Change Channel** to review a switch for an installed snap.

See [software sources and release channels](SOURCES.md) for custom Flatpak
repositories, beta catalogs, and system-wide Debian repository changes.

### Choose a default source

In **Settings → Preferences**, move your preferred format to the top of
**Preferred application formats**. For example, put Flatpak first for new
apps, then choose Debian just for Krita. With **Remember source choices
between sessions** enabled, App Center remembers that exception.

App Center uses a saved choice when available, then an existing installation,
then your preferred format order. **Use Default Source** clears one app’s
exception. Changing the order leaves installed copies and their update sources
in place. See [how preferences are stored](PREFERENCES.md).

## Install a local file

Drag a trusted `.deb` or AppImage into the window, or open **Install from File**
and select **Choose File…**. Review the proposed changes before confirming.
You can also pass a file path from a terminal.

```sh
cutefish-app-center ~/Downloads/example.deb
cutefish-app-center ~/Downloads/Example.AppImage
```

App Center copies an imported AppImage into your personal library and creates
a launcher. Removing it deletes the managed copy and launcher and keeps the
original download and app data. Check the publisher’s site for updates.

## Manage apps and updates

**Installed** lists each installation separately. If you installed both the
Debian and Flatpak versions of an app, check the source before choosing
**Open**, **Update**, or **Remove**.

1. Choose **Check for Updates** to refresh the configured sources.
2. Select **All software** to include libraries, services, and runtimes.
   Choose **Updates only** to hide entries that are already current.
3. Use **Update** for a single item. **Update All** includes eligible system
   packages, Flatpak runtimes, and Snap components even when a filter hides
   them. Review the full list before selecting **Apply Updates**.

Debian reviews show the changes PackageKit proposes. Flatpak updates include
required runtime changes, but Flatpak installs and removals may omit dependencies
from the preview. Snap resolves supporting components when the operation starts.

### Manage Snap permissions

Open an installed Snap application's details page and select
**Manage Permissions…** to review its supported permissions.

Use the switches to enable or disable access to resources such as
the camera, microphone, home directory, and external storage.
Approve any administrator authorization requested by the desktop.

App Center verifies each change with snapd before displaying the
updated state. Select **Reload** to retrieve the current permissions.

Permission management is available for strictly confined Snaps.
System integration interfaces are excluded from the controls.
Permissions requiring an explicit choice between multiple interface
slots cannot currently be changed through this dialog.

### Snap transaction progress

Individual Snap installations, updates, and removals display progress
while allowing continued catalog navigation. Progress reflects the
active snapd task when measurable information is available.

Other software modifications remain unavailable until the active
transaction finishes. Installed software information is refreshed
after completion.

### Schedule checks

In **Settings → Preferences → Background update checks**, choose **Daily**
or **Weekly**. The default is **Off**. After first installing App Center,
sign out and back in to start the session monitor. It checks while you’re
signed in, even when the window is closed. Checks alone never install updates.
Snap’s own automatic refresh schedule is separate.

Click the update count in the top bar or run `cutefish-app-center --updates`
to see available updates.

### Recover from an interrupted update

Open **Installed → Update History** to see up to 40 recent update attempts made
through App Center for your account. If one source fails, earlier changes
can remain installed and later sources may be skipped. Check which changes
finished and whether you need to restart. Select **Check for Updates** again
to review what still needs attention.

## Keyboard shortcuts

| Action | Shortcut |
| --- | --- |
| Focus search | `Ctrl+F` |
| Return to App Catalog and clear the search | `Alt+Left` |
| Choose a local file | `Ctrl+O` |
| Reload the current view | `Ctrl+R` |
| Open Settings | `Ctrl+,` |
| Quit | `Ctrl+Q` |

## Troubleshooting

**Debian apps or icons are missing.** Run `sudo apt update` after installing
App Center, then reload the catalog. Some repositories don’t publish app
artwork. Try an exact package name if a category search misses a package.

**Update All is unavailable.** Check for updates again and look for a source
error. App Center can show the results it has while another source is
unavailable. Resolve the error in **Settings → Software Sources** and retry.

**An AppImage reports a missing `libfuse.so.2`.** On Debian 13, install
`libfuse2t64` with `sudo apt install libfuse2t64`.

**A local build reports a symbol lookup error after a toolkit update.**
[Rebuild from source](DEVELOPMENT.md#build) in a fresh build directory with
the system compiler, then rebuild and reinstall the package.

For other problems, [report an issue](https://github.com/serjykalstryke/cutefish-app-center/issues).
Include the version from **About**, your desktop and Debian versions, the
software source, and the exact error. Remove personal details from logs first.
