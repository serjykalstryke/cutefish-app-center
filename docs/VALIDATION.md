# Validation — November 4, 2026

Built on Debian 13 amd64 against the installed native Cutefish toolkit:
`1.0~git20261102154148.6106b19-1+nordos.snap1`.

## Initial prototype checks

- CMake Release configuration and build with GCC 14.2.0, including the optional native smoke-test target. C++ compilation with `-Wall -Wextra -Wpedantic` produced no diagnostics.
- 15 backend tests: local Debian inspection, AppImage import/remove without execution, retained downloads, duplicate/changed files, invalid IDs, Flatpak scope/ref/branch retention, exact Debian update architecture, provider failure isolation, stale plans, protected Debian removals, classic Snap review, update limits, and transaction locking.
- 2 protocol tests against a private PackageKit D-Bus service using Debian 13's PackageKit 1.3.1 client library. Covered Resolve, InstallPackages/RemovePackages simulation, legacy SetHints, signals, and error propagation. These are protocol tests, not tests of the real APT backend.
- Native headless UI smoke test using actual backend inventory: clicked Installed, received async inventory, typed an installed-software filter, and returned to Discover.
- AppImage desktop Exec escaping checked with the installed Cutefish desktop-entry parser, including spaces, backslashes, quotes, dollar signs, backticks and percent signs.
- Headless screenshot rendered and visually inspected at 1120 × 800. The shared preview image intentionally contains sample entries with operations disabled.
- Live read-only inventory: 880 installed Debian packages and 9 Snap entries. Live Snap catalog query returned results.
- Flatpak CLI availability, remotes and installed inventory checked. Flathub is configured system-wide; no Flatpak apps were installed. Search returned no matches with the current local catalog state.
- Generated Debian package inspected; no maintainer scripts or privileged helper are included. APT installation simulation resolved it with PackageKit and its client library, with no removals.

## Initial prototype limitations

No real application installation, removal, upgrade, repository change or catalog refresh was performed. PackageKit is absent from the host, so its actual APT backend and Polkit flow remain untested. Flatpak/Snap mutations, file chooser interaction, actual AppImage launching, authentication failure and recovery, accessibility and localization need further validation.

PackageKit and build-tool packages used by tests were downloaded and extracted into the working directory, not installed. Test AppImages and Debian fixtures were created in temporary directories. The provided `.deb` declares the missing runtime dependencies.

## 0.1.1 follow-up

- The desktop user confirmed real native Debian and Snap installs with 0.1.0.
- Reproduced the reported Flatpak failure: `remote-info --show-permissions` is
  unsupported by installed Flatpak 1.16.6.
- Corrected it to `remote-info --show-metadata`; a live GIMP install review now
  returns application Context and bus access declarations without modifying
  the installation. An apply regression test checks the exact scoped command.
- Live Flatpak search now filters against actual app refs, excluding GIMP's
  runtime extensions and plugins.
- Live AppImageHub catalog query finds Krita and creates its catalog-page link.
  Tests cover catalog caching, markup cleanup, and URI reconstruction.
- 20 backend regression tests and 2 private PackageKit protocol tests passed.
- Rebuilt the native app and passed the headless inventory/filter/navigation test.
- Original vector store icon compared visually with installed Cutefish icons;
  its rounded light tile, blue shopping bag and app grid match the desktop's
  visual style. Artwork was created for this project, not copied from the theme.
- A real Flatpak install and browser download/import flow still need desktop
  confirmation. No live software changes were made by the development checks.

## 0.1.2 follow-up

- The user confirmed AppImage import and software-menu launch after installing `libfuse2t64`.
- Reproduced the imported-icon issue: the generated launcher used a generic icon.
- Read the Firefox Nightly AppImage's embedded `firefox-nightly.desktop` and 12,392-byte PNG through `unsquashfs`, without executing the image.
- Preserve Name=Firefox Nightly, Comment=Browse the Web, categories and StartupWMClass=Nightly. The source Exec=/opt/firefox-nightly/firefox is deliberately not copied; the launcher retains the managed AppImage path.
- Added real SquashFS fixtures covering artwork import, internal/external symlinks, existing-import repair, oversized artwork, external SVG resources and missing tooling.
- 27 backend tests and 2 private PackageKit protocol tests passed. The protocol tests were run in the Cutefish terminal. A fresh out-of-tree Release build with GCC 14.2.0 and the native headless integration test also passed.
- README now starts with complete source-build instructions and local `.deb` creation; generated packages remain excluded from Git.

