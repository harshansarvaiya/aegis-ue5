#include "AegisStarkCharacter.h"
#include "AegisSuitProxy.h"
#include "AegisNPCCharacter.h"
#include "AegisCityManager.h"
#include "AegisVisuals.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "Engine/DamageEvents.h"
#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "DrawDebugHelpers.h"

AAegisStarkCharacter::AAegisStarkCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(38.f, 92.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 340.f;
	CameraBoom->SocketOffset = FVector(0.f, 48.f, 62.f);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 14.f;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	TonyRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TonyRoot"));
	TonyRoot->SetupAttachment(GetCapsuleComponent());
	TonyRoot->SetRelativeLocation(FVector(0.f, 0.f, -92.f));
	TonyRoot->SetVisibility(false, true);

	SuitRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SuitRoot"));
	SuitRoot->SetupAttachment(GetCapsuleComponent());
	SuitRoot->SetRelativeLocation(FVector(0.f, 0.f, -92.f));

	ReactorLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("ReactorLight"));
	ReactorLight->SetupAttachment(SuitRoot);
	ReactorLight->SetRelativeLocation(FVector(24.f, 0.f, 128.f));
	ReactorLight->SetLightColor(FLinearColor(0.32f, 0.92f, 1.f));
	ReactorLight->SetIntensity(2600.f);
	ReactorLight->SetAttenuationRadius(450.f);

	UpdateMovementTuning();
}

void AAegisStarkCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (GetActorLocation().Z < 95.f)
	{
		SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, 108.f));
	}
	BuildHeroVisuals();
	UpdateMovementTuning();
	PawnClientRestart();
}

void AAegisStarkCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();
	BuildRuntimeInput();
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsys = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (RuntimeMappingContext)
			{
				Subsys->ClearAllMappings();
				Subsys->AddMappingContext(RuntimeMappingContext, 0);
			}
		}
	}
}

void AAegisStarkCharacter::BuildRuntimeInput()
{
	if (!RuntimeMappingContext)
	{
		RuntimeMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_AegisRuntime"));

		auto MakeAction = [&](const TCHAR* Name, EInputActionValueType Type) -> UInputAction*
		{
			UInputAction* Act = NewObject<UInputAction>(this, Name);
			Act->ValueType = Type;
			return Act;
		};

		IA_MoveForward  = MakeAction(TEXT("IA_MoveForward"), EInputActionValueType::Axis1D);
		IA_MoveRight    = MakeAction(TEXT("IA_MoveRight"), EInputActionValueType::Axis1D);
		IA_LookYaw      = MakeAction(TEXT("IA_LookYaw"), EInputActionValueType::Axis1D);
		IA_LookPitch    = MakeAction(TEXT("IA_LookPitch"), EInputActionValueType::Axis1D);
		IA_JumpClimb    = MakeAction(TEXT("IA_JumpClimb"), EInputActionValueType::Axis1D);
		IA_BoostSprint  = MakeAction(TEXT("IA_BoostSprint"), EInputActionValueType::Boolean);
		IA_ToggleFlight = MakeAction(TEXT("IA_ToggleFlight"), EInputActionValueType::Boolean);
		IA_ToggleSuit   = MakeAction(TEXT("IA_ToggleSuit"), EInputActionValueType::Boolean);
		IA_PrimaryFire  = MakeAction(TEXT("IA_PrimaryFire"), EInputActionValueType::Boolean);
		IA_SecondaryBeam= MakeAction(TEXT("IA_SecondaryBeam"), EInputActionValueType::Boolean);
		IA_MeleeStrike  = MakeAction(TEXT("IA_MeleeStrike"), EInputActionValueType::Boolean);
		IA_Dodge        = MakeAction(TEXT("IA_Dodge"), EInputActionValueType::Boolean);
		IA_Shockwave    = MakeAction(TEXT("IA_Shockwave"), EInputActionValueType::Boolean);

		auto MapNeg = [&](UInputAction* Act, FKey Key)
		{
			FEnhancedActionKeyMapping& M = RuntimeMappingContext->MapKey(Act, Key);
			M.Modifiers.Add(NewObject<UInputModifierNegate>(RuntimeMappingContext));
		};

		RuntimeMappingContext->MapKey(IA_MoveForward, EKeys::W);
		MapNeg(IA_MoveForward, EKeys::S);
		RuntimeMappingContext->MapKey(IA_MoveRight, EKeys::D);
		MapNeg(IA_MoveRight, EKeys::A);
		RuntimeMappingContext->MapKey(IA_LookYaw, EKeys::MouseX);
		MapNeg(IA_LookPitch, EKeys::MouseY);
		RuntimeMappingContext->MapKey(IA_JumpClimb, EKeys::SpaceBar);
		MapNeg(IA_JumpClimb, EKeys::LeftControl);
		MapNeg(IA_JumpClimb, EKeys::C);
		RuntimeMappingContext->MapKey(IA_BoostSprint, EKeys::LeftShift);
		RuntimeMappingContext->MapKey(IA_ToggleFlight, EKeys::F);
		RuntimeMappingContext->MapKey(IA_ToggleSuit, EKeys::Y);
		RuntimeMappingContext->MapKey(IA_PrimaryFire, EKeys::LeftMouseButton);
		RuntimeMappingContext->MapKey(IA_SecondaryBeam, EKeys::RightMouseButton);
		RuntimeMappingContext->MapKey(IA_MeleeStrike, EKeys::J);
		RuntimeMappingContext->MapKey(IA_Dodge, EKeys::L);
		RuntimeMappingContext->MapKey(IA_Shockwave, EKeys::Q);
	}
}

