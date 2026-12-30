#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AegisGameMode.generated.h"

class UStaticMesh;
class UMaterialInterface;

UCLASS()
class AEGISUE5_API AAegisGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAegisGameMode();

	// Hard references guarantee Unreal Cooker includes basic engine primitives & materials in standalone Windows .exe builds
	UPROPERTY() TObjectPtr<UStaticMesh> CubeAsset;
	UPROPERTY() TObjectPtr<UStaticMesh> SphereAsset;
	UPROPERTY() TObjectPtr<UStaticMesh> CylinderAsset;
	UPROPERTY() TObjectPtr<UStaticMesh> ConeAsset;
	UPROPERTY() TObjectPtr<UMaterialInterface> BasicColorMatAsset;

protected:
	virtual void BeginPlay() override;
};
