# Profile-guided optimization (PGO) recordings

PGO builds the game with a recording of how it really runs on a phone. The
compiler then lays out and optimizes the hot code paths (the city, traffic,
the renderer) for that recording. It speeds up the CPU side on every phone,
Mali or Adreno, without changing what the game does.

This folder holds the recordings. A `pgo: use` build merges everything here.

## 1. Build the recording APK

With the GCC cross-toolchain:

```sh
LIBERTY_TOOLCHAIN=gcc LIBERTY_PGO=generate STRIP=1 bash os/android/scripts/build_native.sh
LIBERTY_GPU=mali bash os/android/scripts/build_apk.sh debug
```

On GitHub: **Actions** → **Android APK** → **Run workflow**, set **pgo** to
`generate`. The artifact is called `ZMOD-Liberty-...-pgo-recording.apk`.

The recording build is slower than a normal one (every branch is counted).
That is expected; only use it to record.

## 2. Play

Install it over your normal build (same signing key, saves stay) and play for
**15-30 minutes**, mixing what people normally do:

- driving through the busy city (Algonquin), in traffic, fast
- walking among pedestrians
- a few missions or cutscenes, a shootout, the phone, the pause menu

Leave the game running in gameplay for at least 10 minutes at the end, or
until logcat shows `pgo: profile written`. The
GCC recording is written every 10 minutes; Clang remains every 60 seconds
(logcat: `pgo: profile written`; GCC also logs `pgo: writing gcda to
<directory>`).

## 3. Collect the files

They are in **Download/ZMOD-PGO** (or in
`Android/data/com.libertyrecomp/files/pgo` when the app has no "All files
access"):

- **GCC:** `.gcda` files for each compiled object of `libmain.so` and
  `librexgpu-gta4-native.so`. The names encode the build path and object
  (`glue#gta4-recomp#CMakeFiles#LibertyRecomp.dir#...gcda`); keep the files
  flat, do not rename them. GCC's libgcov adds each session into the existing
  files, so a normal recording is one set that grows while you play.
- **Clang:** `libmain-<number>.profraw` and `rexgpu-<number>.profraw`, a new
  pair for each session.

Keep all of them; more sessions give a better profile. Zip them (GitHub's web
upload takes files up to 25 MB, and the zip is much smaller). If several zips
contain the same `.gcda` names, the GCC build merges them with `gcov-tool`.

## 4. Upload and build the optimized APK

Upload the `.zip` (or the `.gcda` / `.profraw` files) into this folder,
`os/android/pgo/`. Then either run **Run workflow** with **pgo** = `use`, or
build locally:

```sh
LIBERTY_TOOLCHAIN=gcc LIBERTY_PGO=use STRIP=1 bash os/android/scripts/build_native.sh
LIBERTY_GPU=mali bash os/android/scripts/build_apk.sh debug
```

For GCC the script gathers the `.gcda` files (merging duplicates with the
cross `gcov-tool`) into `out/pgo/liberty-<hash>/`; `libmain` and the renderer
are compiled with `-fprofile-use=<that directory>` and
`-fprofile-prefix-path=<build directory>` so the flat profile names match the
build's object paths. Clang still merges `.profraw` with `llvm-profdata`.
The APK is named `...-pgo.apk` by the workflow.

## Notes

- The files contain only function counters, nothing about you or your phone.
- After code changes the profile stays usable for changed objects only if the
  object paths and profile layout still match; functions that changed are
  built without profile feedback. Re-record after big updates or compiler
  changes.
- Compare a normal and a `-pgo` APK with the overlay's "1% / 0.1% lows" and
  the `title-fps` log line, on the same route, before deciding to ship it.
