#include "Public/RepairToolComponent.h"

#include "AudioMixerBlueprintLibrary.h"
#include "RepairableInterface.h"
#include "Camera/CameraComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/RendererSettings.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Public/RepairableInterface.h"
#include "Public/RepairCodexComponent.h"

URepairToolComponent::URepairToolComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void URepairToolComponent::BeginPlay()
{
	Super::BeginPlay();
	
	CodexComponent = GetOwner()->FindComponentByClass<URepairCodexComponent>();
}

void URepairToolComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	UpdateTrace();
	UpdateRepair(DeltaTime);
}

void URepairToolComponent::StartRepairInput()
{
	bRepairInputHeld = true;
}

void URepairToolComponent::StopRepairInput()
{
	bRepairInputHeld = false;
	
	if (RepairingTarget && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Orange, TEXT("REPARACION DETENIDA"));
	}
}

void URepairToolComponent::UpdateTrace()
{
	UCameraComponent* Camera = FindOwnerCamera();
	
	if (!Camera)
	{
		return;
	}

const FVector Start = Camera->GetComponentLocation();
const FVector End = Start + Camera->GetForwardVector() * TraceDistance;

FHitResult Hit;
FCollisionQueryParams Params;
Params.AddIgnoredActor(GetOwner());

const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, TraceChannel, Params);

AActor* HitActor = bHit ? Hit.GetActor() : nullptr;
AActor* NewTarget = IsValidRepairTarget(HitActor) ? HitActor : nullptr;

if (bDrawDebugTrace)
{
	const FColor TraceColor = NewTarget ? FColor::Green : FColor::Red; DrawDebugLine(GetWorld(), Start, End, TraceColor, false, 0.05f, 0, 1.5f);
}

if (NewTarget != CurrentTarget)
{
	if (!NewTarget)
	{
		OnTargetLost.Broadcast();
	}
	else
	{
		OnTargetDetected.Broadcast(NewTarget);
	}
	
	if (RepairingTarget && NewTarget != RepairingTarget)
	{
		CancelRepair();
	}
	
	CurrentTarget = NewTarget;
}
}

void URepairToolComponent::UpdateRepair(float DeltaTime)
{
	if (!bRepairInputHeld || !CurrentTarget)
	{
		return;
	}
	
	if (!RepairingTarget)
	{
		RepairingTarget = CurrentTarget;
		CurrentRepairTime = 0.0f;
		
		IRepairableInterface::Execute_OnRepairStarted(RepairingTarget);
	}
	
	if  (RepairingTarget != CurrentTarget || !IsValidRepairTarget(RepairingTarget))
	{
		CancelRepair();
		return;
	}
	
	const FRepairData RepairData = GetTargetRepairData(RepairingTarget);
	const float RequiredTime = FMath::Max(RepairData.RequiredRepairTime, 0.1f);
	
	CurrentRepairTime += DeltaTime;
	
	const float Progress01 = FMath::Clamp(CurrentRepairTime * RequiredTime, 0.0f, 1.0f);
	
	IRepairableInterface::Execute_OnRepairProgress(RepairingTarget, Progress01);
	OnRepairProgressChanged.Broadcast(RepairingTarget, Progress01);
	
	if (Progress01 >= 1.0f)
	{
		IRepairableInterface::Execute_OnRepairCompleted(RepairingTarget);
		
		if (CodexComponent)
		{
			CodexComponent->RegisterRepair(RepairData);
		}
		
		OnRepairFinished.Broadcast(RepairingTarget, RepairData);
		
		RepairingTarget = nullptr;
		CurrentRepairTime = 0.0f;
		bRepairInputHeld = false;
	}
}

void URepairToolComponent::CancelRepair()
{
	if (!RepairingTarget)
	{
		CurrentRepairTime = 0.0f;
		return;
	}
	AActor* PreviousTarget = RepairingTarget;
	
	IRepairableInterface::Execute_OnRepairCompleted(PreviousTarget);
	
	RepairingTarget = nullptr;
	CurrentRepairTime = 0.0f;
	
	OnRepairCancelled.Broadcast(PreviousTarget);
}

bool URepairToolComponent::IsValidRepairTarget(AActor* Actor) const
{
	if (!Actor || !Actor->GetClass()->ImplementsInterface(URepairableInterface::StaticClass()))
	{
		return false;
	}
	
	return IRepairableInterface::Execute_CanBeRepaired(Actor);
}	
	FRepairData URepairToolComponent::GetTargetRepairData(AActor* Actor) const
	{
		if (!Actor || !Actor->GetClass()->ImplementsInterface(URepairableInterface::StaticClass()))
		{
			return FRepairData();
		}
		
		return IRepairableInterface::Execute_GetRepairData(Actor);
	}
	
	UCameraComponent* URepairToolComponent::FindOwnerCamera() const
{
	if (!GetOwner())
	{
		return nullptr;
	}
	
	return GetOwner()->FindComponentByClass<UCameraComponent>();
}
