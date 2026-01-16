# USB Filter Scanner

A tool for scanning USB/HID device filter drivers in Windows systems.

## Features

- Scans USB and HID device classes in Windows Registry
- Detects UpperFilters and LowerFilters registry entries
- Identifies third-party (non-Microsoft) filter drivers
- Displays manufacturer information for drivers

## Build Requirements

- CMake 3.16 or higher
- Windows SDK
- Visual Studio or MSVC-compatible build tools

## Building

```bash
mkdir out
cd out
cmake ..
cmake --build . --config Release
```

The compiled executable will be located at `out/Release/usbfilterscanner.exe`

## Usage

**Note: Requires Administrator privileges**

1. Run `usbfilterscanner.exe` as Administrator
2. The program will automatically scan and display all USB/HID filter drivers
3. Third-party drivers will be highlighted in red

## Output

- Displays UpperFilters and LowerFilters for each device class
- Lists the name and manufacturer of each filter driver
- Third-party drivers (non-Microsoft) are marked as `[!] THIRD PARTY`

## License

Developed by Wei Shuai (cpuwolf@gmail.com), January 2026.