## 0.1.3 search follow-up

- 27 existing backend tests, 15 search regression tests and 2 private PackageKit protocol tests passed.
- Search fixtures cover singular/plural category aliases, unfamiliar app names, exact app/package queries, helper filtering, ranking before limits, deterministic ordering, provider errors, AppImage discovery, and unchanged Installed/Updates ordering.
- Flatpak metadata fixtures cover legacy `desktop` components, English fields, categories/keywords and exact available branch/architecture/remote/scope matching. Category candidates absent from available refs are excluded.
- Live `web browsers` search on this system returned browser-focused results including Brave, Firefox, Chromium and Google Chrome. The former results included unrelated apps such as CouchDB and Ascii Patrol. Live searches for Firefox, image editors, text editors and media players also completed without provider errors; measured search completion was about 1.6–1.8 seconds with warm catalogs.
- Built both native targets without compiler diagnostics. The extended headless integration test passed: real inventory/filter navigation, the Web browsers shortcut, ranked results, and Brave/Google Chrome/Firefox presence; chromium-sandbox was absent from browser discovery.
- Search uses existing configured catalogs and read-only provider queries. No application install/removal, repository additions or metadata refresh was needed for these search checks. Catalog categorization remains dependent on publisher metadata; Debian YAML AppStream support is not included.

## 0.1.4 app details and desktop integration

- 27 backend, 15 search, 19 details/artwork/launch and 2 private PackageKit protocol tests passed (63 total).
- Details tests cover English publisher metadata, full descriptions, icon/screenshot selection, offline artwork reuse, invalid artwork bounds, exact Flatpak origin/ref checks, package-owned launchers, managed AppImage launchers, Snap offline fallback and non-launchable catalog entries/services. A real Gio DesktopAppInfo launch runs only a private fixture that writes a temporary marker.
- Built the app and both optional native test targets without compiler diagnostics. Assertions remain enabled for both smoke targets in Release builds.
- Native inventory/search smoke passed with actual providers. The private native details test passed source switching, Open request dispatch, gallery navigation/enlargement, main-menu role registration and top-aligned sidebar geometry; its provider never launches software or changes packages.
- The live native details test rendered actual Firefox metadata, Mozilla publisher information, cached icon and all three catalog screenshots. Live read-only checks also resolved Chromium's installed desktop launcher and fetched VLC's Snap publisher/media metadata.
- An actual Cutefish session displayed the application-name menu and File, View, Software and Help entries in the universal top bar. The sidebar reaches the top of the window; its internal corner radius is zero in the final build.
- Missing publisher fields and screenshots remain source-dependent. Imported AppImages do not gain screenshots unless a source provides them. No real application installation/removal or repository change was needed for these checks.


## 0.2.0 App Center and browsing UI

- Renamed repository, CMake project, executable, backend, environment overrides,
  package, desktop/icon/AppStream identity, paths and documentation. Historical
  copyright notices and explicit upgrade compatibility keep the old name.
- 74 checks passed: 27 backend, 15 search, 19 details/artwork/launch,
  11 Discover/migration and 2 private PackageKit protocol tests.
- Discover fixtures require advertised exact app refs, omit unavailable picks,
  isolate provider errors, support Debian-only fallback and cover all eight
  category mappings. Migration fixtures cover preserved image bytes/artwork,
  original downloads, interrupted moves, duplicate imports, changed archives,
  legacy symlinks and active legacy transactions.
- Release build and all three native smoke tests passed. Native navigation
  covers carousel paging, category search, About author/version, file-drop
  review, return navigation and the retained search/details experience.
- Live read-only Discover resolved six available applications from configured
  catalogs in about 1.1 seconds. Discover, About and Install from File were
  rendered and visually checked with the native toolkit. Fixture tests never
  launch real applications or mutate installed software.
- APT simulation replaces only `cutefish-store` 0.1.4 with
  `cutefish-app-center` 0.2.0 and needs no additional dependencies on this host.
  This simulation and the private transaction tests do not establish a real
  package upgrade or real-library migration; those require desktop validation.


## 0.2.1 Debian artwork before installation

- Added libappstream's OS-only catalog reader for XML/DEP-11 YAML, including
  repository icon caches, names, categories and existing details metadata.
  Flatpak components and installed desktop files are excluded from this pool.
