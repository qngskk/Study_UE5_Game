// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameMode.generated.h"

/**
 * 
 */
UCLASS()
class STUDY_GAMEPLAY1_API AMyGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
	///////////////////////////////////////////
public:
    AMyGameMode();

    // 初始化游戏，在进入地图时调用，早于 StartPlay
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

    // 游戏正式开始，所有 Actor 都已生成
    virtual void StartPlay() override;

    // 自定义函数，用于演示跨类通信
    UFUNCTION(BlueprintCallable, Category = "GameMode")
    void OnPlayerScoreChanged(int32 NewScore);
};
