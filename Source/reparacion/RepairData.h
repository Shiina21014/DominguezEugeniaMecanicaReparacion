#pragma once

#include "CoreMinimal.h"
#include "RepairData.generated.h"

USTRUCT(BlueprintType)
struct FRepairData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair")
	FName RepairId = NAME_None;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair")
	FText DisplayName;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair", meta = (MultiLine = "true"))
	FText Description;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair", meta = (ClampMin = "0.1"))
	float RequiredRepairTime = 3.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair")
	int32 CodexPoints = 1;
};