void AAegisStarkCharacter::BuildHeroVisuals()
{
	// 1. Armored Iron Man visual silhouette (overridden seamlessly when artist assigns custom SkeletalMesh)
	const FLinearColor RedArmor(0.62f, 0.06f, 0.05f);
	const FLinearColor GoldArmor(0.88f, 0.65f, 0.16f);
	const FLinearColor CyanCore(0.45f, 0.96f, 1.f);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("SuitChest"), FVector(0.f, 0.f, 122.f), FRotator::ZeroRotator, FVector(0.32f, 0.44f, 0.56f), RedArmor);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("SuitArc"), FVector(16.f, 0.f, 130.f), FRotator(90.f, 0.f, 0.f), FVector(0.14f, 0.14f, 0.06f), CyanCore);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("SuitHelmet"), FVector(0.f, 0.f, 164.f), FRotator::ZeroRotator, FVector(0.24f, 0.22f, 0.26f), RedArmor);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("SuitFaceplate"), FVector(10.f, 0.f, 164.f), FRotator::ZeroRotator, FVector(0.10f, 0.16f, 0.18f), GoldArmor);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("SuitArmL"), FVector(0.f, -31.f, 118.f), FRotator::ZeroRotator, FVector(0.13f, 0.13f, 0.56f), RedArmor);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("SuitArmR"), FVector(0.f, 31.f, 118.f), FRotator::ZeroRotator, FVector(0.13f, 0.13f, 0.56f), RedArmor);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("SuitLegL"), FVector(0.f, -12.f, 48.f), FRotator::ZeroRotator, FVector(0.17f, 0.17f, 0.88f), GoldArmor);
	AegisVisuals::SpawnShape(this, SuitRoot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("SuitLegR"), FVector(0.f, 12.f, 48.f), FRotator::ZeroRotator, FVector(0.17f, 0.17f, 0.88f), GoldArmor);

	// 2. Sculpted Tony Stark articulated GTA-inspired civilian rig (facing UE +X forward!)
	auto MakePivot = [&](const TCHAR* Name, USceneComponent* Parent, const FVector& Loc) -> USceneComponent*
	{
		USceneComponent* P = NewObject<USceneComponent>(this, Name);
		P->SetupAttachment(Parent);
		P->RegisterComponent();
		P->SetRelativeLocation(Loc);
		return P;
	};

	const FLinearColor Jacket(0.14f, 0.18f, 0.25f);
	const FLinearColor Shirt(0.24f, 0.28f, 0.36f);
	const FLinearColor Jeans(0.12f, 0.18f, 0.26f);
	const FLinearColor Skin(0.80f, 0.58f, 0.45f);
	const FLinearColor Hair(0.10f, 0.07f, 0.05f);
	const FLinearColor LensBlue(0.12f, 0.35f, 0.56f);
	const FLinearColor Shoes(0.10f, 0.11f, 0.14f);

	TonyHips = MakePivot(TEXT("TonyHips"), TonyRoot, FVector(0.f, 0.f, 90.f));
	AegisVisuals::SpawnShape(this, TonyHips, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("TonyPelvis"), FVector::ZeroVector, FRotator::ZeroRotator, FVector(0.22f, 0.32f, 0.16f), Jeans);

	TonyChest = MakePivot(TEXT("TonyChest"), TonyHips, FVector(0.f, 0.f, 14.f));
	AegisVisuals::SpawnShape(this, TonyChest, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("TonyShirt"), FVector(2.f, 0.f, 22.f), FRotator::ZeroRotator, FVector(0.22f, 0.34f, 0.46f), Shirt);
	AegisVisuals::SpawnShape(this, TonyChest, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("TonyJacketBack"), FVector(-4.f, 0.f, 22.f), FRotator::ZeroRotator, FVector(0.18f, 0.40f, 0.48f), Jacket);
	AegisVisuals::SpawnShape(this, TonyChest, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyReactor"), FVector(13.f, 0.f, 28.f), FRotator(90.f, 0.f, 0.f), FVector(0.11f, 0.11f, 0.04f), CyanCore);

	TonyHead = MakePivot(TEXT("TonyHead"), TonyChest, FVector(0.f, 0.f, 52.f));
	AegisVisuals::SpawnShape(this, TonyHead, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("TonySkull"), FVector(0.f, 0.f, 10.f), FRotator::ZeroRotator, FVector(0.22f, 0.19f, 0.24f), Skin);
	AegisVisuals::SpawnShape(this, TonyHead, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("TonyHair"), FVector(-2.f, 0.f, 15.f), FRotator::ZeroRotator, FVector(0.23f, 0.20f, 0.20f), Hair);
	AegisVisuals::SpawnShape(this, TonyHead, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("TonyGoatee"), FVector(9.f, 0.f, 3.f), FRotator::ZeroRotator, FVector(0.05f, 0.07f, 0.05f), Hair);
	AegisVisuals::SpawnShape(this, TonyHead, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("TonyShades"), FVector(10.f, 0.f, 12.f), FRotator::ZeroRotator, FVector(0.03f, 0.15f, 0.045f), LensBlue);

	TonyArmL = MakePivot(TEXT("TonyArmL"), TonyChest, FVector(0.f, -24.f, 38.f));
	AegisVisuals::SpawnShape(this, TonyArmL, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyUpperL"), FVector(0.f, 0.f, -14.f), FRotator::ZeroRotator, FVector(0.11f, 0.11f, 0.28f), Jacket);
	TonyForearmL = MakePivot(TEXT("TonyForearmL"), TonyArmL, FVector(0.f, 0.f, -28.f));
	AegisVisuals::SpawnShape(this, TonyForearmL, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyLowerL"), FVector(0.f, 0.f, -13.f), FRotator::ZeroRotator, FVector(0.09f, 0.09f, 0.26f), Jacket);

	TonyArmR = MakePivot(TEXT("TonyArmR"), TonyChest, FVector(0.f, 24.f, 38.f));
	AegisVisuals::SpawnShape(this, TonyArmR, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyUpperR"), FVector(0.f, 0.f, -14.f), FRotator::ZeroRotator, FVector(0.11f, 0.11f, 0.28f), Jacket);
	TonyForearmR = MakePivot(TEXT("TonyForearmR"), TonyArmR, FVector(0.f, 0.f, -28.f));
	AegisVisuals::SpawnShape(this, TonyForearmR, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyLowerR"), FVector(0.f, 0.f, -13.f), FRotator::ZeroRotator, FVector(0.09f, 0.09f, 0.26f), Jacket);

	TonyThighL = MakePivot(TEXT("TonyThighL"), TonyHips, FVector(0.f, -10.f, -4.f));
	AegisVisuals::SpawnShape(this, TonyThighL, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyThighLMesh"), FVector(0.f, 0.f, -20.f), FRotator::ZeroRotator, FVector(0.14f, 0.14f, 0.40f), Jeans);
	TonyCalfL = MakePivot(TEXT("TonyCalfL"), TonyThighL, FVector(0.f, 0.f, -42.f));
	AegisVisuals::SpawnShape(this, TonyCalfL, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyCalfLMesh"), FVector(0.f, 0.f, -19.f), FRotator::ZeroRotator, FVector(0.11f, 0.11f, 0.38f), Jeans);
	AegisVisuals::SpawnShape(this, TonyCalfL, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("TonyBootL"), FVector(4.f, 0.f, -39.5f), FRotator::ZeroRotator, FVector(0.24f, 0.12f, 0.09f), Shoes);

	TonyThighR = MakePivot(TEXT("TonyThighR"), TonyHips, FVector(0.f, 10.f, -4.f));
	AegisVisuals::SpawnShape(this, TonyThighR, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyThighRMesh"), FVector(0.f, 0.f, -20.f), FRotator::ZeroRotator, FVector(0.14f, 0.14f, 0.40f), Jeans);
	TonyCalfR = MakePivot(TEXT("TonyCalfR"), TonyThighR, FVector(0.f, 0.f, -42.f));
	AegisVisuals::SpawnShape(this, TonyCalfR, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("TonyCalfRMesh"), FVector(0.f, 0.f, -19.f), FRotator::ZeroRotator, FVector(0.11f, 0.11f, 0.38f), Jeans);
	AegisVisuals::SpawnShape(this, TonyCalfR, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("TonyBootR"), FVector(4.f, 0.f, -39.5f), FRotator::ZeroRotator, FVector(0.24f, 0.12f, 0.09f), Shoes);
}

void AAegisStarkCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	BuildRuntimeInput();

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(IA_MoveForward, ETriggerEvent::Triggered, this, &AAegisStarkCharacter::InputMoveForward);
		EIC->BindAction(IA_MoveRight, ETriggerEvent::Triggered, this, &AAegisStarkCharacter::InputMoveRight);
		EIC->BindAction(IA_LookYaw, ETriggerEvent::Triggered, this, &AAegisStarkCharacter::InputLookYaw);
		EIC->BindAction(IA_LookPitch, ETriggerEvent::Triggered, this, &AAegisStarkCharacter::InputLookPitch);
		EIC->BindAction(IA_JumpClimb, ETriggerEvent::Triggered, this, &AAegisStarkCharacter::InputJumpClimb);
		EIC->BindAction(IA_BoostSprint, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputBoostStarted);
		EIC->BindAction(IA_BoostSprint, ETriggerEvent::Completed, this, &AAegisStarkCharacter::InputBoostCompleted);
		EIC->BindAction(IA_ToggleFlight, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputToggleFlight);
		EIC->BindAction(IA_ToggleSuit, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputToggleSuit);
		EIC->BindAction(IA_PrimaryFire, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputPrimaryFire);
		EIC->BindAction(IA_SecondaryBeam, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputSecondaryBeamStarted);
		EIC->BindAction(IA_SecondaryBeam, ETriggerEvent::Completed, this, &AAegisStarkCharacter::InputSecondaryBeamCompleted);
		EIC->BindAction(IA_MeleeStrike, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputMelee);
		EIC->BindAction(IA_Dodge, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputDodge);
		EIC->BindAction(IA_Shockwave, ETriggerEvent::Started, this, &AAegisStarkCharacter::InputShockwave);
	}
}

void AAegisStarkCharacter::UpdateMovementTuning()
{
	UCharacterMovementComponent* Move = GetCharacterMovement();
	if (!Move) return;

	const bool bHuman = SuitPhase != ESuitPhase::Armored;
	if (bHuman)
	{
		bFlightMode = false;
		Move->SetMovementMode(MOVE_Walking);
		Move->bOrientRotationToMovement = true; // Authentic GTA San Andreas directional character facing
		Move->RotationRate = FRotator(0.f, 640.f, 0.f);
		Move->MaxWalkSpeed = bBoosting ? 760.f : 430.f;
		Move->JumpZVelocity = 520.f;
		Move->GravityScale = 1.15f;
	}
	else if (bFlightMode)
	{
		Move->SetMovementMode(MOVE_Flying);
		Move->bOrientRotationToMovement = true;
		Move->RotationRate = FRotator(0.f, 540.f, 0.f);
		Move->MaxFlySpeed = bBoosting ? 4600.f : 1950.f;
		Move->BrakingDecelerationFlying = 1800.f;
	}
	else
	{
		Move->SetMovementMode(MOVE_Walking);
		Move->bOrientRotationToMovement = true;
		Move->RotationRate = FRotator(0.f, 560.f, 0.f);
		Move->MaxWalkSpeed = bBoosting ? 1200.f : 560.f;
		Move->JumpZVelocity = 680.f;
		Move->GravityScale = 1.0f;
	}
}

void AAegisStarkCharacter::InputMoveForward(const FInputActionValue& Value)
{
	const float Axis = Value.Get<float>();
	if (bDead || !Controller || SuitPhase == ESuitPhase::Exiting || SuitPhase == ESuitPhase::Assembling) return;

	if (bFlightMode && SuitPhase == ESuitPhase::Armored)
	{
		AddMovementInput(FollowCamera->GetForwardVector(), Axis);
	}
	else
	{
		const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::X), Axis);
	}
}

void AAegisStarkCharacter::InputMoveRight(const FInputActionValue& Value)
{
	const float Axis = Value.Get<float>();
	if (bDead || !Controller || SuitPhase == ESuitPhase::Exiting || SuitPhase == ESuitPhase::Assembling) return;

	const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);
	AddMovementInput(FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y), Axis);
}

void AAegisStarkCharacter::InputLookYaw(const FInputActionValue& Value)
{
	AddControllerYawInput(Value.Get<float>());
}

void AAegisStarkCharacter::InputLookPitch(const FInputActionValue& Value)
{
	AddControllerPitchInput(Value.Get<float>());
}

void AAegisStarkCharacter::InputJumpClimb(const FInputActionValue& Value)
{
	if (bDead) return;
	const float Axis = Value.Get<float>();
	if (SuitPhase == ESuitPhase::Armored)
	{
		if (!bFlightMode && Axis > 0.f)
		{
			bFlightMode = true;
			UpdateMovementTuning();
		}
		if (bFlightMode)
		{
			AddMovementInput(FVector::UpVector, Axis);
		}
	}
	else if (Axis > 0.f && GetCharacterMovement()->IsMovingOnGround())
	{
		Jump();
	}
}

void AAegisStarkCharacter::InputBoostStarted()   { bBoosting = true; UpdateMovementTuning(); }
void AAegisStarkCharacter::InputBoostCompleted() { bBoosting = false; UpdateMovementTuning(); }

void AAegisStarkCharacter::InputToggleFlight()
{
	if (bDead || SuitPhase != ESuitPhase::Armored) return;
	bFlightMode = !bFlightMode;
	UpdateMovementTuning();
}

void AAegisStarkCharacter::InputToggleSuit()
{
	if (bDead) return;

	if (SuitPhase == ESuitPhase::Armored)
	{
		bFlightMode = false;
		bBoosting = false;
		bBeamHeld = false;
		UpdateMovementTuning();

		ExitOrigin = GetActorLocation();
		ExitTarget = ExitOrigin + GetActorForwardVector() * 140.f;

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		ParkedSuit = GetWorld()->SpawnActor<AAegisSuitProxy>(AAegisSuitProxy::StaticClass(), ExitOrigin - FVector(0.f, 0.f, 92.f), GetActorRotation(), Params);
		if (ParkedSuit) ParkedSuit->SetOpenFraction(0.1f);

		TonyRoot->SetVisibility(true, true);
		SuitRoot->SetVisibility(false, true);
		SuitPhase = ESuitPhase::Exiting;
		PhaseTimer = 0.f;
	}
	else if (SuitPhase == ESuitPhase::OutOfSuit && ParkedSuit)
	{
		SuitPhase = ESuitPhase::Recalling;
		PhaseTimer = 0.f;
		ParkedSuit->SetFlightThrusters(true);
	}
}

void AAegisStarkCharacter::InputPrimaryFire()
{
	if (bDead || SuitPhase != ESuitPhase::Armored) return;
	FireBlast(false, 24000.f, 380.f, 52.f);
}

void AAegisStarkCharacter::InputSecondaryBeamStarted()
{
	bBeamHeld = !bDead && SuitPhase == ESuitPhase::Armored;
}

void AAegisStarkCharacter::InputSecondaryBeamCompleted()
{
	bBeamHeld = false;
}

void AAegisStarkCharacter::InputMelee()
{
	if (bDead) return;
	PunchTimer = 0.36f;
	PunchComboIndex = (PunchComboIndex + 1) % 3;
	const float Range = SuitPhase == ESuitPhase::Armored ? 320.f : 220.f;
	const float Dmg = SuitPhase == ESuitPhase::Armored ? 65.f : 26.f;
	FireBlast(false, Range, 145.f, Dmg);
}

void AAegisStarkCharacter::InputDodge()
{
	if (bDead || DodgeTimer > 0.f) return;
	DodgeTimer = 0.45f;
	const FVector DodgeVec = -GetActorRightVector() * 680.f + FVector(0.f, 0.f, 160.f);
	LaunchCharacter(DodgeVec, false, false);
}

void AAegisStarkCharacter::InputShockwave()
{
	if (bDead || SuitPhase != ESuitPhase::Armored) return;
	FireBlast(true, 1800.f, 1500.f, 120.f);
}

void AAegisStarkCharacter::FireBlast(bool bRadialCentered, float Range, float Radius, float Damage)
{
	UWorld* World = GetWorld();
	if (!World) return;

	FVector HitLoc = GetActorLocation();
	FVector Dir = FollowCamera ? FollowCamera->GetForwardVector() : GetActorForwardVector();
	if (!bRadialCentered)
	{
		const FVector Start = FollowCamera->GetComponentLocation() + Dir * 140.f;
		const FVector End = Start + Dir * Range;
		FHitResult Hit;
		FCollisionQueryParams QParams;
		QParams.AddIgnoredActor(this);
		if (World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QParams))
		{
			HitLoc = Hit.ImpactPoint;
		}
		else
		{
			HitLoc = End;
		}
		DrawDebugLine(World, GetActorLocation() + FVector(0.f, 0.f, 38.f), HitLoc, FColor::Cyan, false, 0.14f, 0, bBeamHeld ? 9.f : 4.f);
	}

	DrawDebugSphere(World, HitLoc, Radius * 0.25f, 12, FColor::Orange, false, 0.25f, 0, 2.f);

	for (TActorIterator<AAegisNPCCharacter> It(World); It; ++It)
	{
		It->ApplyImpact(HitLoc, Radius, Damage, Dir);
	}
	for (TActorIterator<AAegisCityManager> It(World); It; ++It)
	{
		It->ApplyBlastDamage(HitLoc, Radius, Damage, Dir);
	}
}

void AAegisStarkCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	if (SuitPhase != ESuitPhase::Armored)
	{
		LandSquatTimer = 0.34f;
		// Realistic human fall vulnerability when hitting pavement fast out of suit
		if (PeakAirSpeedZ < -1050.f)
		{
			const float FallDmg = (-PeakAirSpeedZ - 1050.f) * 0.09f;
			TakeDamage(FallDmg, FDamageEvent(), nullptr, nullptr);
		}
	}
	PeakAirSpeedZ = 0.f;
}

float AAegisStarkCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Scaled = DamageAmount * (SuitPhase == ESuitPhase::Armored ? 0.5f : 2.2f);
	Health = FMath::Max(0.f, Health - Scaled);
	if (Health <= 0.f && !bDead)
	{
		bDead = true;
		GetCharacterMovement()->DisableMovement();
	}
	return Scaled;
}

void AAegisStarkCharacter::UpdateSuitStateMachine(float DeltaSeconds)
{
	if (SuitPhase == ESuitPhase::Exiting)
	{
		PhaseTimer += DeltaSeconds;
		const float Alpha = FMath::Clamp(PhaseTimer / 0.9f, 0.f, 1.f);
		if (ParkedSuit)
		{
			const float OpenCurve = Alpha < 0.45f ? FMath::Lerp(0.f, 1.f, Alpha / 0.45f) : FMath::Lerp(1.f, 0.65f, (Alpha - 0.45f) / 0.55f);
			ParkedSuit->SetOpenFraction(OpenCurve);
		}
		if (GetCharacterMovement()->IsMovingOnGround())
		{
			SetActorLocation(FMath::Lerp(ExitOrigin, ExitTarget, FMath::SmoothStep(0.16f, 0.85f, Alpha)));
		}
		if (Alpha >= 1.f)
		{
			SuitPhase = ESuitPhase::OutOfSuit;
			UpdateMovementTuning();
		}
	}
	else if (SuitPhase == ESuitPhase::Recalling && ParkedSuit)
	{
		PhaseTimer += DeltaSeconds;
		const FVector TargetLoc = GetActorLocation() - FVector(0.f, 0.f, 92.f) + FVector(0.f, 0.f, PhaseTimer < 0.35f ? 140.f : 0.f);
		const FVector CurrentLoc = ParkedSuit->GetActorLocation();
		const float Gap = FVector::Dist(CurrentLoc, TargetLoc);

		ParkedSuit->SetOpenFraction(1.f); // Plates flare open in flight ready to clamp around Tony

		if (PhaseTimer >= 0.4f && Gap < 110.f)
		{
			SuitPhase = ESuitPhase::Assembling;
			PhaseTimer = 0.f;
		}
		else
		{
			const FVector Steer = FMath::VInterpTo(CurrentLoc, TargetLoc, DeltaSeconds, 4.5f + Gap * 0.002f);
			ParkedSuit->SetActorLocation(Steer);
			ParkedSuit->SetActorRotation((TargetLoc - CurrentLoc).GetSafeNormal2D().Rotation());
		}
	}
	else if (SuitPhase == ESuitPhase::Assembling && ParkedSuit)
	{
		PhaseTimer += DeltaSeconds;
		const float Alpha = FMath::Clamp(PhaseTimer / 0.9f, 0.f, 1.f);
		// Cushion mid-air freefall while suit wraps onto Stark
		if (!GetCharacterMovement()->IsMovingOnGround())
		{
			FVector V = GetCharacterMovement()->Velocity;
			V.Z = FMath::Max(V.Z, -100.f);
			GetCharacterMovement()->Velocity = V;
		}
		ParkedSuit->SetActorLocation(GetActorLocation() - FVector(0.f, 0.f, 92.f));
		ParkedSuit->SetActorRotation(GetActorRotation());
		ParkedSuit->SetOpenFraction(1.f - Alpha);

		if (Alpha >= 1.f)
		{
			ParkedSuit->Destroy();
			ParkedSuit = nullptr;
			TonyRoot->SetVisibility(false, true);
			SuitRoot->SetVisibility(true, true);
			SuitPhase = ESuitPhase::Armored;
			bFlightMode = !GetCharacterMovement()->IsMovingOnGround();
			UpdateMovementTuning();
		}
	}
}

