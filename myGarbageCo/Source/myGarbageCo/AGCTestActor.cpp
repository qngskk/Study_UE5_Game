// Fill out your copyright notice in the Description page of Project Settings.


#include "AGCTestActor.h"
#include "UMyDataObject.h"

// Sets default values
AAGCTestActor::AAGCTestActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AAGCTestActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAGCTestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAGCTestActor::CreateObjects()
{
    // 使用 Outer = this，使对象成为该 Actor 的子对象
    SafeRef = NewObject<UUMyDataObject>(this, TEXT("SafeData"));
    UnsafeRef = NewObject<UUMyDataObject>(this, TEXT("UnsafeData"));

    SafeRef->Score = 100;
    SafeRef->Name = TEXT("Safe Object");
    UnsafeRef->Score = 200;
    UnsafeRef->Name = TEXT("Unsafe Object");

    UE_LOG(LogTemp, Warning, TEXT("Objects created: Safe=%p, Unsafe=%p"), SafeRef, UnsafeRef);
}

void AAGCTestActor::LogRefs()
{
    UE_LOG(LogTemp, Warning, TEXT("SafeRef: %s (valid=%d), UnsafeRef: %s (valid=%d)"),
        SafeRef ? *SafeRef->GetName() : TEXT("null"),
        IsValid(SafeRef),
        UnsafeRef ? *UnsafeRef->GetName() : TEXT("null"),
        IsValid(UnsafeRef));
}
