#include "core/commands/Command.hpp"
#include "game/gta/Natives.hpp"
#include "core/frontend/Notifications.hpp"
#include "game/gta/Stats.hpp"
#include "core/backend/ScriptMgr.hpp"
#include "game/gta/data/Stats.h"
#include "core/localization/Translator.hpp"
namespace YimMenu::Features
{
	class UnlockCareerProgress : public Command
	{
		using Command::Command;

		virtual void OnCall() override
		{
			if (*Pointers.IsSessionStarted)
			{
				for (const auto& stat : careerStats)
				{
					switch (stat->type)
					{
					case StatType::Int:
					{
						const auto typedStat = std::static_pointer_cast<IntStat>(stat);
						Stats::SetInt(typedStat->name, typedStat->value);
						break;
					}
					case StatType::Bool:
					{
						const auto typedStat = std::static_pointer_cast<BoolStat>(stat);
						Stats::SetBool(typedStat->name, true);
						break;
					}
					case StatType::Float:
					{
						const auto typedStat = std::static_pointer_cast<FloatStat>(stat);
						Stats::SetFloat(typedStat->name, typedStat->value);
						break;
					}
					case StatType::PackedBool:
					{
						const auto typedStat = std::static_pointer_cast<PackedBoolStat>(stat);
						Stats::SetPackedBool(typedStat->index, true);
						break;
					}
					case StatType::PackedInt:
					{
						const auto typedStat = std::static_pointer_cast<PackedIntStat>(stat);
						Stats::SetPackedInt(typedStat->index, typedStat->value);
						break;
					}
					case StatType::PackedBoolRange:
					{
						const auto typedStat = std::static_pointer_cast<PackedBoolRangeStat>(stat);
						Stats::SetPackedBoolRange(typedStat->from, typedStat->to, true);
						break;
					}
					case StatType::IntBit:
					{
						const auto typedStat = std::static_pointer_cast<IntBitStat>(stat);
						Stats::SetMaskedBool(typedStat->name, typedStat->bit, true);
						break;
					}
					case StatType::IntBits:
					{
						const auto typedStat = std::static_pointer_cast<IntBitsStat>(stat);
						Stats::SetMaskedInt(typedStat->name, 0, 32, typedStat->num);
						break;
					}
					case StatType::None:
						break;
					}
				}
				Stats::SaveStats();
			}
			else

			{
				Notifications::Show("YimMenuV2", "You Must be Online", NotificationType::Error);
			}
		}
	};
	static UnlockCareerProgress _UnlockCareerProgress{
	    "unlockallcareerprogress",
	    TR("Unlock All Career Progress"),
	    TR("Completes all Career Progress categories")};
 }
