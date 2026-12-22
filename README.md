<h1 align="center"><img src="data/org.cutefish.AppCenter.svg" width="88" alt=""><br>Cutefish App Center</h1>

<p align="center">
  Find, install, and update apps on Cutefish OS.<br>
  Search Debian, Flatpak, Snap, and AppImage at once.
</p>

<p align="center">
  <strong><a href="#install">Download</a></strong> ·
  <a href="docs/USAGE.md">User guide</a> ·
  <a href="docs/DEVELOPMENT.md">Build</a> ·
  <a href="CHANGELOG.md">Changelog</a>
</p>

![App Catalog on the Cutefish desktop, with featured apps and eight categories](docs/screenshots/catalog.png)

## Install

App Center [0.7.0][release] runs on Debian 13 with the Cutefish desktop.
Make sure the [Cutefish APT repository][apt] is enabled so APT can install
the native toolkit. Run `dpkg --print-architecture` to pick your download.

| Architecture | Download for Debian 13 |
| --- | --- |
| `amd64` | [64-bit Intel or AMD (.deb)][amd64] |
| `arm64` | [64-bit ARM (.deb)][arm64] |

You can [verify the package](docs/USAGE.md#verify-a-download) with
[SHA256SUMS][checksums]. To install it, open a terminal in the download
folder and run

```sh
arch=$(dpkg --print-architecture)
sudo apt update
sudo apt install \
  "./cutefish-app-center_0.7.0_$arch.deb"
sudo apt update
```

The second `apt update` fetches the Debian app catalog and icons. Open
**Cutefish App Center** from the launcher or run `cutefish-app-center`.

## Choose where an app comes from

When several catalogs offer **Krita**, App Center groups the choices under one
search result. Open **Software source** to compare versions. Select the Flatpak
from Flathub and click **Install** to review the access Krita requests.

| Compare sources | Review access |
| :---: | :---: |
| [![Krita listed once with Debian, Flatpak, Snap, and AppImage choices][sources]][sources] | [![Krita’s Flatpak review showing requested access and the exact build to install][review]][review] |

*Screenshots from App Center 0.7.0 on a Cutefish OS virtual machine (amd64) with live catalogs.*

App Center can remember a different source for each app. Set the default
order in **Settings → Preferences**, or [add Flathub and enable Snap](docs/USAGE.md#enable-flatpak-or-snap)
in **Settings → Software Sources**.

## Manage installed software

- **Installed** shows each installation separately. **Update All** reviews
  updates across sources, including system packages and runtimes hidden by filters.
- **Manage Permissions** lets you review and change supported permissions for
  installed, strictly confined Snap applications.
- **Install from File** accepts local `.deb` packages and AppImages. AppImage
  downloads and updates are manual.
- **Background update checks** can run daily or weekly while you’re signed in.
  They’re off by default. You decide when to apply updates.

See the [user guide](docs/USAGE.md) for shortcuts, update history, and troubleshooting.

## Build from source on Debian 13

The native C++20 interface uses Cutefish Toolkit. A Python backend talks to
the system’s package services. The [development guide](docs/DEVELOPMENT.md)
covers dependencies, building a `.deb`, and running the tests.

[Report an issue](https://github.com/serjykalstryke/cutefish-app-center/issues)
or read the [contribution guidelines](CONTRIBUTING.md) and
[architecture overview](docs/ARCHITECTURE.md).

---

An independent community project by David Stinnett · [BSD 3-Clause License](LICENSE)

[release]: https://github.com/serjykalstryke/cutefish-app-center/releases/tag/v0.7.0
[apt]: https://github.com/cutefishos/packaging#apt-repository
[amd64]: https://github.com/serjykalstryke/cutefish-app-center/releases/download/v0.7.0/cutefish-app-center_0.7.0_amd64.deb
[arm64]: https://github.com/serjykalstryke/cutefish-app-center/releases/download/v0.7.0/cutefish-app-center_0.7.0_arm64.deb
[checksums]: https://github.com/serjykalstryke/cutefish-app-center/releases/download/v0.7.0/SHA256SUMS
[sources]: docs/screenshots/software-sources.png
[review]: docs/screenshots/install-review.png