- 81 backend/protocol checks passed, including seven tests that load actual
  DEP-11 fixtures through Debian 13's libappstream 1.0.5. They cover uninstalled
  app icons without network requests, missing artwork, source/package identity,
  unavailable package exclusion, details and PackageKit update identity.
- Release build and the inventory/search, details and home native smoke tests
  passed. The installed UI was inspected showing Debian category results with
  repository artwork for applications that were not installed.
- Installed App Center 0.2.1 with appstream, apt-config-icons and the AppStream
  introspection bindings, then refreshed APT metadata. No applications were
  installed to obtain their icons. The catalog reader found 1,871 desktop
  package records in about 1.1 seconds on this machine.
- Live Debian searches resolved existing cached PNG files for uninstalled GIMP,
  Krita, Inkscape, Firefox ESR and Blender. Search does not fetch full packages
  or remotely download each result's icon; normal APT refreshes maintain the
  catalog and cache. Repositories without app metadata retain generic icons.


## 0.2.2 Snap and AppImage catalog artwork

- Snap and AppImageHub results register source-derived artwork without delaying
  list responses. The native UI separately requests visible-row icons in
  batches of at most 12, with four concurrent loads, and cancels older work on
  search/navigation. Cached artwork is reusable immediately and offline.
- 96 backend/protocol checks passed, including 15 catalog-icon checks covering
  deferred requests, exact snapd icon endpoints, cache reuse, missing/bad images,
  offline fallback, invalid locator requests, provider identity, AppImageHub
  database paths and validated SVG/embedded PNG artwork.
- Native delayed-artwork tests passed navigation during a pending request,
  cancellation, request batch bounds and loading new icons after scrolling.
  Existing inventory/search, details and home native checks also passed.
- Live read-only checks resolved artwork for the uninstalled Firefox Snap and
  AppImage catalog entries for Krita, Inkscape and Obsidian, including compressed
  SVG files. Native Snap/AppImage searches rendered source icons in result rows.
  These checks fetched artwork only, not application binaries.
- Corrected AppImageHub's relative media URLs to its database directory, also
  used by catalog screenshots. Broken or absent source artwork still uses the
  generic icon. Imported AppImages retain their separately extracted artwork.


## 0.2.3 Launch compatibility after toolkit update — November 5, 2026

- Reproduced the installed 0.2.2 binary's unresolved
  `std::ios_base::Init::_S_synced_with_stdio` reference after upgrading to
  `cutefish-toolkit` `1.0~git20261104155126.4cce782-1`.
- The earlier extracted compiler tree had a broken shared-libstdc++ symlink,
  allowing a partial static C++ runtime to enter the executable. That binary
  did not directly require `libstdc++.so.6` and relied on private runtime
  symbols previously exported by the toolkit. No system library replacement
  or toolkit downgrade is needed.
- A fresh Release build with installed `/usr/bin/g++` 14.2.0 links directly to
  `libstdc++.so.6`. `ldd -r` reports no unresolved libraries/symbols; the private
  ios_base variable references are absent. The headless app renders and native
  inventory/search navigation passes against the updated toolkit.
- Packaging now refuses a binary without a direct shared C++ runtime dependency
  or with missing libraries/unresolved runtime symbols. The actual broken
  binary is rejected. Four regression tests compile real ELF fixtures covering
  valid shared linkage, static linkage, a missing shared library and an
  unresolved shared-library symbol.
- All 100 backend/packaging checks and the native home, details and
  asynchronous-icon smoke checks passed. Packaging verifies the
  installed system libraries without development loader overrides.


## 0.3.0 Unified Installed panel and system updates — November 5, 2026

- All 128 Python backend, packaging and protocol tests pass. The three
  PackageKit protocol checks also pass separately under a private D-Bus session,
  including exact multiarchitecture UpdatePackages arguments and restart signals.
- Five native headless checks pass: inventory/search, details, Discover/file
  review, asynchronous icons and unified management. The management fixture
  exercises application filtering, updates-first sorting, separate installations,
  global Update All scope despite filters, protected update/removal controls,
  Cancel, fixture apply, restart notices and an unavailable update source.
  Fixture apply writes a private test marker and never modifies packages.
- Live read-only inventory returned 1,383 installed components and 51 desktop
  applications. Native Installed and All software views rendered with actual
  package metadata and icons, including runtime-only update availability.
- A live whole-system review resolved a Flatpak driver-extension install under
  an already-current parent runtime and a snapd refresh. The Flatpak review
  aborted at ready-pre-auth; installed refs/commits matched before and after.
  No real system, Flatpak or Snap updates were applied during these checks.
