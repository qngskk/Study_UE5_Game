// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameMode.h"
# include "MyPlayerController.h"

AMyGameMode::AMyGameMode()
{
    UE_LOG(LogTemp, Log, TEXT("MyGameMode Constructor"));
	PlayerControllerClass = AMyPlayerController::StaticClass();
}

void AMyGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    UE_LOG(LogTemp, Log, TEXT("MyGameMode InitGame"));
}

void AMyGameMode::StartPlay()
{
    Super::StartPlay();
    UE_LOG(LogTemp, Log, TEXT("MyGameMode StartPlay"));
}

void AMyGameMode::OnPlayerScoreChanged(int32 NewScore)
{
    UE_LOG(LogTemp, Log, TEXT("GameMode: Player score changed to %d"), NewScore);
    // 可以在这里更新全局游戏状态
}
