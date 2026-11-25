/*
 * Copyright(C) 2026 Andrew Nevard
 *
 * This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 3.
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License along with this program. If not, see < https://www.gnu.org/licenses/>.
 */

#pragma once

// Host and configuration boundary for source plugins (plugins/sources/*.dll),
// shaped like MagewellBackend. Without a plugin every function finds nothing
// and VP behaves exactly as before.
#include <ACaptureDeviceDiscoverer.h>
#include <string>
#include <vector>

namespace SourcePluginBackend
{
	// Discoverer for the dialog. Start() loads every valid plugin once and
	// reports it as a capture device; Stop() reports each one lost.
	CComPtr<ACaptureDeviceDiscoverer> CreateDiscoverer(ICaptureDeviceDiscovererCallback& callback);

	// True if the device is a source plugin's input (by type, not by name).
	bool IsSourcePluginDevice(ACaptureDevice* device);

	// True if the device is the input of the source plugin that declares
	// that cfg section in its function table. VP's keys and Config find a
	// plugin by its section, never by its name.
	bool IsSourcePluginSection(ACaptureDevice* device, const char* sectionUtf8);

	// The cfg section the pattern generator's plugin declares: VP's pattern
	// key and Config's Patterns page find it by this.
	constexpr const char* PATTERN_SECTION = "pattern";

	// True if the device is a source plugin's input asking for its frames
	// 1:1 (VP_SOURCE_STATE_NATIVE_RASTER).
	bool SourcePluginNativeRaster(ACaptureDevice* device);

	// GUI thread. Sends one command line (e.g. "pause") to the device's
	// plugin. False if the device is not a source plugin; a command the
	// plugin rejects is logged and still returns true. result, if given,
	// receives the plugin's result.
	bool SendSourcePluginCommand(ACaptureDevice* device, const char* commandUtf8,
		int32_t* result = nullptr);

	// The cfg section the Player's plugin declares: VP's Player keys and
	// Config's Player page find it by this.
	constexpr const char* PLAYER_SECTION = "player";

	// GUI thread. VP's Player shortcuts as configured, for the plugin's own
	// remote page (accelerator.key 0 = cleared). Kept, sent to the active
	// device if it is the Player, and sent again at every Player start.
	struct PlayerKey
	{
		std::string name;     // [shortcuts] key, e.g. "player_play_pause"
		ACCEL accelerator;
	};
	void SetPlayerKeys(const std::vector<PlayerKey>& keys, ACaptureDevice* activeDevice);

	// The "keys ..." command line last set; empty before the first SetPlayerKeys.
	const std::string& PlayerKeysCommand();

	// GUI thread, before each capture start. The display VP is fullscreen on,
	// whose desktop mode a plugin's idle picture takes (idle_format).
	void SetFullscreenMonitor(HMONITOR monitor);

	// That display's current desktop mode as "<w>x<h>@<num>/<den> sdr|pq",
	// pq when Windows HDR is on for it; empty if it cannot be read (the
	// plugin then uses its own fallback). why receives the reason if empty.
	std::string DesktopModeFormat(std::string& why);

	// For the configuration editor: plugin names and their inputs. Reads each
	// plugin's function table only; never creates an instance.
	void AppendDeviceNames(std::vector<std::wstring>& names);
	bool IsDeviceName(const std::wstring& deviceName);
	std::vector<std::wstring> ConnectionNames(const std::wstring& deviceName);
}