- Fresh Release build uses the installed system compiler and current toolkit.
  Packaging runtime checks passed. APT's preview showed one App Center upgrade,
  two new Flatpak bindings/library packages and no removals or unrelated upgrades.
- App Center 0.3.0 and its Flatpak dependencies were installed on the development
  host. Installed executable/backend bytes match the tested build/source, and
  the system libflatpak GI loads without development library overrides. The
  installed app launches, opens the unified panel and completes a refreshed
  update check without source warnings.
- Real multi-provider update failure/recovery and authentication remain to be
  exercised on a disposable machine. Snap dependency changes are resolved by
  snapd at execution; there is no cross-provider rollback or AppImage updater.

## 0.3.1 Application search and source choices — November 6, 2026

- All 142 backend and protocol checks pass. Grouping checks cover shared IDs,
  legacy Chromium launchers, ambiguous names, distinct editions, exact source
  identities and result limits.
- All six native checks pass. The search fixture exercises one card with five
  choices, installed source preference, remembered selection, cancellation of
  outdated details, and actions targeting the selected source.
- Live searches group Firefox across Flatpak, Snap and AppImage, and Chromium
  across Debian, Flatpak and Snap. Firefox ESR and Chrome remain separate
  applications. The native test rendered the live Firefox card.
- The 0.3.1 package passed runtime linkage checks. Its executable and backend
  match the tested build. APT's preview selects only the App Center upgrade.

## 0.3.2 Update All progress and recovery — November 6, 2026

- All 143 automated checks and six native checks pass. The private D-Bus test
  verifies authentication status before the method reply and measured and
  indeterminate progress. Native management checks the close guard, source
  progress, partial completion, skipped sources and restart notice.
- A disposable Debian 13.7 VM ran the backend against real PackageKit, Flatpak
  and snapd services. The first unauthenticated PackageKit attempt failed and
  skipped later sources. Installed versions remained at their starting values.
- In a separate run, Debian packages and a user Flatpak runtime updated before
  snapd denied authorization. The old review was rejected. A fresh review
  contained only the remaining Snap refresh, which completed successfully.
- A final authorized run completed all three sources in one operation. Installed
  state confirmed the Debian test package at 3.0, the expected new Flatpak
  runtime commit, and GNU Hello Snap at revision 42. The Flatpak test exposed
  and verified the fix for reviewing an installed commit as an update target.
- The Debian package passed runtime linkage checks and contains the tested
  executable and backend. APT preview selected the App Center upgrade alone.

## 0.3.3 Debian updates that repeat — November 6, 2026

- Cutefish desktop inspection showed four applications and three system
  components queued for update. PackageKit reported identical installed and
  candidate versions for all seven, and its transaction simulation returned
  zero changes. The patched backend returned zero updates and an empty plan
  against the same system inventory.
- The disposable Debian 13 VM still offered a genuine test package upgrade
  from 3.0 to 4.0. App Center applied it, verified the installed version, and
  cleared it from update inventory.
- All 147 automated checks and six native checks passed. The regressions cover
  Debian version ordering, architecture, empty reviews and service success
  replies that leave the installed version unchanged.
- Installed App Center 0.3.3 on the development host. The Cutefish Installed
  page showed no updates after a fresh source check.


## 0.3.4 Theme-aware interface icons — November 8, 2026

- Replaced fixed-color/theme-name interface artwork with toolkit symbolic
  glyphs that resolve the current text palette each time they paint. Category
  SVGs ship in the executable; application logos retain their original colors.
- All 147 automated checks and six native checks pass. The home check switches
  the same live view light/dark/light and verifies rendered pixels for four
  navigation glyphs, all eight categories and the file-import glyph.
- The live read-only catalog run also passes. Light/dark Discover and import
  screenshots were inspected, including the real Firefox, LibreOffice and VLC
  artwork. Headless theme switching does not change desktop preferences.
- The system-compiler Release build passes runtime linkage verification. The
  0.3.4 Debian package contains the tested executable and unchanged backend.
  APT's preview selects one App Center upgrade with no removals or dependencies.


## 0.3.5 Catalog sections and return navigation — November 8, 2026

- All 147 automated checks and six native checks pass. The expanded home check
  verifies Catalog/App Catalog naming, Internet and Audio & Video section
  headings, preservation through source changes and Reload, and conversion
  to Search Results when the query changes.
