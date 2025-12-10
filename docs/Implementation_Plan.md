Main Screen Overhaul Implementation Plan
Goal
Redesign the main screen for better mobile usability, declutter the interface, implement a named Favorites list, and integrate BrandMeister API features.

1. Refactor & Cleanup
Move to Settings:
Move Slot and Color Code (CC) selection to SettingsTab or a dedicated "DMR Settings" dialog.
Move Mic Gain to Settings (keep volume if possible, or move both).
Move Private call checkbox to Settings.
Consolidate:
Group related settings in SettingsTab (e.g., all DMR settings together).
2. Favorites Feature
Backend:
Create FavoritesManager class (or add to 
DroidStar
).
Storage: favorites.json (JSON Array of objects: {name: "Name", tgid: "123", mode: "DMR"}).
Methods: addFavorite(name, tgid, mode), removeFavorite(index), getFavorites().
Frontend:
Replace "Recent TG" with a "Channels" or "Favorites" button.
Popup or separate view to select a favorite.
"Add to Favorites" button next to TGID input.
3. BrandMeister API Integration
Backend:
Create BrandMeisterHandler class.
Use QNetworkAccessManager for HTTP requests.
Features:
Talkgroup Search: Allow searching for talkgroups by name/ID.
Static Talkgroups: View and modify static talkgroups for the user's hotspot/device.
(Note: "Last Heard" API is limited in v2; will investigate if a workaround exists, otherwise rely on local traffic logging).
Frontend:
New "BrandMeister" tab or popup.
Search interface for Talkgroups.
List of Static Talkgroups with Add/Remove buttons.
4. UI Redesign (Mobile First)
Navigation:
Move TabBar to the bottom (footer of ApplicationWindow) for easier thumb access.
Use icons for tabs (Home, Settings, Log, QSO, Hosts, About).
Main Screen Layout:
Header: Connection Status & Connect/Disconnect Button (Big, prominent).
Center: Current Mode & Talkgroup Display (Large text).
Controls: Big buttons for "Channels", "Keypad" (for manual TGID entry), "Scan".
Footer: Bottom Navigation Bar.
Step-by-Step Implementation
Phase 1: Backend Support
Implement FavoritesManager in C++.
Implement BrandMeisterHandler skeleton.
Expose new methods to QML via 
DroidStar
 class.
Phase 2: Settings Migration
Modify 
SettingsTab.qml
 to include Slot, CC, Mic Gain.
Remove these elements from 
MainTab.qml
.
Phase 3: UI Redesign
Modify 
main.qml
 to move TabBar to bottom.
Redesign 
MainTab.qml
 with a cleaner, button-centric layout.
Implement "Channels" popup using FavoritesManager.
Phase 4: BrandMeister Integration
Complete BrandMeisterHandler implementation.
Add UI elements to display API data.