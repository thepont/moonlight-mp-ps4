# PS4 build and comparison status

## Last confirmed streaming diagnostic

On 2026-12-04, the separately installed **Moonlight MP c7bacb3-sockfix-dirty**
(`MLMC00011`) connected and displayed the Motion Test stream on PS4. Its base
source was `c7bacb3`, with an uncommitted socket-layout compatibility header and
test-only package/data-path changes. It is a diagnostic build, not a clean
commit, and its original package was cleaned up after that test. Keep the
installed app until a replacement has been verified.

The combined source snapshot is `33763cb`; it contains the committed socket
layout correction. `moonlight-mp-33763cb-dirty-test.pkg` was built and copied
to the console but its installation and launch were not confirmed. The package
was marked dirty because of isolated package metadata/data paths and the
third-party CMake build workaround.

On the later Remote Play check, the PS4 home screen identified the active app as
**Moonlight MP c7bacb3-sockfix-dirty**. The user subsequently reported that the
PS4 Moonlight version was running well. This is the best available identification
of the working build; it does not make the diagnostic changes a clean commit.

## Isolated comparisons

Each comparison begins with the socket-family fix so it can connect to an IPv4
host. The sleep and decoder changes are split for independent tests. The dirty
labels denote test-only package metadata, separate data path, and an upstream
third-party CMake workaround; they do not identify a clean, identical source tree.

| Source | Change under test | PS4 title ID | Status |
| --- | --- | --- | --- |
| `ac008df` | Socket-family correction only | `MLMC00017` | PS4: streamed video and one directional input reached host |
| `27b98ed` | Socket correction + remove fixed 1 ms loop sleep | `MLMC00013` | PS4: Motion Test video and one Cross press reached host |
| `dd06e87` | Socket correction + decoder condition-variable wakeup | `MLMC00014` | PS4: Motion Test video and one Cross press reached host |
| `7174aea` | Socket correction + scanout buffer reuse wait | `MLMC00015` | PS4: Motion Test video and one Cross press reached host |
| `a0ed943` | Socket correction + balanced decoded-frame pacing | `MLMC00016` | PS4: Balanced mode, Motion Test video and one Cross press reached host |

The idea that removing the 1 ms sleep prevents intermittent lost controller
input is unverified. Compare it with `ac008df` under the same game, stream and
controller conditions before drawing a conclusion.

These are short smoke tests, not measurements of tearing or stutter, nor proof
that intermittent input loss has been fixed. Packages named
`moonlight-mp-<source>-dirty-test.pkg` are retained in the local build directory.
The public fork is https://github.com/thepont/moonlight-mp-ps4; its individual
`fix/` and `test/` branches contain the comparison sources.

These test clients use the shared, isolated `/data/moonlight-mp-current` test
profile. Do not unpair its host: its identity was copied from an existing test
profile. The regular Moonlight app uses its own data path.
