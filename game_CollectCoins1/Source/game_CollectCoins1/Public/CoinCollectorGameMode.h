// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
//
#include "Misc/Optional.h"
//
#include "GameFramework/GameMode.h"
#include "CoinCollectorGameMode.generated.h"

/**
 * 
 */
UCLASS()
	class GAME_COLLECTCOINS1_API ACoinCollectorGameMode : public AGameMode
{
	GENERATED_BODY()



	public:
		ACoinCollectorGameMode();

		// vec
		UFUNCTION(BlueprintCallable)
			void GameWin();

		// get lef coins
		int32 GetRemainingCoins() const
		{
			return RemainingCoins;
		}

		// called when collect coins
		void OnCoinCollected();

		// UI 控件蓝图类
		UPROPERTY(EditDefaultsOnly, Category = "UI")
			TSubclassOf<UUserWidget> HUDWidgetClass;

	protected:
		virtual void BeginPlay() override;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Game")
			int32 TotalCoinsToWin = 10;		// total coins needed to be collected.

		// already collected coins
		int32 CollectedCoins = 0;

		// coins left
		int32 RemainingCoins = 0;

		// UI 控件蓝图类
		UPROPERTY()
			UUserWidget* HUDWidget;
};
