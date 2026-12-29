# NT-File-Timestamp-Tool

A low-level Windows utility written in C and x64 Assembly that explores file timestamp handling through the Windows NT Native API.

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Technologies](#technologies)
- [Requirements](#requirements)
- [Dependencies](#dependencies)
- [Technical Details](#technical-details)
- [Windows Native APIs](#windows-native-apis)
- [FILE_BASIC_INFORMATION](#file_basic_information)
- [PEB and Assembly Implementation](#peb-and-assembly-implementation)
- [Usage](#usage)
- [Command-Line Parameters](#command-line-parameters)
- [Timestamp Modes](#timestamp-modes)
- [Object Types](#object-types)
- [Implementation Workflow](#implementation-workflow)
- [Limitations](#limitations)
- [Disclaimer](#disclaimer)
- [License](#license)

## Overview

`NT-File-Timestamp-Tool` is a low-level Windows programming project focused on file metadata and timestamp handling through the NT Native API.

The project demonstrates how Windows applications can interact with file information structures using native system calls instead of relying exclusively on high-level Win32 APIs.

It combines C and x64 Assembly to explore Windows internals, including the Process Environment Block (PEB), process parameters, native file operations, and file metadata structures.

## Features

- Written in C and x64 Assembly.
- Uses Windows NT Native APIs.
- Handles file and directory objects.
- Uses `FILE_BASIC_INFORMATION` for file metadata.
- Retrieves system time through `NtQuerySystemTime`.
- Accesses process parameters through the PEB.
- Uses native NTSTATUS return codes.
- Demonstrates native file handle management.

## Technologies

| Technology | Purpose |
|---|---|
| C | Main implementation |
| x64 Assembly | PEB and process parameter access |
| PHNT | Windows Native API declarations |
| Windows NT Native API | Low-level file operations |
| MSVC | C compilation environment |
| MASM | x64 Assembly implementation |

## Requirements

- Windows x64.
- Microsoft Visual Studio.
- Microsoft Visual C/C++ compiler.
- Microsoft Macro Assembler (MASM).
- Windows SDK.
- vcpkg.

## Dependencies

### PHNT

This project depends on the PHNT headers for Windows NT Native API declarations.

PHNT must be installed through **vcpkg** before building the project.

The source code includes:

- `phnt_windows.h`
- `phnt.h`

Make sure PHNT is available in the project's include paths and that vcpkg is properly integrated with Visual Studio.

**Note:** The project also links against `ntdll`, as specified in the source code.

## Technical Details

### Windows Native API

The project uses native Windows system interfaces to interact with file metadata.

Unlike common Win32 file functions, NT Native APIs expose lower-level interfaces that are commonly used by Windows components and system-level software.

### File Metadata

The implementation uses the `FILE_BASIC_INFORMATION` structure to represent basic file information.

It queries the existing information through a file handle and works with the timestamp fields contained in that structure.

### Native Object Attributes

The project uses:

- `UNICODE_STRING`
- `OBJECT_ATTRIBUTES`
- `IO_STATUS_BLOCK`
- `LARGE_INTEGER`
- `NTSTATUS`

These structures are used for native object identification, I/O status reporting, time representation, and native API error reporting.

## Windows Native APIs

### 1. NtOpenFile

Opens an existing file or directory and returns a native handle.

The implementation requests:

- `FILE_WRITE_ATTRIBUTES`
- `FILE_READ_ATTRIBUTES`
- `SYNCHRONIZE`

It also selects different opening flags depending on whether the target is a file or directory.

### 2. NtQueryInformationFile

Retrieves information about an opened file.

The project uses the `FileBasicInformation` information class to retrieve a `FILE_BASIC_INFORMATION` structure.

### 3. NtSetInformationFile

Submits file information through an existing handle.

The project uses the `FileBasicInformation` information class.

### 4. NtQuerySystemTime

Retrieves the current system time and stores it in a `LARGE_INTEGER`.

### 5. NtClose

Closes the native handle associated with the opened object.

## FILE_BASIC_INFORMATION

`FILE_BASIC_INFORMATION` is the primary metadata structure used by this project.

It contains the following fields:

| Field | Description |
|---|---|
| CreationTime | Time when the file was created |
| LastAccessTime | Time of the most recent access |
| LastWriteTime | Time of the most recent content modification |
| ChangeTime | Time of the most recent metadata change |
| FileAttributes | File attribute flags |

### Timestamp Differences

**CreationTime**

Represents the creation timestamp associated with the file.

**LastAccessTime**

Represents the last access timestamp. Its update behavior can depend on filesystem and system configuration.

**LastWriteTime**

Represents the last modification time of file content.

**ChangeTime**

Represents the last change to the file's metadata or other filesystem information.

`ChangeTime` and `LastWriteTime` are not interchangeable.

## PEB and Assembly Implementation

The project contains a separate x64 Assembly source file.

It implements two procedures.

### GetPEB

Retrieves the Process Environment Block address using the x64 Windows Thread Environment Block.

The implementation accesses the PEB through:

- `GS` segment register.
- Offset `0x60`.

### ProcessParame

Retrieves the process parameters pointer from the PEB.

The implementation accesses the `ProcessParameters` member at offset `0x20`.

The returned pointer is used by the C implementation to access:

`ProcessParameters->CurrentDirectory.DosPath`

This allows the program to obtain the process's current directory information.

**Architecture note:** These offsets and the implementation are specific to the x64 Windows environment.

## Usage

The program uses a positional command-line interface.

It expects 10 arguments after the executable name.

The source code validates the minimum argument count and displays a syntax message when the required arguments are missing.

### Command-Line Parameters

| Position | Parameter | Description |
|---|---|---|
| 1 | File Name | Target file or directory name |
| 2 | Direction | Direction selector (`+` or `-`) |
| 3 | Seconds | Seconds component |
| 4 | Minutes | Minutes component |
| 5 | Hours | Hours component |
| 6 | Days | Days component |
| 7 | Months | Months component |
| 8 | Years | Years component |
| 9 | Mode | Selects timestamp fields |
| 10 | Type | Selects file or directory |

### Parameter 1: File Name

Specifies the target object's name.

The implementation constructs the native path using the process's current working directory.

The path is represented using a `UNICODE_STRING`.

### Parameter 2: Direction

Accepts two values:

| Value | Meaning |
|---|---|
| `+` | Positive direction |
| `-` | Negative direction |

The source compares the argument using `wcscmp`.

### Parameters 3–8: Time Components

These parameters represent the following values:

| Parameter | Unit |
|---|---|
| 3 | Seconds |
| 4 | Minutes |
| 5 | Hours |
| 6 | Days |
| 7 | Months |
| 8 | Years |

The values are converted to integers using `_wtoi`.

The implementation uses fixed arithmetic conversion factors:

- 60 seconds per minute.
- 60 minutes per hour.
- 24 hours per day.
- 30 days per month.
- 365 days per year.

These are fixed approximations rather than calendar-aware calculations.

### Parameter 9: Mode

Selects the timestamp fields handled by the implementation.

The available modes are documented in the Timestamp Modes section.

### Parameter 10: Type

Specifies the target object type.

| Value | Object Type |
|---|---|
| 1 | File |
| 2 | Directory |

The directory selection causes the implementation to include `FILE_DIRECTORY_FILE` in its native opening flags.

## Timestamp Modes

The implementation defines four modes.

| Mode | Selected Fields |
|---|---|
| 1 | CreationTime |
| 2 | LastWriteTime |
| 3 | LastAccessTime and ChangeTime |
| 4 | All four timestamp fields |

The mode selection is implemented through a `switch` statement inside `SetCreateTime`.

An unsupported mode returns `STATUS_INVALID_PARAMETER`.

## Object Types

The implementation distinguishes between regular files and directories.

It uses the `NtOpenFile` function with different options depending on the selected object type.

The directory option includes:

- `FILE_DIRECTORY_FILE`
- `FILE_SYNCHRONOUS_IO_NONALERT`

The regular-file option uses:

- `FILE_SYNCHRONOUS_IO_NONALERT`

## Implementation Workflow

The main implementation is divided into two primary functions.

### SetCreateTime

This function:

1. Receives an existing file handle.
2. Queries basic file information.
3. Stores the result in `FILE_BASIC_INFORMATION`.
4. Selects the relevant timestamp fields based on the specified mode.
5. Submits the resulting information through the native file-information interface.
6. Returns an `NTSTATUS` value.

### wmain

The main entry point performs the following operations:

1. Checks the command-line argument count.
2. Retrieves the current directory through process parameters.
3. Constructs the native object path.
4. Parses the supplied arguments.
5. Initializes a `UNICODE_STRING`.
6. Initializes native object attributes.
7. Opens the target object.
8. Retrieves the current system time.
9. Processes the selected timestamp mode.
10. Closes the native handle.

## Limitations

The current implementation has several technical limitations:

- Month calculations use a fixed 30-day approximation.
- Year calculations use a fixed 365-day approximation.
- Calendar-aware date calculations are not implemented.
- Numeric arguments are converted using `_wtoi` without comprehensive validation.
- The path is constructed using a fixed-size buffer.
- The constructed path is based on the process's current working directory.
- Some native API failure paths are not handled consistently.
- The return value of `SetCreateTime` is not checked in `wmain`.
- The assembly implementation depends on x64-specific PEB offsets.
- Comprehensive cleanup is not implemented for every failure path.

These limitations reflect the current source implementation and should be considered when evaluating the project.

## Disclaimer

This project is intended for educational study of Windows internals, NT Native APIs, process structures, and file metadata.

It demonstrates low-level Windows programming concepts and interactions with filesystem metadata.

The author does not encourage unauthorized modification of files or interference with forensic investigations.

Use and testing should be limited to systems and files for which you have explicit authorization.

## License

This project is distributed under the license specified in the `LICENSE` file.
