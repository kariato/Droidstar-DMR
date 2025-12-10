# Droidstar-DMR Developer Guide

## Introduction
Droidstar-DMR is a cross-platform digital voice client for amateur radio, built using the Qt framework (C++ and QML). It supports multiple protocols including DMR, YSF, P25, NXDN, M17, and IAX.

## Architecture
The application follows a Model-View-Controller (MVC) pattern adapted for Qt:

*   **View (UI)**: Implemented in QML (`main.qml`, `*Tab.qml`). Handles user interaction and display.
*   **Controller**: The `DroidStar` C++ class (`droidstar.h`/`.cpp`) acts as the bridge between QML and the backend. It exposes properties and methods to the UI.
*   **Model/Logic**:
    *   `Mode` class and its subclasses (`DMR`, `YSF`, etc.) handle protocol-specific logic.
    *   `SerialModem` handles communication with hardware modems (MMDVM).
    *   `AudioEngine` manages audio input and output.

## Project Structure
*   **`main.cpp`**: Application entry point.
*   **`droidstar.h/cpp`**: Main controller class.
*   **`mode.h/cpp`**: Base class for digital modes.
*   **`dmr.h/cpp`, `ysf.h/cpp`, etc.**: Protocol implementations.
*   **`serialmodem.h/cpp`**: Hardware modem interface.
*   **`audioengine.h/cpp`**: Audio I/O management.
*   **`LogHandler.h/cpp`**: QSO logging utility.
*   **`*.qml`**: User interface files.
*   **`android/`**: Android-specific platform files.
*   **`imbe_vocoder/`, `mbe/`, `codec2/`**: Vocoder libraries.

## Key Components

### DroidStar Class
The `DroidStar` class is the central hub of the application. It:
*   Manages application settings (`QSettings`).
*   Handles mode switching (`process_mode_change`).
*   Initiates connections (`process_connect`).
*   Exposes state to QML via signals and properties.

### Mode Class
The `Mode` class abstracts the digital voice protocols. Key responsibilities:
*   Network communication (UDP).
*   Audio processing pipeline.
*   Vocoder loading.
*   State management (Tx/Rx).

### SerialModem Class
Handles serial communication with MMDVM modems. It supports configuring the modem for different modes and transferring data frames.

## Build Instructions

### Prerequisites
*   **Qt 6.7.2** or later.
*   **C++ Compiler** supporting C++17.
*   **Platform SDKs**:
    *   **Android**: Android SDK/NDK (configured in Qt Creator).
    *   **iOS**: Xcode.
    *   **macOS**: Xcode command line tools.
    *   **Windows**: MSVC or MinGW.

### Building with Qt Creator
1.  Open `DroidStar.pro` in Qt Creator.
2.  Configure the project for your target kit (Desktop, Android, iOS).
3.  Run **qmake**.
4.  Build and Run.

### Dependencies
*   **Qt Modules**: `quick`, `quickcontrols2`, `network`, `multimedia`, `serialport`.
*   **Libraries**:
    *   `liws2_32` (Windows)
    *   `AVFoundation` (macOS/iOS)

## Logging
The `LogHandler` class manages QSO logs. Logs are stored in JSON format and can be exported to CSV or ADIF.
