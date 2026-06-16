#include "RepairableActor.h"
#include "Public/RepairableActor.h"
#include "Components/TextRenderComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"

ARepairableActor::ARepairableActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);
	
	StatusText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("StatusText"));
	StatusText->SetupAttachment(RootComponent);
	
	StatusText->SetRelativeLocation(FVector(0.0f, 0.0f, 120.0f));
	StatusText->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
	StatusText->SetHorizontalAlignment(EHTA_Center);
	StatusText->SetTextRenderColor(FColor::Red);
	StatusText->SetWorldSize(35.0f);
	StatusText->SetText(FText::FromString(TEXT("Objeto roto")));
	
}

bool ARepairableActor::CanBeRepaired_Implementation() const
{
	return !bRepaired;
}

FRepairData ARepairableActor::GetRepairData_Implementation() const
{
	return RepairData;
}

void ARepairableActor::OnRepairStarted_Implementation()
{
	SetDebugColor(RepairingColor);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Yellow, FString::Printf(TEXT("Reparando %s"), *RepairData.DisplayName.ToString()));
	}
}

void ARepairableActor::OnRepairProgress_Implementation(float Progress01)
{
	const int32 Percent = FMath::RoundToInt(Progress01 * 100.0f);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(25, 0.05f, FColor::Cyan, FString::Printf(TEXT("Progreso de Reparacion: %d%%"), Percent));
	}
}

void ARepairableActor::OnRepairCancelled_Implementation()
{
	SetDebugColor(FLinearColor::White);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Red, TEXT ("REPARACION CANCELADA"));
	}
}

void ARepairableActor::OnRepairCompleted_Implementation()
{
	bRepaired = true;
	
	if (StatusText)
	{
		StatusText->SetText(FText::FromString(TEXT("Reparado")));
		StatusText->SetTextRenderColor(FColor::Green);
	}
	SetDebugColor(RepairedColor);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Objeto Reparado: %s"), *RepairData.DisplayName.ToString()));
	}
}

void ARepairableActor::SetDebugColor(const FLinearColor& Color)
{
	if (!MeshComp)
	{
		return;
	}
	
	MeshComp->SetVectorParameterValueOnMaterials(TEXT("BaseColor"), FVector(Color));
}
