#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "AegisTypes.h"
#include "AegisStarkCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UStaticMeshComponent;
class UPointLightComponent;
class AAegisSuitProxy;

UCLASS()
class AEGISUE5_API AAegisStarkCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AAegisStarkCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void PawnClientRestart() override;
	virtual void Landed(const FHitResult& Hit) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintPure, Category = "AEGIS|Hero")
	ESuitPhase GetSuitPhase() const { return SuitPhase; }

	UFUNCTION(BlueprintPure, Category = "AEGIS|Hero")
	float GetHealth() const { return Health; }

	UFUNCTION(BlueprintPure, Category = "AEGIS|Hero")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "AEGIS|Hero")
	bool IsFlyingMode() const { return bFlightMode; }

	UFUNCTION(BlueprintPure, Category = "AEGIS|Hero")
	FString GetStanceLabel() const;

	UFUNCTION(BlueprintPure, Category = "AEGIS|Hero")
	float GetSuitDistanceMeters() const;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, Category = "Hero|Visuals")
	TObjectPtr<USceneComponent> TonyRoot;

	UPROPERTY(VisibleAnywhere, Category = "Hero|Visuals")
	TObjectPtr<USceneComponent> SuitRoot;

	UPROPERTY(VisibleAnywhere, Category = "Hero|Visuals")
	TObjectPtr<UPointLightComponent> ReactorLight;

	// Sculpted Tony Stark anatomical hierarchy (overridden automatically if GetMesh() has a MetaHuman/SkeletalMesh)
	UPROPERTY() TObjectPtr<USceneComponent> TonyHips;
	UPROPERTY() TObjectPtr<USceneComponent> TonyChest;
	UPROPERTY() TObjectPtr<USceneComponent> TonyHead;
	UPROPERTY() TObjectPtr<USceneComponent> TonyArmL;
	UPROPERTY() TObjectPtr<USceneComponent> TonyArmR;
	UPROPERTY() TObjectPtr<USceneComponent> TonyForearmL;
	UPROPERTY() TObjectPtr<USceneComponent> TonyForearmR;
	UPROPERTY() TObjectPtr<USceneComponent> TonyThighL;
	UPROPERTY() TObjectPtr<USceneComponent> TonyThighR;
	UPROPERTY() TObjectPtr<USceneComponent> TonyCalfL;
	UPROPERTY() TObjectPtr<USceneComponent> TonyCalfR;

	UPROPERTY()
	TObjectPtr<AAegisSuitProxy> ParkedSuit;

	// Runtime Enhanced Input bindings (zero .uasset dependencies required)
	UPROPERTY() TObjectPtr<UInputMappingContext> RuntimeMappingContext;
	UPROPERTY() TObjectPtr<UInputAction> IA_MoveForward;
	UPROPERTY() TObjectPtr<UInputAction> IA_MoveRight;
	UPROPERTY() TObjectPtr<UInputAction> IA_LookYaw;
	UPROPERTY() TObjectPtr<UInputAction> IA_LookPitch;
	UPROPERTY() TObjectPtr<UInputAction> IA_JumpClimb;
	UPROPERTY() TObjectPtr<UInputAction> IA_BoostSprint;
	UPROPERTY() TObjectPtr<UInputAction> IA_ToggleFlight;
	UPROPERTY() TObjectPtr<UInputAction> IA_ToggleSuit;
	UPROPERTY() TObjectPtr<UInputAction> IA_PrimaryFire;
	UPROPERTY() TObjectPtr<UInputAction> IA_SecondaryBeam;
	UPROPERTY() TObjectPtr<UInputAction> IA_MeleeStrike;
	UPROPERTY() TObjectPtr<UInputAction> IA_Dodge;
	UPROPERTY() TObjectPtr<UInputAction> IA_Shockwave;

	ESuitPhase SuitPhase = ESuitPhase::Armored;
	float PhaseTimer = 0.f;
	bool bFlightMode = false;
	bool bBoosting = false;
	bool bPrimaryHeld = false;
	bool bBeamHeld = false;
	bool bDead = false;

	float Health = 100.f;
	float MaxHealth = 100.f;
	float GaitPhase = 0.f;
	float GaitBlend = 0.f;
	float LandSquatTimer = 0.f;
	float PunchTimer = 0.f;
	int32 PunchComboIndex = 0;
	float DodgeTimer = 0.f;
	float FireCooldown = 0.f;
	FVector ExitOrigin = FVector::ZeroVector;
	FVector ExitTarget = FVector::ZeroVector;
	float PeakAirSpeedZ = 0.f;

	void BuildRuntimeInput();
	void BuildHeroVisuals();
	void UpdateMovementTuning();
	void UpdateSuitStateMachine(float DeltaSeconds);
	void UpdateTonyGTASanAndreasAnimation(float DeltaSeconds);
	void FireBlast(bool bHeavyBeam, float Range, float Radius, float Damage);

	void InputMoveForward(const FInputActionValue& Value);
	void InputMoveRight(const FInputActionValue& Value);
	void InputLookYaw(const FInputActionValue& Value);
	void InputLookPitch(const FInputActionValue& Value);
	void InputJumpClimb(const FInputActionValue& Value);
	void InputBoostStarted();
	void InputBoostCompleted();
	void InputToggleFlight();
	void InputToggleSuit();
	void InputPrimaryFire();
	void InputSecondaryBeamStarted();
	void InputSecondaryBeamCompleted();
	void InputMelee();
	void InputDodge();
	void InputShockwave();
};
