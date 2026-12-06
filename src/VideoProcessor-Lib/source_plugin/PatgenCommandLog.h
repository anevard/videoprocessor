#pragma once

// TEMPORARY: logs every Patterns page command VP answers, with the sending PC
// and VP's answer, to find why a typed value can do nothing. Remove this file
// and its uses in ConfigurationRpcServer.cpp once found. The page's polls are
// not logged: they would bury the commands.

#include <string>

namespace PatgenCommandLog
{
	constexpr const char* Prefix = "pattern.";
	constexpr const char* Poll = "pattern.chart_showing";
	constexpr const char* RawPoll = "pattern.raw_state";
	constexpr const char* OneToOnePoll = "pattern.one_to_one_state";
	constexpr const char* LoopArmPoll = "pattern.loop_arm_state";
	constexpr const char* LowLatencyPoll = "pattern.low_latency_state";

	inline bool Logged(const std::string& action)
	{
		return action.rfind(Prefix, 0) == 0 && action != Poll && action != RawPoll &&
			action != OneToOnePoll && action != LoopArmPoll && action != LowLatencyPoll;
	}

	inline std::string Line(const std::string& from, const std::string& action,
		bool accepted, const std::string& answer)
	{
		std::string line = "Patterns page command from " + (from.empty() ? std::string("an unknown PC") : from) +
			": \"" + action.substr(std::string(Prefix).size()) + "\"";
		if (accepted) return line + " accepted";
		return line + " NOT applied: " + (answer.empty() ? std::string("no answer") : answer);
	}
}
