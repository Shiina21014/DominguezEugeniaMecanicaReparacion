#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RepairData.h"
#include "RepairCodexComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRepairRegistered, const FRepairData&, RepairData);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class REPARACION_API URepairCodexComponent : public UActorComponent
{
	GENERATED_BODY()
	
	public:
	URepairCodexComponent();
	
	UPROPERTY(BlueprintAssignable, Category = "Repair Codex")
	FOnRepairRegistered OnRepairRegistered;
	
	UFUNCTION(BlueprintCallable, Category = "Repair Codex")
	bool RegisterRepair(const FRepairData& RepairData);
	
	UFUNCTION(BlueprintCallable, Category = "Repair Codex")
	bool HasRepair(FName RepairId) const;
	
	UFUNCTION(BlueprintCallable, Category = "Repair Codex")
	const TArray<FRepairData>& GetRepairedEntries() const;
	
	private:
	UPROPERTY(VisibleAnywhere, Category = "Repair Codex")
	TArray<FRepairData> RepairedEntries;
};