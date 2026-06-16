#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RepairData.h"
#include "RepairToolComponent.generated.h"

class UCameraComponent;
class URepairCodexComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRepairTargetDetected, AActor*, Target);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRepairTargetLost);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRepairProgressChanged, AActor*, Target, float, Progress01);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRepairFinished, AActor*,Target, const FRepairData&, RepairData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRepairCancelled, AActor*, PreviousTarget);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class REPARACION_API URepairToolComponent : public UActorComponent
{
	GENERATED_BODY()
	
	public:
	URepairToolComponent();
	
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, Category = "Repair Tool")
	void StartRepairInput();
	
	UFUNCTION(BlueprintCallable, Category = "Repair Tool")
	void StopRepairInput();
	
	UPROPERTY(BlueprintAssignable, Category = "Repair Tool")
	FOnRepairTargetDetected OnTargetDetected;
	
	UPROPERTY(BlueprintAssignable, Category = "Repair Tool")
	FOnRepairTargetLost OnTargetLost;
	
	UPROPERTY(BlueprintAssignable, Category = "Repair Tool")
	FOnRepairProgressChanged OnRepairProgressChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "Repair Tool")
	FOnRepairFinished OnRepairFinished;
	
	UPROPERTY(BlueprintAssignable, Category = "Repair Tool")
	FOnRepairCancelled OnRepairCancelled;
	
	protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair Tool")
	float TraceDistance = 600.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair Tool")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair Tool")
	bool bDrawDebugTrace = false;
	
private:
	UPROPERTY()
	AActor* CurrentTarget = nullptr;
	
	UPROPERTY()
	AActor* RepairingTarget = nullptr;
	
	UPROPERTY()
	URepairCodexComponent* CodexComponent = nullptr;
	
	bool bRepairInputHeld = false;
	float CurrentRepairTime = 0.0f;
	
	void UpdateTrace();
	void UpdateRepair(float DeltaTime);
	void CancelRepair();
	
	bool IsValidRepairTarget(AActor* Actor) const;
	FRepairData GetTargetRepairData(AActor* Actor) const;
	UCameraComponent* FindOwnerCamera() const;
};