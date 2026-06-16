#include "RepairCodexComponent.h"
#include "Public/RepairCodexComponent.h"

#include "ToolMenusEditor.h"
#include "Tests/ToolMenusTestUtilities.h"

URepairCodexComponent::URepairCodexComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool URepairCodexComponent::RegisterRepair(const FRepairData& RepairData)
{
	if (RepairData.RepairId.IsNone() || HasRepair(RepairData.RepairId))
	{
		return false;
	}
	RepairedEntries.Add(RepairData);
	OnRepairRegistered.Broadcast(RepairData);
	return true;
}

bool URepairCodexComponent::HasRepair(FName RepairId) const
{
	return RepairedEntries.ContainsByPredicate([RepairId](const FRepairData& Entry)
	{
		return Entry.RepairId == RepairId;
	});
}

const TArray<FRepairData>& URepairCodexComponent::GetRepairedEntries() const
{
	return RepairedEntries;
}