#include "AegisHUD.h"
#include "AegisStarkCharacter.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"

void AAegisHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas) return;

	APlayerController* PC = GetOwningPlayerController();
	AAegisStarkCharacter* Hero = PC ? Cast<AAegisStarkCharacter>(PC->GetPawn()) : nullptr;
	if (!Hero) return;

	const float W = Canvas->SizeX;
	const float H = Canvas->SizeY;
	const bool bHuman = Hero->GetSuitPhase() != ESuitPhase::Armored;
	const FLinearColor Accent = bHuman ? FLinearColor(0.35f, 0.92f, 1.0f) : FLinearColor(1.0f, 0.72f, 0.25f);

	// Header identity & stance
	const FString Title = bHuman ? TEXT("TONY STARK") : TEXT("MK-II TITAN");
	DrawText(Title + TEXT("   //   ") + Hero->GetStanceLabel().ToUpper(), Accent, 42.f, 34.f, nullptr, 1.35f);

	// Health / Armor Bar
	const float BarW = 240.f;
	const float BarH = 12.f;
	const float Pct = FMath::Clamp(Hero->GetHealth() / FMath::Max(1.f, Hero->GetMaxHealth()), 0.f, 1.f);
	DrawRect(FLinearColor(0.03f, 0.08f, 0.14f, 0.75f), 42.f, H - 92.f, BarW, BarH);
	DrawRect(Accent, 42.f, H - 92.f, BarW * Pct, BarH);
	DrawText(FString::Printf(TEXT("%s %d"), bHuman ? TEXT("HEALTH") : TEXT("ARMOR"), FMath::CeilToInt(Hero->GetHealth())), FLinearColor::White, 42.f, H - 116.f, nullptr, 1.05f);

	// Speed & Altitude telemetry
	const float SpeedKMH = Hero->GetVelocity().Size() * 0.036f;
	const float AltM = FMath::Max(0.f, Hero->GetActorLocation().Z * 0.01f);
	DrawText(FString::Printf(TEXT("%d KM/H   |   ALT %d M"), FMath::RoundToInt(SpeedKMH), FMath::RoundToInt(AltM)), FLinearColor(0.85f, 0.94f, 1.f), 42.f, H - 68.f, nullptr, 1.1f);

	if (Hero->GetSuitPhase() == ESuitPhase::OutOfSuit || Hero->GetSuitPhase() == ESuitPhase::Recalling)
	{
		DrawText(FString::Printf(TEXT("SUIT RANGE: %.1f M   [Y] RECALL"), Hero->GetSuitDistanceMeters()), FLinearColor(0.45f, 0.95f, 1.f), 42.f, 62.f, nullptr, 1.0f);
	}

	// Crosshair
	const float CX = W * 0.5f;
	const float CY = H * 0.5f;
	const FLinearColor RetColor = Hero->GetSuitPhase() == ESuitPhase::Armored ? FLinearColor(1.f, 1.f, 1.f, 0.85f) : FLinearColor(0.55f, 0.9f, 1.f, 0.45f);
	DrawLine(CX - 9.f, CY, CX - 3.f, CY, RetColor, 1.5f);
	DrawLine(CX + 3.f, CY, CX + 9.f, CY, RetColor, 1.5f);
	DrawLine(CX, CY - 9.f, CX, CY - 3.f, RetColor, 1.5f);
	DrawLine(CX, CY + 3.f, CX, CY + 9.f, RetColor, 1.5f);

	// Quick controls bar
	DrawText(TEXT("[WASD] Move   [Shift] Sprint/Boost   [Space] Jump/Climb   [F] Flight   [Y] Suit Exit/Recall   [LMB/RMB] Repulsor/Beam   [J] Punch   [L] Dodge   [Q] Shockwave"),
		FLinearColor(0.82f, 0.9f, 1.f, 0.75f), 42.f, H - 34.f, nullptr, 0.9f);
}
