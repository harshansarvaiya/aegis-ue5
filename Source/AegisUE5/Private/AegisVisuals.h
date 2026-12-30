#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace AegisVisuals
{
	inline UStaticMeshComponent* SpawnShape(
		AActor* Owner,
		USceneComponent* Parent,
		const TCHAR* AssetPath,
		const FName& CompName,
		const FVector& RelLoc,
		const FRotator& RelRot,
		const FVector& RelScale,
		const FLinearColor& Color,
		bool bCollide = false)
	{
		UStaticMeshComponent* Comp = NewObject<UStaticMeshComponent>(Owner, CompName);
		Comp->SetupAttachment(Parent);
		Comp->RegisterComponent();
		if (UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, AssetPath))
		{
			Comp->SetStaticMesh(Mesh);
		}
		Comp->SetRelativeLocation(RelLoc);
		Comp->SetRelativeRotation(RelRot);
		Comp->SetRelativeScale3D(RelScale);
		Comp->SetCastShadow(true);
		if (!bCollide)
		{
			Comp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}

		if (UMaterialInterface* BaseMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMat, Comp);
			MID->SetVectorParameterValue(TEXT("Color"), Color);
			Comp->SetMaterial(0, MID);
		}
		return Comp;
	}
}