void AAegisStarkCharacter::UpdateTonyGTASanAndreasAnimation(float DeltaSeconds)
{
	if (!TonyHips || !TonyChest || !TonyHead || !TonyRoot->IsVisible()) return;
	if (GetMesh() && GetMesh()->GetSkeletalMeshAsset()) return;

	const FVector Vel = GetVelocity();
	const float Speed = Vel.Size2D();
	const bool bAir = !GetCharacterMovement()->IsMovingOnGround();
	if (bAir) PeakAirSpeedZ = FMath::Min(PeakAirSpeedZ, Vel.Z);

	LandSquatTimer = FMath::Max(0.f, LandSquatTimer - DeltaSeconds);
	PunchTimer = FMath::Max(0.f, PunchTimer - DeltaSeconds);
	DodgeTimer = FMath::Max(0.f, DodgeTimer - DeltaSeconds);

	const float TargetGait = bAir ? 0.f : FMath::Clamp(Speed / 430.f, 0.f, 1.6f);
	GaitBlend = FMath::FInterpTo(GaitBlend, TargetGait, DeltaSeconds, 11.f);
	GaitPhase += Speed * DeltaSeconds * 0.025f;

	const float Active = FMath::Min(1.f, GaitBlend);
	const float SprintFrac = FMath::Clamp((GaitBlend - 0.85f) * 1.45f, 0.f, 1.f);
	const float Step = FMath::Sin(GaitPhase) * Active;
	const float SquatCurve = FMath::Sin((LandSquatTimer / 0.34f) * PI);
	const float CallingArm = (SuitPhase == ESuitPhase::Recalling) ? 1.f : 0.f;
	const float PunchAlpha = PunchTimer > 0.f ? FMath::Sin((PunchTimer / 0.36f) * PI) : 0.f;

	// GTA San Andreas-style hip swagger, forward sprint lean & crouch landing absorption
	TonyHips->SetRelativeLocation(FVector(0.f, FMath::Cos(GaitPhase) * 2.4f * Active, 90.f - 18.f * SquatCurve + FMath::Abs(Step) * 3.f));
	TonyHips->SetRelativeRotation(FRotator(0.f, Step * 10.f - PunchAlpha * 28.f, FMath::Cos(GaitPhase) * 3.5f * Active));
	TonyChest->SetRelativeRotation(FRotator(SprintFrac * 20.f + SquatCurve * 16.f, -Step * 16.f + PunchAlpha * 34.f, 0.f));

	const float StrideDeg = FMath::Lerp(34.f, 56.f, SprintFrac);
	const float JumpLift = bAir ? 48.f : 0.f;
	TonyThighL->SetRelativeRotation(FRotator(Step * StrideDeg + JumpLift * 0.3f - SquatCurve * 22.f, 0.f, 0.f));
	TonyThighR->SetRelativeRotation(FRotator(-Step * StrideDeg + JumpLift - SquatCurve * 22.f, 0.f, 0.f));
	TonyCalfL->SetRelativeRotation(FRotator(-FMath::Max(0.f, Step) * 44.f - JumpLift * 0.5f - SquatCurve * 42.f, 0.f, 0.f));
	TonyCalfR->SetRelativeRotation(FRotator(-FMath::Max(0.f, -Step) * 44.f - JumpLift * 1.15f - SquatCurve * 42.f, 0.f, 0.f));

	// Sprinter 90-degree bent arm pump & brawler punch extension
	const float ElbowPump = FMath::Lerp(28.f, 88.f, SprintFrac);
	TonyArmL->SetRelativeRotation(FRotator(-Step * 46.f + (PunchAlpha > 0.f && PunchComboIndex != 1 ? PunchAlpha * 88.f : 0.f), 0.f, -6.f - SprintFrac * 10.f));
	TonyArmR->SetRelativeRotation(FRotator(Step * 46.f + CallingArm * 110.f + (PunchAlpha > 0.f && PunchComboIndex == 1 ? PunchAlpha * 92.f : 0.f), 0.f, 6.f + CallingArm * 16.f));
	TonyForearmL->SetRelativeRotation(FRotator(ElbowPump, 0.f, 0.f));
	TonyForearmR->SetRelativeRotation(FRotator(ElbowPump, 0.f, 0.f));
}

void AAegisStarkCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateSuitStateMachine(DeltaSeconds);
	UpdateTonyGTASanAndreasAnimation(DeltaSeconds);

	FireCooldown = FMath::Max(0.f, FireCooldown - DeltaSeconds);
	if (bBeamHeld && FireCooldown <= 0.f)
	{
		FireCooldown = 0.08f;
		FireBlast(false, 26000.f, 440.f, 32.f);
	}

	// Dynamic boom length: close over-the-shoulder when human Tony, wider supersonic pull when boosting
	if (CameraBoom)
	{
		const float TargetLen = SuitPhase == ESuitPhase::Armored
			? (bFlightMode && bBoosting ? 460.f : 380.f)
			: (SuitPhase == ESuitPhase::Exiting || SuitPhase == ESuitPhase::Assembling ? 290.f : 310.f);
		CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, TargetLen, DeltaSeconds, 6.f);
	}
}

FString AAegisStarkCharacter::GetStanceLabel() const
{
	switch (SuitPhase)
	{
	case ESuitPhase::Exiting: return TEXT("Exiting Suit");
	case ESuitPhase::OutOfSuit: return bBoosting ? TEXT("Sprint") : (GetVelocity().Size2D() > 20.f ? TEXT("Walk") : TEXT("Civilian"));
	case ESuitPhase::Recalling: return TEXT("Recalling Armor");
	case ESuitPhase::Assembling: return TEXT("Suit Locking On");
	default: return bFlightMode ? (bBoosting ? TEXT("Supersonic Boost") : TEXT("Flight")) : TEXT("Armored");
	}
}

float AAegisStarkCharacter::GetSuitDistanceMeters() const
{
	if (!ParkedSuit) return 0.f;
	return FVector::Dist(GetActorLocation(), ParkedSuit->GetActorLocation()) * 0.01f;
}
