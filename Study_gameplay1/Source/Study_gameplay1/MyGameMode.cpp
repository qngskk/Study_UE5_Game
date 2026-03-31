// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameMode.h"
# include "MyPlayerController.h"
# include "MyPawn.h"
# include "MyPlayerState.h"
# include "MyGameState.h"

AMyGameMode::AMyGameMode()
{
    UE_LOG(LogTemp, Log, TEXT("[GameMode] Constructor"));


    // 指定自定义的 PlayerController
    PlayerControllerClass = AMyPlayerController::StaticClass();

    // 指定自定义的 Pawn
    DefaultPawnClass = AMyPawn::StaticClass();

    // 指定自定义的 PlayerState
    PlayerStateClass = AMyPlayerState::StaticClass();

    // 指定自定义的 GameState（可选，若不指定则使用默认的 AGameStateBase）
    GameStateClass = AMyGameState::StaticClass();

    // ... 其他设置
    PlayerControllerClass = AMyPlayerController::StaticClass();
    UE_LOG(LogTemp, Warning, TEXT("[GameMode] PlayerControllerClass set to %s"), *PlayerControllerClass->GetName());
}

void AMyGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    UE_LOG(LogTemp, Log, TEXT("[GameMode] InitGame"));
}

void AMyGameMode::StartPlay()
{
    Super::StartPlay();
    UE_LOG(LogTemp, Log, TEXT("[GameMode] StartPlay"));
}

void AMyGameMode::OnPlayerScoreChanged(int32 NewScore)
{
    UE_LOG(LogTemp, Log, TEXT("[GameMode] Player score changed to %d"), NewScore);
}