- Featured-app and typed searches expose Back, which clears query/source state
  and restores the featured/category page. Alt+Left exercises the same action.
  Returning while a debounce is pending stays on App Catalog after the timer
  would have fired. Existing file review and light/dark icon checks still pass.
- The Release build and Debian package pass runtime linkage checks. A rendered
  category screenshot was inspected with the new heading and Back control.


## 0.3.6 Featured-app headings — November 8, 2026

- All 147 automated checks and six native checks pass. Featured navigation now
  carries the recommendation's display name separately from its search query.
- The home fixture deliberately uses different featured, query and result
  names. It verifies the featured heading, source changes, Reload, clearing
  the heading after editing the query, and returning through Back.
- The category, source-choice, management, delayed-icon and light/dark checks
  continue to pass. The rendered featured-selection view was inspected.


## 0.4.0 Settings and source preferences — November 8, 2026

- All 147 Python checks and seven native checks pass. Native tests isolate their
  preference files so fixture source selections cannot alter user settings.
- The new settings check moves Snap ahead of native formats, selects a precise
  user Flatpak choice, reconstructs App Center, and confirms that exact choice
  remains selected. Use Default Source clears the override. Disabling remembering
  prevents persistence, and Restore Defaults reinstates native-first selection.
- Policy checks cover installed-source precedence, missing saved choices, format
  normalization, private file permissions, retained unknown fields, writes from
  two independent instances, malformed/newer documents, and write failure.
- Light and dark settings pages were rendered and visually inspected. The
  existing catalog/navigation, source actions, management, artwork and inventory
  checks still pass. The Release build passes runtime linkage verification.
- This milestone implements settings and source selection. It does not install
  providers, edit repositories, select new channels, enable background services
  or change system update schedules. Those remain separate milestones.

## 0.5.0 Source management and Snap channels — November 10, 2026

- All 169 Python checks and eight native checks pass. The added private
  PackageKit protocol check lists exact repository IDs, disables/enables a
  repository, verifies the saved result, and rejects a duplicate/stale review.
- Source checks cover invalid identifiers/scopes, independent provider failures,
  credential redaction, remotes used by installed apps/runtimes, authorization
  denial, no-op or changed source state, unsigned/private/oversized repository
  files, changed repository contents and explicit signature verification.
- Snap tests cover published tracks/channels, exact revision/confinement review,
  install and refresh requests, installed tracking-channel precedence, missing
  channels, new revisions, changed installed state, devmode refusal and verified
  postconditions. Native controls exercise a beta-source preset, review-before-
  mutation, account scope, missing Snap setup and an exact Snap channel review.
- Light and dark source pages were rendered and visually inspected. All earlier
  preference persistence, catalog, search, artwork, management and details checks
  continue to pass. The Settings test lays out the new tab strip before scrolling
  to Restore Defaults; assertions remain enabled in Release builds.
- A disposable Debian 13 VM exercised real PackageKit APT repository disable and
  re-enable, real user libflatpak remote disable/re-enable, protection of a remote
  with an installed runtime, signed public Flathub source addition with GPG
  verification enabled, and removal of the unused test source. Real systemd
  socket activation restored a stopped snapd and its API became available.
  PackageKit authorization failure was observed without a graphical agent;
  successful APT mutations and systemd activation were separately tested as the
  VM administrator. This does not claim a live graphical authorization test of
  each source operation.
- Read-only source inventory was collected through Cutefish Terminal on David’s
  desktop: all four providers available and 16 configured repositories. No host
  repository or service was changed for testing. The live Snap Store channel
  lookup in the VM returned “too many requests”; actual channel switching through
  the remote store was not exercised. Exact channel transaction behavior is
  covered by deterministic API and native fixtures.
- The 0.5.0 Release package passes shared runtime and unresolved-symbol checks.
  Background monitoring, panel integration, automatic installation policy, Debian
  source-address/key editing and repository-authentication flows remain outside
  this milestone.

## 0.6.0 Catalog releases and Debian archives — November 10, 2026

- All 200 Python checks and nine native checks pass. Stable/beta filtering occurs
  before application grouping, preserving installation/update inventories and
  saved source selection behavior. Tests cover one remote with multiple branches,
  custom-named beta remotes, numeric stable branches, per-scope Flathub pairing,
  real Snap channel/revision selection, missing beta channels, lookup failure,
  cache reuse, bounded queries and published stable tracks.
