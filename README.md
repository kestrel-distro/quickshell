# Kestrel fork: `quickshell-kestrel`

Kestrel ships its own Quickshell build from `packaging/local`, compiled with
the same `x86-64-v3`/ThinLTO flags as the rest of the desktop and packaged as
`quickshell-kestrel` (`conflicts`/`replaces`/`provides` `quickshell`). It is
served from `[kestrel]`.

This branch also carries the QML interception fixes the Kestrel shell needs:
file-scheme qmldir lookups are routed through the `qs:` interceptor so generated
qmldirs and preprocessor overrides are actually served. The desktop shell
itself (bar, launcher, notifications, OSD, plugins) lives in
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
