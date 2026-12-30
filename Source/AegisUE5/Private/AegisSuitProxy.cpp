#include "AegisSuitProxy.h"
#include "AegisVisuals.h"
#include "Components/PointLightComponent.h"

AAegisSuitProxy::AAegisSuitProxy()
{
	PrimaryActorTick.bCanEverTick = true;

	RootPivot = CreateDefaultSubobject<USceneComponent>(TEXT("RootPivot"));
	RootComponent = RootPivot;

	ThrusterLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("ThrusterLight"));
	ThrusterLight->SetupAttachment(RootPivot);
	ThrusterLight->SetRelativeLocation(FVector(0.f, 0.f, 20.f));
	ThrusterLight->SetLightColor(FLinearColor(0.25f, 0.85f, 1.f));
	ThrusterLight->SetIntensity(0.f);
	ThrusterLight->SetAttenuationRadius(650.f);
}

void AAegisSuitProxy::BeginPlay()
{
	Super::BeginPlay();
	BuildSuitHierarchy();
	SetOpenFraction(OpenFraction);
}

void AAegisSuitProxy::BuildSuitHierarchy()
{
	const FLinearColor RedArmor(0.62f, 0.06f, 0.05f);
	const FLinearColor GoldArmor(0.88f, 0.65f, 0.16f);
	const FLinearColor Titanium(0.14f, 0.16f, 0.2f);
	const FLinearColor CyanCore(0.45f, 0.96f, 1.f);

	SpineCore = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("SpineCore"), FVector(0.f, 0.f, 110.f), FRotator::ZeroRotator, FVector(0.30f, 0.22f, 0.52f), Titanium);
	ChestPlate = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("ChestPlate"), FVector(12.f, 0.f, 126.f), FRotator::ZeroRotator, FVector(0.22f, 0.42f, 0.36f), RedArmor);
	ArcReactorCore = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("ArcCore"), FVector(24.f, 0.f, 130.f), FRotator(90.f, 0.f, 0.f), FVector(0.14f, 0.14f, 0.05f), CyanCore);
	BackPack = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("BackPack"), FVector(-16.f, 0.f, 124.f), FRotator::ZeroRotator, FVector(0.18f, 0.34f, 0.38f), RedArmor);

	HelmetDome = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("HelmetDome"), FVector(0.f, 0.f, 162.f), FRotator::ZeroRotator, FVector(0.24f, 0.22f, 0.27f), RedArmor);
	FaceMask = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("FaceMask"), FVector(12.f, 0.f, 162.f), FRotator::ZeroRotator, FVector(0.12f, 0.18f, 0.22f), GoldArmor);

	ShoulderLeft = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("ShoulderL"), FVector(0.f, -28.f, 138.f), FRotator::ZeroRotator, FVector(0.20f, 0.18f, 0.18f), RedArmor);
	ShoulderRight = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("ShoulderR"), FVector(0.f, 28.f, 138.f), FRotator::ZeroRotator, FVector(0.20f, 0.18f, 0.18f), RedArmor);
	GauntletLeft = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("GauntletL"), FVector(4.f, -32.f, 102.f), FRotator::ZeroRotator, FVector(0.13f, 0.13f, 0.44f), RedArmor);
	GauntletRight = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("GauntletR"), FVector(4.f, 32.f, 102.f), FRotator::ZeroRotator, FVector(0.13f, 0.13f, 0.44f), RedArmor);

	ThighLeft = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("ThighL"), FVector(0.f, -12.f, 70.f), FRotator::ZeroRotator, FVector(0.17f, 0.17f, 0.44f), GoldArmor);
	ThighRight = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("ThighR"), FVector(0.f, 12.f, 70.f), FRotator::ZeroRotator, FVector(0.17f, 0.17f, 0.44f), GoldArmor);
	BootLeft = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("BootL"), FVector(0.f, -12.f, 24.f), FRotator::ZeroRotator, FVector(0.16f, 0.16f, 0.42f), RedArmor);
	BootRight = AegisVisuals::SpawnShape(this, RootPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("BootR"), FVector(0.f, 12.f, 24.f), FRotator::ZeroRotator, FVector(0.16f, 0.16f, 0.42f), RedArmor);
}

void AAegisSuitProxy::SetOpenFraction(float NewOpen)
{
	OpenFraction = FMath::Clamp(NewOpen, 0.f, 1.f);
	if (!ChestPlate) return;

	// Separate plates outward mechanically as OpenFraction -> 1
	ChestPlate->SetRelativeLocation(FVector(12.f + 34.f * OpenFraction, 0.f, 126.f + 6.f * OpenFraction));
	ChestPlate->SetRelativeRotation(FRotator(-22.f * OpenFraction, 0.f, 0.f));
	if (ArcReactorCore)
	{
		ArcReactorCore->SetRelativeLocation(FVector(24.f + 34.f * OpenFraction, 0.f, 130.f + 6.f * OpenFraction));
		ArcReactorCore->SetRelativeRotation(FRotator(90.f - 22.f * OpenFraction, 0.f, 0.f));
	}

	BackPack->SetRelativeLocation(FVector(-16.f - 36.f * OpenFraction, 0.f, 124.f));
	BackPack->SetRelativeRotation(FRotator(25.f * OpenFraction, 0.f, 0.f));

	FaceMask->SetRelativeLocation(FVector(12.f + 22.f * OpenFraction, 0.f, 162.f + 24.f * OpenFraction));
	FaceMask->SetRelativeRotation(FRotator(-55.f * OpenFraction, 0.f, 0.f));

	ShoulderLeft->SetRelativeLocation(FVector(0.f, -28.f - 28.f * OpenFraction, 138.f + 16.f * OpenFraction));
	ShoulderRight->SetRelativeLocation(FVector(0.f, 28.f + 28.f * OpenFraction, 138.f + 16.f * OpenFraction));
	GauntletLeft->SetRelativeLocation(FVector(4.f, -32.f - 26.f * OpenFraction, 102.f));
	GauntletRight->SetRelativeLocation(FVector(4.f, 32.f + 26.f * OpenFraction, 102.f));

	ThighLeft->SetRelativeLocation(FVector(10.f * OpenFraction, -12.f - 18.f * OpenFraction, 70.f));
	ThighRight->SetRelativeLocation(FVector(10.f * OpenFraction, 12.f + 18.f * OpenFraction, 70.f));
	BootLeft->SetRelativeLocation(FVector(-12.f * OpenFraction, -12.f - 14.f * OpenFraction, 24.f));
	BootRight->SetRelativeLocation(FVector(-12.f * OpenFraction, 12.f + 14.f * OpenFraction, 24.f));
}

void AAegisSuitProxy::SetFlightThrusters(bool bFiring)
{
	bThrustersActive = bFiring;
	if (ThrusterLight)
	{
		ThrusterLight->SetIntensity(bFiring ? 8500.f : 1200.f);
	}
}

void AAegisSuitProxy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
