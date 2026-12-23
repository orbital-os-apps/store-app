# Orbital Store

The store of the Orbital desktop (ADR 0010 of the Orbital documents): the applications Orbital has
chosen, installed, updated and removed one at a time, apart from the system, which updates
in Settings > Software Update.

- The catalogue comes from [orbital-os-apps/store](https://github.com/orbital-os-apps/store)
  (`catalog.json` and icons of its `catalog` release), cached in `~/.cache/orbital-store`.
- Applications are pacman packages from Arch Linux and from Orbital's `orbital-apps` repository
  ([orbital-os-apps/packages](https://github.com/orbital-os-apps/packages)).
- Installing, updating and removing go through `orbital-update` (its `store-*` commands, with
  polkit); an update that needs a newer system waits for Software Update.
- No account, no server of Orbital's own.

Built with `orbital-toolkit` and the `store` client of `orbital-framework`. A system application:
it comes with `orbital-desktop` and updates with the system.

## Build

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/orbital-store [--app ID]
```

`build/tests/store-screenshot OUT.png [APP-ID]` renders the store without a compositor;
`build/tests/store-scenario APP-ID PACKAGE OUT` installs and removes an application through
the window (a test machine only: `ORBITAL_UPDATE` must be allowed to change the system).

## Licence

BSD 3-Clause (`LICENSE`).
