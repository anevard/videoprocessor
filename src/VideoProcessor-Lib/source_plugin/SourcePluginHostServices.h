#pragma once

// What a source plugin's host calls reach: VP's main window, registered here for
// its life. Every call comes on a plugin's own thread and may block.
// readback, select_profile and get_profile reach it too.

#include <atomic>
#include <cstdint>
#include <string>

#include <source_plugin/vp_source_plugin.h>

class ISourcePluginHostServices
{
public:
	virtual ~ISourcePluginHostServices() = default;

	virtual int32_t Readback(uint64_t sourceFrame, const vp_source_rect& rect,
		uint32_t flags, uint32_t timeoutMs, vp_source_readback& out) = 0;
	virtual int32_t WaitPresented(uint64_t sourceFrame, uint32_t timeoutMs,
		vp_source_presented& out) = 0;
	// profile nullptr: release every pick made through this call.
	virtual int32_t SelectProfile(const char* groupUtf8, const char* profileUtf8) = 0;
	// The profiles in force in the group, comma separated.
	virtual int32_t GetProfile(const char* groupUtf8, std::string& profiles) = 0;
};

namespace SourcePluginHostServices
{
	inline std::atomic<ISourcePluginHostServices*>& Slot()
	{
		static std::atomic<ISourcePluginHostServices*> services{ nullptr };
		return services;
	}

	// nullptr only once the capture input is removed: no plugin thread still calls.
	inline void Set(ISourcePluginHostServices* services)
	{
		Slot().store(services, std::memory_order_release);
	}

	inline ISourcePluginHostServices* Get()
	{
		return Slot().load(std::memory_order_acquire);
	}
}
