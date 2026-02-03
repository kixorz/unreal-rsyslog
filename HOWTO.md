# How to configure the Rsyslog Plugin

Follow these steps to configure the plugin within your Unreal Engine project:

### 1. Open Project Settings
In the Unreal Editor, go to the top menu and select **Edit > Project Settings...**.

### 2. Locate Rsyslog Settings
In the sidebar on the left, scroll down to the **Plugins** section and click on **Rsyslog Settings**.

### 3. Configure Connection Details
*   **Enable Rsyslog**: Check this box to activate the plugin. When enabled, the plugin will begin capturing and transmitting logs upon module startup.
*   **Rsyslog Host**: Enter the IP address or hostname of your destination syslog server (e.g., `127.0.0.1` or `logs.example.com`).
*   **Rsyslog Port**: Enter the destination UDP port (the default syslog port is `514`).

### 4. Apply Changes
The settings are saved automatically to your project's `DefaultEngine.ini`.

---

**Note:** Since the plugin initializes during module startup, you may need to restart the editor or the application for the "Enable" toggle to take effect if you changed it while the session was already running.

**Pro Tip:** Ensure your firewall allows outgoing UDP traffic on the specified port to ensure logs reach your server.