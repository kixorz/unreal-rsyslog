# Rsyslog Plugin for Unreal Engine

**Streamline your editor and game logs directly to your centralized logging infrastructure.**

The Rsyslog Plugin provides a lightweight, high-performance bridge between your Unreal Engine application and external syslog servers. By implementing a custom `FOutputDevice`, it captures all engine logs, including categories and verbosity levels, and transmits them in real-time via UDP using the RFC 3164 standard.

## Key Features

*   **Centralized Logging:** Aggregate logs from multiple game instances, dedicated servers, or automated builds into a single rsyslog/syslog-ng server.
*   **Real-time Monitoring:** Watch your editor and game's health and debug output live without needing access to local log files.
*   **RFC 3164 Compliant:** Automatically maps Unreal Engine verbosity (Fatal, Error, Warning, etc.) to standard Syslog severity levels.
*   **Plug-and-Play Configuration:** Easily toggle the plugin and configure host/port settings directly via the Unreal Engine Project Settings.
*   **Non-Blocking Performance:** Utilizes asynchronous-friendly socket operations to ensure logging doesn't impact your game's frame rate.

Take control of your logs and simplify your debugging workflow with the Rsyslog Plugin.