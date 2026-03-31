// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinCollectorGameMode.h"

# include "CoinCollectorGameState.h"
# include "CoinCollectorPlayerState.h"
// for widget ? not work.
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"  // 如果后面要用到 GetPlayerController


ACoinCollectorGameMode::ACoinCollectorGameMode()
{
	// set class default.
	PlayerStateClass = ACoinCollectorPlayerState::StaticClass();

	// GameStateClass if needed.
}

void ACoinCollectorGameMode::BeginPlay()
{
	Super::BeginPlay();
	// init left
	RemainingCoins = TotalCoinsToWin;

	if (HUDWidgetClass == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("HUDWidgetClass is not set in GameMode!"));
		return;
	}
	if (HUDWidgetClass)
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC)
		{
			// 使用全局 CreateWidget 函数创建 UI
			HUDWidget = CreateWidget<UUserWidget>(PC, HUDWidgetClass);
			if (HUDWidget)
			{
				HUDWidget->AddToViewport();
			}
		}
	}
}

void ACoinCollectorGameMode::OnCoinCollected()
{
	CollectedCoins++;
	RemainingCoins--;

	// update playerstate
	if (APlayerController * PC = GetWorld()->GetFirstPlayerController())
	{
		if (ACoinCollectorPlayerState* PS = PC->GetPlayerState<ACoinCollectorPlayerState>())
		{
			PS->AddScore(1);
		}
	}
	if (CollectedCoins >= TotalCoinsToWin)
	{
		GameWin();
	}
}

void ACoinCollectorGameMode::GameWin()
{
	// end game, shhow UI
	UE_LOG(LogTemp, Warning, TEXT("YOU WIN!!!"));
}

