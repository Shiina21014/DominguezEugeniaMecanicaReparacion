#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RepairData.h"
#include "RepairableInterface.generated.h"

UINTERFACE(BlueprintType)
class REPARACION_API URepairableInterface : public UInterface
{
	GENERATED_BODY()
};

class REPARACION_API IRepairableInterface
{
	GENERATED_BODY()
	
	public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Repair")
	bool CanBeRepaired() const;
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Repair")
	FRepairData GetRepairData() const;
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Repair")
	void OnRepairStarted();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Repair")
	void OnRepairProgress(float Progress01);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Repair")
	void OnRepairCancelled();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Repair")
	void OnRepairCompleted();
};
