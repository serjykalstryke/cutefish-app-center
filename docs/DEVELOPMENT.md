# Building and testing Cutefish App Center

Use Debian 13 on amd64 or arm64 with the
[Cutefish APT repository](https://github.com/cutefishos/packaging#apt-repository)
configured. The `cutefish-toolkit` package includes the headers, shared
libraries, and CMake configuration for the native C++20 interface. Use
the system compiler and run commands from the repository root after cloning.

## Build

```sh
sudo apt update
sudo apt install build-essential cmake git python3 cutefish-toolkit pkg-config \
    libwayland-dev libxkbcommon-dev libegl-dev libgles-dev libsystemd-dev

git clone https://github.com/serjykalstryke/cutefish-app-center.git
cd cutefish-app-center
cmake --preset default -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
```

Use a fresh build directory after changing compilers or updating the toolkit.
If CMake cannot find `CutefishToolkit`, check that
`dpkg -L cutefish-toolkit` lists `CutefishToolkitConfig.cmake`.

To explore the interface in a Cutefish session with sample data and software
operations disabled, run `./build/cutefish-app-center --preview`.

## Build a Debian package

```sh
python3 scripts/package.py build/cutefish-app-center
sudo apt install "./cutefish-app-center_0.8.0_$(dpkg --print-architecture).deb"
sudo apt update
```

The package installs the launcher, file associations, session update monitor,
and Polkit helper for Debian release changes. The final APT refresh loads
catalog metadata and icons.

The packager reads the target architecture from the executable and checks
its runtime dependencies against the installed libraries. Pass `--check-only`
to run these checks without writing a package. The
[packaging workflow](../.github/workflows/packages.yml) builds and installs
the package on a native runner for each architecture.

For a direct development install, `sudo cmake --install build` copies the
files into the configured prefix. You’ll need to install dependencies yourself.
Use the `.deb` if you want APT to track and remove installed files.

## Run from the checkout

If you installed the package above, APT has already installed its required
runtime dependencies. Otherwise, install them before using the live backend.

```sh
sudo apt install python3-gi libglib2.0-bin packagekit libpackagekit-glib2-18 xdg-utils \
    squashfs-tools util-linux appstream gir1.2-appstream-1.0 \
    gir1.2-flatpak-1.0 apt-config-icons pkexec debian-archive-keyring ca-certificates
sudo apt update
```

In a Cutefish session, run the following command to use the local backend
and branding files. **This mode can change installed software.** Use a
disposable system for installation, update, removal, and repository tests.

```sh
CUTEFISH_APP_CENTER_BACKEND="$PWD/backend/app_center_backend.py" \
CUTEFISH_APP_CENTER_BRANDING="$PWD/data/branding.json" \
./build/cutefish-app-center
```

## Code style

Follow the [C++ formatting rules](../.clang-format) and [editor settings](../.editorconfig).
Use four spaces, Allman braces, and one statement per line. Keep callbacks
short and extract named helpers for complex decisions. Explain ownership or
lifetime constraints when they’re easy to miss. Format changed C++ with
`clang-format` and check the diff for unrelated changes.

## Backend tests

With the build and runtime dependencies above, run the same checks as the
[Debian CI job](../.github/workflows/backend-tests.yml).

```sh
sudo apt install dbus
python3 tests/test_backend.py -v
python3 tests/test_search.py -v
python3 tests/test_details.py -v
python3 tests/test_discover.py -v
python3 tests/test_debian_catalog.py -v
python3 tests/test_catalog_icons.py -v
python3 tests/test_packaging.py -v
python3 tests/test_management.py -v
python3 tests/test_sources.py -v
python3 tests/test_releases.py -v
dbus-run-session -- python3 tests/test_packagekit_protocol.py -v
/usr/bin/python3 tests/test_update_indicator.py -v
```

The protocol and indicator tests use private D-Bus services and do not modify the
system package database. Archive tests use `mksquashfs` and `unsquashfs` from
`squashfs-tools`. CI runs these checks on Debian 13.

## Native tests

Enable the headless test targets in the same build directory. Assertions
remain active in Release builds. Each test uses a private preferences file.

```sh
cmake --preset default -DCMAKE_BUILD_TYPE=Release -DAPP_CENTER_BUILD_NATIVE_TEST=ON
cmake --build build --parallel 2
```

### Tests with sample data

These tests use local fixtures. They exercise the interface without installing
apps or changing the host’s software sources.

```sh
./build/cutefish-app-center-details-smoke
./build/cutefish-app-center-home-smoke
./build/cutefish-app-center-icons-smoke
./build/cutefish-app-center-management-smoke
./build/cutefish-app-center-search-smoke
./build/cutefish-app-center-settings-smoke
./build/cutefish-app-center-sources-smoke
./build/cutefish-app-center-releases-smoke
./build/cutefish-app-center-transaction-smoke
./build/cutefish-app-center-transaction-smoke --fail
./build/cutefish-app-center-permissions-smoke
```

| Test | Coverage | Optional live mode |
| --- | --- | --- |
| `details` | App details, screenshots, and launching | `--live` renders Firefox details |
| `home` | Navigation, categories, file drops, and light and dark themes | `--live` renders Catalog, About, and Install from File |
| `icons` | Delayed artwork, scrolling, and navigation during a request | `--snap` or `--appimage` searches that catalog |
| `management` | Filters, update reviews, cancellation, errors, and history | `--live` renders both inventory views |
| `search` | Grouped results, source selection, and stale requests | `--live` searches for Firefox |
| `settings` | Saved choices, resets, file errors, and concurrent writes | — |
| `sources` | Repository scope, provider setup, and channel reviews | — |
| `releases` | Stable and beta catalogs, cancellation of Debian release changes | — |
| `transaction` | Snap progress, navigation, mutation protection and failure recovery | — |
| `permissions` | Snap permission changes, persistence and authorization recovery | — |

### Tests with the system catalog

The inventory test uses the host’s installed packages and available apps.
It expects `snapd` in the inventory and Brave, Google Chrome, and Firefox
in the Internet category. Install Snap support and configure system-wide
Flathub with a refreshed catalog before running it.

```sh
mkdir -p work outputs
CUTEFISH_APP_CENTER_BACKEND="$PWD/backend/app_center_backend.py" \
./build/cutefish-app-center-native-smoke
```

For a live mode from the table, point the test at the checkout’s backend
the same way. This example saves `outputs/app-details.png`.

```sh
CUTEFISH_APP_CENTER_BACKEND="$PWD/backend/app_center_backend.py" \
./build/cutefish-app-center-details-smoke --live
```

See the [validation notes](VALIDATION.md) for past results and their limits,
and the [contribution guidelines](../CONTRIBUTING.md) before submitting a change.
