// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameState.h"
//////////////////////////////////////////////////////////////////////////////
#include "Net/UnrealNetwork.h"





AMyGameState::AMyGameState()
{
    GlobalScore = 0;
    UE_LOG(LogTemp, Log, TEXT("[GameState] Constructor"));
}

void AMyGameState::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Log, TEXT("[GameState] BeginPlay"));
}

void AMyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    UE_LOG(LogTemp, Log, TEXT("[GameState] getlifetimereplicateprops"));
    DOREPLIFETIME(AMyGameState, GlobalScore);
}

