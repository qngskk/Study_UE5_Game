// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPlayerController.h"

#include "MyGameMode.h"

void AMyPlayerController::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Log, TEXT("MyPlayerController BeginPlay"));
	SendScoreToGameMode(100);
	UE_LOG(LogTemp, Warning, TEXT("PlayerController BeginPlay called........................................................"));
}

void AMyPlayerController::SendScoreToGameMode(int32 Score)
{
    // 获取当前 GameMode
    if (AMyGameMode* GM = Cast<AMyGameMode>(GetWorld()->GetAuthGameMode()))
    {
        GM->OnPlayerScoreChanged(Score);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to get MyGameMode"));
    }
}
