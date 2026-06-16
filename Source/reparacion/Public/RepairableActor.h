#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RepairableInterface.h"
#include "Components/TextRenderComponent.h"
#include "RepairableActor.generated.h"


UCLASS()
class REPARACION_API ARepairableActor : public AActor, public IRepairableInterface
{
	GENERATED_BODY()
	
	public:
	ARepairableActor();
	
	virtual bool CanBeRepaired_Implementation() const override;
	virtual FRepairData GetRepairData_Implementation() const override;
	virtual void OnRepairStarted_Implementation() override;
	virtual void OnRepairProgress_Implementation(float Progress01) override;
	virtual void OnRepairCancelled_Implementation() override;
	virtual void OnRepairCompleted_Implementation() override;
	
	protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UTextRenderComponent* StatusText;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair")
	FRepairData RepairData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Repair")
	bool bRepaired = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair")
	FLinearColor RepairingColor = FLinearColor::Yellow;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Repair")
	FLinearColor RepairedColor = FLinearColor::Green;

	private:
	void SetDebugColor(const FLinearColor& Color);
};