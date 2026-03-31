// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class STUDY_GAMEPLAY1_API AMyPlayerState : public APlayerState
{
	GENERATED_BODY()
	
	///////////////////////////////////////////////////////////////
public:
    AMyPlayerState();

    UPROPERTY(Replicated)
    int32 PlayerScore;

    // 更新分数的方法，并通知 GameState
    void AddScore(int32 Value);

    virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
