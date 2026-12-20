# Validation scope for 1.0.14.0

The signed demo driver, clock and catalog were verified against the submitted binaries. Both installers embed the same package. Their self-tests run without installing a driver. The downloadable viewer supports both editions. The viewer built from this public repository targets Demo.

Tests covered GIP initialization, cache replacement, recovery, XUSB report lengths, HID lifecycle, and USB endpoint selection. AddressSanitizer ran on user-mode fixtures. We did not install this version on a physical test machine or verify SCUF and GameSir models. See [compatibility](COMPATIBILITY.md) for limits.

## Historical validation for 1.0.13.0


The embedded driver and required demo clock carry valid Microsoft Windows
Hardware Compatibility Publisher signatures. Their executable bodies and INF
files match the frozen production candidates. Kernel catalog membership is
verified for every package, including the shared primary driver image.

The SDK, viewer and installers are rebuilt from this release's public sources.
Installer and viewer self-tests perform no installation or capture. The input
changes have passed extracted production-code regression, memory and stress
tests; AddressSanitizer checks those user-mode fixtures, not a running kernel.
An isolated Windows 10 VM exercised the combined candidate's keyboard, mouse
and generic HID sends. These bounded results are not physical device-to-game
latency measurements or proof of universal hardware compatibility.

An independent native Windows XUSB/ViGEm removal fault (Verifier C9/7) reproduced
with Interceptor absent. The unsafe virtual-XUSB benchmark scenario is disabled;
its removal crash is not claimed fixed by this driver. No zero-crash guarantee
or zero-latency claim is made.

The demo remains 3,600 seconds per product per Windows kernel boot, shared by
applications. The existing trial clock policy and expiry behavior are unchanged.
Use Windows Restart after setup requests it. Full/commercial implementation and private signing material are excluded from this user-mode SDK distribution.
