// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameState.generated.h"

/**
 * 
 */
UCLASS()
class STUDY_GAMEPLAY1_API AMyGameState : public AGameStateBase
{
	GENERATED_BODY()
	
	//////////////////////////////////////////////////////////////////
public:
    AMyGameState();

    virtual void BeginPlay() override;

    // 公开的得分变量，可以被 GameMode 修改
    UPROPERTY(Replicated)
    int32 GlobalScore;

    // 网络复制需要
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
