// Fill out your copyright notice in the Description page of Project Settings.


#include "UMyDataObject.h"

UUMyDataObject::UUMyDataObject()
{
    Score = 0;
    Name = TEXT("Default");
    UE_LOG(LogTemp, Log, TEXT("UMyDataObject created: %s"), *GetName());
}

void UUMyDataObject::FinishDestroy()
{
    UE_LOG(LogTemp, Warning, TEXT("UMyDataObject destroyed: %s"), *GetName());
    Super::FinishDestroy();
}
