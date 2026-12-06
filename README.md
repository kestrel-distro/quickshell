# Kestrel fork: `quickshell-kestrel`

Kestrel ships its own Quickshell build, currently **0.3.2**, from
`packaging/local`: Clang, ThinLTO, `x86-64-v3`, and the optional modules the
Kestrel shell does not import disabled (`X11`, `I3`, `Screencopy`, `Greetd`).
The package is `quickshell-kestrel` (`conflicts`/`replaces`/`provides`
`quickshell`) and is served from `[kestrel]`; the installed binary and library
are unchanged.

## What the fork changes

**QML interception.** File-scheme `qmldir` lookups are routed through the `qs:`
interceptor, so generated qmldirs and preprocessor overrides are actually
served. Without it the vendored plugin panels and bar styles the shell hosts
cannot resolve their own modules.

**The scheduling hint.** The shell publishes its class hint, hints the scene
graph render thread, and re-hints late threads that start after the initial
walk.

**Memory reclaim.** `malloc_trim` is exposed to the shell, jemalloc arenas are
purged on request, and the reclaim bridge is readable from QML so the shell can
page the compositor and itself out when the session is idle.

The desktop shell itself (bar, rails, launcher, notifications, OSD, plugins)
lives in
[`kestrel-distro/kestrel/shell`](https://github.com/kestrel-distro/kestrel/tree/main/shell).

Upstream Quickshell README follows.

---

# Quickshell
See the [website](https://quickshell.outfoxxed.me) for more information
and installation instructions.

This repo is hosted at:
- https://git.outfoxxed.me/quickshell/quickshell
- https://github.com/quickshell-mirror/quickshell

# Contributing / Development
- [HACKING.md](HACKING.md) - Development instructions and policy.
- [CONTRIBUTING.md](CONTRIBUTING.md) - Contribution policy.
- [BUILD.md](BUILD.md) - Packaging and build instructions.

#### License

<sup>
Licensed under the GNU LGPL 3.
</sup>

<br>

<sub>
Unless you explicitly state otherwise, any contribution submitted
for inclusion shall be licensed as above, without any additional
terms or conditions.
</sub>
