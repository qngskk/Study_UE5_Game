// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Misc/Optional.h"
#include "GameFramework/PlayerState.h"
#include "CoinCollectorPlayerState.generated.h"


// // 声明一个动态多播委托，用于通知分数变化（蓝图可绑定）
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);
//

/**
 * 
 */
UCLASS()
	class GAME_COLLECTCOINS1_API ACoinCollectorPlayerState : public APlayerState
{
	GENERATED_BODY()


	public:
		ACoinCollectorPlayerState();
		UFUNCTION(BlueprintCallable)
			void AddScore(int32 Amount);

		UPROPERTY(Replicated, BlueprintReadOnly)
			int32 CurrentScore;

		virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	public:
		// 蓝图可绑定的委托
		UPROPERTY(BlueprintAssignable, Category = "Events")
			FOnScoreChanged OnScoreChanged;

};
