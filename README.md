# Trist Datar 1.2

A native x64 UWP C++ application by Aaron Sumler, published as Latxca Games. The package targets Windows 10/11 and Xbox through the UWP platform.

## Package identity

- Package name: `61996JeffersonParishSchoo.TristDatar`
- Publisher: `CN=E01FEEBD-7243-4D1C-96BB-33C19DF30378`
- Publisher display name: `Latxca Games`
- Package family name: `61996JeffersonParishSchoo.TristDatar_py347rrzh3wxa`
- Store ID: `9NS4948H0VN9`
- Store link: `ms-windows-store://pdp/?productid=9NS4948H0VN9`

## Xbox compatibility

The project has no PowerShell dependency. The old `.ps1` preflight script has been removed. Xbox compatibility is declared in `Package.appxmanifest` with both `Windows.Universal` and `Windows.Xbox` target device families.

The interface uses UWP XAML controls, which support gamepad focus/navigation. It does not use filesystem access, administrator elevation, domain APIs, or desktop-only Win32 APIs.

## Safety boundary

This UWP app is intentionally non-destructive. It does not delete, overwrite, wipe, or access arbitrary files. Its review queue and zero-fill progress are in-memory demonstrations only.

UWP apps run in an AppContainer. They cannot elevate themselves to administrator, and Windows account/domain membership is not proof of PC ownership. The UI reports these limitations instead of pretending to enforce owner-only access. Use platform-managed account controls and encryption for real protection.

## Build and deploy

Open `TristDatar.sln` in Visual Studio 2022 with the **Universal Windows Platform development** workload installed. Select:

- Configuration: `Debug` or `Release`
- Platform: `x64`

The project is a C++/CX UWP project targeting Windows 10 SDK `10.0.17763.0` or newer and includes `Package.appxmanifest` version `1.2.0.0`. For Xbox testing, select an Xbox UWP deployment target and use a trusted development certificate accepted by the target device.

The manifest references package logo assets. Visual Studio may generate or request signing assets; do not place a private production certificate in source control.
