// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinCollectorPlayerState.h"
# include "Net/UnrealNetwork.h"


ACoinCollectorPlayerState::ACoinCollectorPlayerState()
{
	CurrentScore = 0;
}

void ACoinCollectorPlayerState::AddScore(int32 Amount)
{
	CurrentScore += Amount;
	UE_LOG(LogTemp, Log, TEXT("[PlayerState] Score updated: %d"), CurrentScore);
	// trigger UI
	
	// 广播委托，通知所有监听者
	OnScoreChanged.Broadcast(CurrentScore);
}

void ACoinCollectorPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty> & OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ACoinCollectorPlayerState, CurrentScore);
}
