// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPlayerState.h"


///////////////////////////////////////////
#include "MyGameState.h"
#include "Net/UnrealNetwork.h"


AMyPlayerState::AMyPlayerState()
{
    PlayerScore = 0;
    UE_LOG(LogTemp, Log, TEXT("[PlayerState] Constructor"));
}

void AMyPlayerState::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Log, TEXT("[PlayerState] BeginPlay"));
}

void AMyPlayerState::AddScore(int32 Value)
{
    PlayerScore += Value;
    UE_LOG(LogTemp, Log, TEXT("[PlayerState] AddScore: new score = %d"), PlayerScore);

    // 更新 GameState 的全局分数（这里演示跨类通信）
    if (GetWorld())
    {
        if (AMyGameState* GS = GetWorld()->GetGameState<AMyGameState>())
        {
            GS->GlobalScore = PlayerScore;
            UE_LOG(LogTemp, Log, TEXT("[PlayerState] Updated GameState GlobalScore to %d"), GS->GlobalScore);
        }
    }
}

void AMyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    UE_LOG(LogTemp, Log, TEXT("[PlayerState] getlifetimereplicatedprops"));
    DOREPLIFETIME(AMyPlayerState, PlayerScore);
}
