#include "core/commands/Command.hpp"
#include "game/gta/Natives.hpp"
#include "core/frontend/Notifications.hpp"
#include "game/gta/Stats.hpp"
#include "core/localization/Translator.hpp"

namespace YimMenu::Features
{
	class Unlockalltattoos : public Command
	{
		using Command::Command;
		virtual void OnCall() override
		{
			if (*Pointers.IsSessionStarted)
			{
				Stats::SetPackedBoolRange(41273, 41284, true);
				Stats::SetPackedBool(15737, true);
				Stats::SetPackedBool(15887, true);
				Stats::SetPackedBoolRange(54615, 54634, true);
				Stats::SetPackedBoolRange(15456, 15460, true);
				Stats::SetPackedBoolRange(36920, 36922, true);
				Stats::SetPackedBoolRange(15700, 15800, true);
				Stats::SetPackedBoolRange(50000, 51000, true);
				Stats::SetInt("MPX_AWD_100_HEADSHOTS", 1000);
				Stats::SetInt("MPX_PLAYER_HEADSHOTS", 1000);
				Stats::SetInt("MPX_AWD_100_KILLS", 1000);
				Stats::SetInt("MPX_AWD_100_WINS", 1000);
				Stats::SetInt("MPX_AWD_50_KILLS", 1000);
				STATS::STAT_SAVE(0, 0, 3, 0);
			}
			else
			{
				Notifications::Show("YimMenuV2", TR("You Must be Online"), NotificationType::Error);
			}
		}
	};
	static Unlockalltattoos _Unlockalltattoos{
	    "unlockalltattoos",
	    TR("Unlock All Tattoos"),
	    TR("Unlocks every tattoo")};
}

