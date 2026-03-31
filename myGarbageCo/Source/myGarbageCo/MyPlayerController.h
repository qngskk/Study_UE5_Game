// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

/**
 * 
 */
UCLASS()
	class MYGARBAGECO_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()

	public:
		virtual void BeginPlay() override;

		UFUNCTION(Exec, BlueprintCallable, Category = "Player")
			void SendScoreToGameMode(int32 Score);
};
