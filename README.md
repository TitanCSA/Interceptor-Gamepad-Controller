# Interceptor Gamepad & Controller

<!-- simple-start:start -->
Read or change the buttons and sticks of a compatible physical gamepad.

[Guide en français](https://titancsa.github.io/fr/remapper-manette-windows/) · [SDK](#sdk-and-packages) · [Full version on Discord](https://titancsa.github.io/about/evidence/#release-contact)

## Controller compatibility in 1.0.14.0

This update improves GIP detection when Windows reuses cached device information, expands wired XUSB and XInputHID recognition, and fixes recovery after a malformed report. See [supported profiles and limits](docs/COMPATIBILITY.md).

## First steps

**64-bit Windows 10 version 1709 or later, or Windows 11.**

If another Interceptor edition is installed, follow [the removal steps](docs/INSTALLATION.md) first.

**Reconnect update (r2)** — If the current driver is installed, try the updated viewer first. Reconnect the controller and reopen the viewer if detection is delayed. Applications embedding the SDK need a rebuild. Follow any Windows restart request during installation.

**Already using Release?** Activate the installed driver and skip to step 2. The same viewer works with both editions.

1. Run [InterceptorSetup.exe](https://github.com/TitanCSA/Interceptor-Gamepad-Controller/releases/download/v1.0.14.0-demo-r2/InterceptorSetup.exe) and choose **Install / reinstall**. If setup asks for a restart, restart Windows and reopen it.
2. Plug in your gamepad and open [InterceptorExampleUI.exe](https://github.com/TitanCSA/Interceptor-Gamepad-Controller/releases/latest/download/InterceptorExampleUI.exe).
3. Move a stick or press a button and check that its value changes in the viewer. Click **Stop** when you finish.
<!-- simple-start:end -->

<!-- full-version-contact:start -->
> [!IMPORTANT]
> **Version without the one-hour demo limit**
>
> In [Discord](https://discord.com/app), choose **Add Friend** and enter **`titancsa`**. Send the project name. Purchase details are sent privately.
<!-- full-version-contact:end -->

<details>
<summary>Project details and screenshots</summary>

Capture and remap **physical gamepad/controller input** with a **Microsoft-signed
Windows kernel filter driver** and a **two-file C++17 SDK**. Supports compatible
HID, XInput/XUSB, XInputHID and GIP profiles on **Windows 10 1709+ / Windows 11 x64**.

**[Download](https://github.com/TitanCSA/Interceptor-Gamepad-Controller/releases/latest)** |
[Installation](docs/INSTALLATION.md) | [C++ API](docs/API.md) |
[Compatibility](docs/COMPATIBILITY.md) | [Examples](Examples/Console/README.md)


| Setup and diagnostics | Input viewer |
| --- | --- |
| ![Controller installer](docs/images/installer.png) | ![Viewer with simulated controller input](docs/images/viewer.png) |

Screenshots illustrate the interface; preview controller inputs are simulated.

</details>

<a id="quick-start"></a>

## Release activation help

The NetworkPilot3 Company package includes an updated activation tool and C++ SDK.
Use `InterceptorActivation.exe --diagnose-network` for a key-free HTTPS check.
If your application calls the SDK directly, rebuild it with the matching Release SDK.
Demo users can skip this step.

Error 12175 indicates a response decoding failure with WinINet or an HTTPS
validation failure with WinHTTP. For a separate connectivity check,
[download the standalone Windows x64 diagnostic](https://github.com/TitanCSA/Interceptor-Keyboard-Mouse/releases/download/v1.0.5.4-demo-r5/Release-NetworkCheck-Pilot3.zip).
Keep your license key private when sharing a report.

## Install and use


1. Download this repository's **InterceptorSetup.exe**, run it and accept elevation.
2. Choose **Install / reinstall**. If requested, use Windows **Restart** and
   reopen setup to finish associations. Continue until no restart is requested.
3. Open **InterceptorExampleUI.exe** and accept the administrator prompt.
   Observation starts automatically; tabs select the family to display.
   Select a controller family to inspect its input. **Stop** releases capture;
   run one capture application at a time.
4. Use **Diagnose** for per-device checks and a report you can copy or export.
   Features that were not exercised remain **unverified**.

The GUI provides **Uninstall**. The console installer uses the same setup engine:

```powershell
.\InterceptorSetupConsole.exe /install
.\InterceptorSetupConsole.exe /uninstall
```

Exit code `3010` requests a restart; rerun `/install` afterward if associations
are pending. Updating only the viewer does not update the driver. The driver's
Microsoft signature does not automatically sign installer or example EXEs.
[Installation and recovery](docs/INSTALLATION.md).

## How it works

The filter receives supported physical reports before they reach the associated
Windows input consumers. A capture application can read or change them, then
return them through the device's native path. Without a capture owner, physical
input passes through normally. Closing the application releases capture.

| Family | Input handling |
| --- | --- |
| HID | Dynamic controls decoded from the device's report descriptor |
| XInput / XUSB | Compatible wired USB source beneath the native Windows XUSB driver |
| XInputHID | Supported HID collection beneath the Windows translator |
| GIP | Compatible USB gamepad protocol, standard state and Guide input |

Compatible profiles include **DualShock 4 / DS4 (PS4), DualSense (PS5), wired
Xbox 360, Xbox One and Xbox Series X|S**. Connection, descriptor and protocol
determine support; consult the [compatibility guide](docs/COMPATIBILITY.md).
Windows can expose multiple nodes for one controller, including secondary HID
views; the setup table is not a count of physical gamepads.

For continuous **physical IN / driver OUT** inspection and script-based remapping,
use [GamePad Remapper](https://github.com/TitanCSA/GamePad-Remapper). Its passive
monitor works without a running script or capture. Subscribing starts the same
one-hour demo allowance. [What IN and OUT measure](docs/PASSIVE-MONITOR.md).

## Example applications

The [five standalone controller examples](Examples/Console/README.md) demonstrate
vertical inversion, button swaps, instant triggers, 50% stick deadzone and an
inverse exponential curve. Each supports HID, XInput/XUSB, XInputHID and GIP.

[GamePad Remapper](https://github.com/TitanCSA/GamePad-Remapper) is a complete
example application using this driver and SDK: scripts, macros, script-defined
settings and continuous IN / OUT monitoring. Its C++ source shows how to build
a full application on top of the same capture and forwarding API.

For narrower application examples, see
[Curve Controller](https://github.com/TitanCSA/Curve-Controller) for radial or
separate-X/Y stick response curves, and
[Cronus Interceptor](https://github.com/TitanCSA/Cronus-Interceptor) for an
independent studio implementing a documented subset of GPC. The latter is a
compatibility preview, not the official Cronus compiler or hardware. These MIT
applications use this edition's demo driver and share its one-hour demo;
live support still depends on the physical controller profile and transport.

## C++ SDK

**First SDK check.** Extract the [starter ZIP](https://titancsa.github.io/downloads/first-sdk-checks.zip) and run `python scripts/test_first_sdk.py interceptor-gamepad-controller --run` from that folder. It reads the installed driver's status without opening a capture session. [Tools required](https://titancsa.github.io/guides/installer-and-sdk/).

Add [`Interceptor.h`](Interceptor/Interceptor.h) and
[`Interceptor.cpp`](Interceptor/Interceptor.cpp) to your Windows x64 C++17 project.
Compile the source once and include the header. No Interceptor DLL or prebuilt
LIB is required; live capture requires administrator rights.

`Get_Input_With_Timeout()` automatically creates and reuses the session and
returns a batch containing the supported input families. Read or change typed
state and call `Send_Input(inputs)`. The library determines destinations, types
and counts. Forward unchanged entries too, and finish the batch before receiving
another one. [API reference](docs/API.md).

This edition handles controllers only. It can coexist with the separate
[Keyboard & Mouse edition](https://github.com/TitanCSA/Interceptor-Keyboard-Mouse),
which has its own service, SDK and demo allowance. Remove an overlapping combined
[Interceptor](https://github.com/TitanCSA/Interceptor) installation first.

<a id="downloads-and-source"></a>

## Downloads and build


The [latest release](https://github.com/TitanCSA/Interceptor-Gamepad-Controller/releases/latest)
contains **InterceptorSetup.exe**, **InterceptorSetupConsole.exe**,
**InterceptorExampleUI.exe**, complete/examples/source SDK ZIPs and
**SHA256SUMS.txt**. Use matching components from the same release.

```text
Interceptor/       Interceptor.h and Interceptor.cpp
Examples/
  Console/         Five complete controller remapping examples
  UI/              Graphical input viewer
Installer/
  Console/         Console installer
  UI/              GUI, setup engine and compiled driver/recovery binaries
docs/ licenses/    Guides, screenshots and license terms
```

Build user-mode tools with Visual Studio 2022 C++ tools, a Windows SDK and CMake:
`powershell -ExecutionPolicy Bypass -File .\Build.ps1`.
The signed driver and compiled recovery binaries are supplied. [Build guide](docs/BUILD.md). User-mode source is [MIT](LICENSE);
the driver has [separate terms](licenses/BINARY-LICENSE.txt).

<a id="one-hour-demo"></a>

## Demo edition

**One hour per Windows kernel boot**, starting with the first capture or monitor subscription
and shared across this edition's applications. Sleep time counts; closing or
reinstalling does not reset it. Capture diagnostics can start the allowance.
At expiry, captures are released and capture/injection stop; physical input passes
through normally. Passive IN / OUT monitoring and raw GIP diagnostics follow the
same deadline. Use Windows **Restart** for a new allowance.
[Contact titancsa on Discord](https://titancsa.github.io/about/evidence/#release-contact).

This independent project evolves the workflow popularized by
[oblitum/Interception](https://github.com/oblitum/Interception), with its own
implementation and API. It is not affiliated with oblitum or ABI-compatible with
the original. [Attribution](licenses/NOTICE).

## Minimal example: receive, read, forward

Install this edition first, restart if requested, and run your application as
administrator. Include `Interceptor.h`, compile `Interceptor.cpp` with your
application, and enable C++17. This loop forwards every received input:

```cpp
#include "Interceptor.h"
#include <iostream>
#include <system_error>

int main() try {
    using namespace Interceptor;
    const auto init = Init_AllDevices();
    if (!init.ready) {
        std::cerr << "Initialization error: " << init.error
                  << ", restart required: " << init.reboot_required << '\n';
        return 1;
    }
    for (;;) {
        auto inputs = Get_Input_With_Timeout(1000);
        for (auto& input : inputs) {
            if (auto* pad = input.Get<Controller_Hid_Input>()) {
                // Inspect pad->state.axes, triggers, hats and buttons.
                // Each declared control keeps its own descriptor identity.
                (void)pad;
            } else if (auto* xusb = input.Get<Controller_Xinput_Input>()) {
                // Example: xusb->state.left_x is the left stick X value.
                (void)xusb;
            }
            // XInputHID and GIP entries stay in this same batch too.
        }
        const auto sent = Send_Input(inputs);
        if (!sent) {
            std::cerr << "Send error: " << sent.error << '\n';
            return 1;
        }
    }
} catch (const std::system_error& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
```

1. **Receive:** `Get_Input_With_Timeout(1000)` waits up to 1,000 milliseconds for
   input after initial context setup. Timeout returns an empty batch. The library
   creates and reuses the capture automatically; no context argument is needed.
2. **Read:** each `input` is one event. `input.type` gives its family, `input.device`
   its source ID within that family, and `inputs.size()` the event count.
   `input.Get<T>()` returns a pointer to that family's data or `nullptr`.
   Change typed fields before forwarding to modify an input; set
   `input.blocked = true` to block that event.
3. **Forward:** `Send_Input(inputs)` returns the batch to its source devices.
   Destination, type and count are automatic. Receiving consumes input, so
   forward unchanged entries too. `sent.accepted` gives the accepted count;
   `sent.error` is `0` on success. This basic example exits on a send error.

A batch borrows reusable storage: finish it before receiving another one.
Closing the application releases capture. See [API details](docs/API.md) for
field layouts, cancellation, errors and partial-send retries.

## Responsible use and disclaimer

This project, including its drivers, SDKs, libraries, applications, installers and examples, was created for lawful, constructive purposes such as accessibility, device customization, research, testing and software development. Illegal, malicious or unauthorized use is neither intended nor endorsed by TitanCSA or the contributors.

You are solely responsible for how you use, modify or distribute the software, for obtaining any necessary authorization, and for complying with applicable laws, third-party rights and service rules. TitanCSA and the contributors do not accept responsibility for users' actions, including illegal activity or misuse of the drivers or SDKs.

To the maximum extent permitted by applicable law, the software is provided "AS IS", without warranties of any kind, and TitanCSA and the contributors are not liable for claims, damages, data loss, system damage or other consequences arising from its use or misuse. Nothing in this notice excludes liability that cannot legally be excluded. Existing project and third-party license terms remain applicable.

<!-- central-sdk-packages:start -->
<a name="paquets-et-installation"></a>

## SDK and packages

Choose a language in the [SDK and package guide](https://github.com/TitanCSA/sdk-packages/tree/main/projects/Interceptor-Gamepad-Controller#readme) for exact install commands and examples. If your example requires a driver or app, install it separately.

[First SDK check](https://titancsa.github.io/guides/gamepad-controller-first-run/#first-sdk-check) · [Python example](https://titancsa.github.io/guides/gamepad-controller-first-run/#python-sdk) · [Package maintenance](https://github.com/TitanCSA/sdk-packages/blob/main/CONTRIBUTING.md)
<!-- central-sdk-packages:end -->


## Performance & Benchmarks

[Measured results and raw data](https://titancsa.github.io/TitanCSA-Benchmarks/gamepad/results/) · [Comparisons](https://titancsa.github.io/TitanCSA-Benchmarks/comparisons/) · [Methodology](https://titancsa.github.io/TitanCSA-Benchmarks/methodology/measurement/)

Selected virtual input transformations are independently observed; controller results are separated by protocol and receiver API. These are publisher-operated Windows 11 Hyper-V software-path measurements, not physical USB latency or a universal speed ranking.

| Tested scope | Verified result |
|---|---|
| Virtual XUSB modification to XInput observation | 3 validated runs; median run P50 38.10 microseconds |

**Vdevice benchmark status.** The original campaign recorded a controller teardown crash with Demo 1.0.5.0. Signed Demo 1.0.6.1 and Release 1.0.4.1 include the fix. Windows 10 and 11 tests verified the installers and removal. [Installation results](https://titancsa.github.io/assets/vdevice-signed-versions-2026-11-25.json) · [Incident record](https://titancsa.github.io/TitanCSA-Benchmarks/methodology/incident-wdf-001/)