- Native checks select beta independently for Flatpak and Snap, verify one
  Flathub row, reopen App Center with saved choices, see only beta alternatives,
  return to stable, and cancel an exact Debian Testing source review. All earlier
  catalog, management, source, preference, metadata and theme checks still pass.
  Light and dark release settings were rendered and visually inspected.
- Filesystem tests exercise Deb822 and legacy list sources, exact restoration,
  preserved third-party/disabled entries, components/types/architectures and
  existing backports. Stale reviews, changed files/permissions, additional Debian
  entries, symlinks, unsupported trust/options and invalid releases are refused.
  Write failure rolls back changes; a simulated power loss recovers via the
  durable journal. Private backups and matching unprivileged/helper review
  fingerprints are checked. Debian's official archive-keyring symlink and
  standard mirror-list form are supported.
- The final helper/module were tested in a disposable Debian 13 VM. Real Testing,
  Unstable and Stable source switches completed; signed Testing and
  testing-security indexes refreshed through APT. Restoring from an ordinary
  user's review produced the exact original source bytes. Third-party sources
  and installed package versions were unchanged. Extra helper fields were
  rejected without mutation. The installed Polkit action was recognized, and an
  unattended ordinary-user request was denied. These checks do not claim a full
  Debian distribution upgrade or a live graphical helper-authorization test.
- Cutefish Terminal collected a read-only preflight on David's desktop: its
  Debian configuration is supported and source hashes match the pre-test
  snapshot. A live Snap Store query advertised Firefox latest/beta with strict
  confinement. A full live Firefox Snap beta search then returned beta-only
  channel choices with no warnings, including Firefox latest/beta. It used an
  isolated preference file. No Debian source switch was performed on the
  development host.
- The 0.6.0 package matches the tested executable, backend, source module, fixed
  helper and Polkit policy; shared runtime and unresolved-symbol checks pass.
  Repository address/key editing, arbitrary custom mirrors, APT pin editing and
  automatic distribution downgrade are not implemented.

## 0.7.0 Background checks and update recovery — November 24, 2026

- Passed 211 Python tests, including isolated D-Bus tests for non-interactive
  PackageKit refresh and Cutefish tray registration, count changes and activation.
- Native checks covered the cached list in the opening frame, read-only rows
  until live verification, saved schedules, interrupted or partial update
  history, fresh review before retrying and restart notices.
- A scheduled refresh completed on Cutefish on Debian 13 amd64. A staged package
  with 18 sample updates showed the numbered indicator in the running Cutefish
  top bar. Clicking it opened directly to Installed with the cached update rows
  already visible. The fixture used separate settings and did not apply updates.
- The built amd64 package passed runtime linkage checks. The Debian, Flatpak
  and Snap transaction failure scenarios use fixtures. Integration with the
  upstream package build and arm64 validation remain open.

## Snap permissions and application launching — December 22, 2026

- Passed 225 Python tests across 12 suites and 11 native fixture
  test runs using Debian 13 and Cutefish Toolkit.
- Snap permission tests cover discovery, confinement restrictions,
  connection and disconnection, stale state, ambiguous slots,
  persistence, completion verification and authorization recovery.
- A disposable Cutefish OS amd64 VM exercised Firefox permission
  changes through the graphical desktop session.
- Application launching isolates backend communication streams.
  Regression tests verify that running applications do not retain
  backend pipes and that launcher failures reach the caller.
- The amd64 validation package was installed and exercised in the VM.
- The general live catalog smoke test remains excluded because it
  also timed out on the unchanged baseline.
- Hardware-level permission enforcement remains unverified because
  the VM provides partial Snap confinement. Arm64 validation of
  these changes remains pending.

## Snap provider setup and recovery — December 22, 2026

- A disposable Cutefish OS amd64 VM exercised installation of
  missing Snap support through the graphical App Center.
- Automatic initialization successfully established local Snap
  API availability and completed initial seeding.
- Stale socket files remaining after package removal no longer
  cause Snap to be incorrectly reported as installed.
- Graphical recovery restored deliberately stopped Snap services
  without reinstalling the package or rebooting the system.
- Provider readiness persisted across App Center restarts.
- Live Snap Store connectivity was verified following recovery.
- Regression tests cover service activation, initialization retries,
  timeouts, stale sockets and incomplete initialization.
- Flatpak and Snap provider actions use consistent placement
  and dimensions.
- Partial confinement remains disclosed without modifying system
  security policy. Hardware-level confinement enforcement,
  live authorization-denial recovery and arm64 validation
  remain outstanding.
