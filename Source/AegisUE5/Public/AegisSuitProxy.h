#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AegisSuitProxy.generated.h"

class UStaticMeshComponent;
class UPointLightComponent;
class USceneComponent;

UCLASS()
class AEGISUE5_API AAegisSuitProxy : public AActor
{
	GENERATED_BODY()

public:
	AAegisSuitProxy();

	virtual void Tick(float DeltaSeconds) override;

	// 0.0 = completely closed armor, 1.0 = clamshell armor plates flared wide open
	void SetOpenFraction(float NewOpen);
	void SetFlightThrusters(bool bFiring);
	float GetOpenFraction() const { return OpenFraction; }

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> RootPivot;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> SpineCore;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ChestPlate;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> BackPack;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> HelmetDome;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> FaceMask;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ShoulderLeft;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ShoulderRight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> GauntletLeft;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> GauntletRight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ThighLeft;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ThighRight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> BootLeft;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> BootRight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ArcReactorCore;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPointLightComponent> ThrusterLight;

	float OpenFraction = 0.72f;
	bool bThrustersActive = false;

	void BuildSuitHierarchy();
};
