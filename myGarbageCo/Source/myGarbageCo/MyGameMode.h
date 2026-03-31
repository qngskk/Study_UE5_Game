// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameMode.generated.h"

/**
 * 
 */
UCLASS()
class MYGARBAGECO_API AMyGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
    AMyGameMode();

    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    virtual void StartPlay() override;

    // 一个示例方法，供 PlayerController 调用
    UFUNCTION(BlueprintCallable, Category = "GameMode")
    void OnPlayerScoreChanged(int32 NewScore);
};
