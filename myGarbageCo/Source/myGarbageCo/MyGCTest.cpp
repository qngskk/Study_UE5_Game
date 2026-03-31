// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGCTest.h"

// Sets default values
AMyGCTest::AMyGCTest()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyGCTest::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyGCTest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyGCTest::CreateObjects()
{
    // 注意：NewObject的第一个参数是Outer，这里使用this（当前Actor作为Outer）
    SafeReference = NewObject<AMyGCTest>(this, TEXT("SafeObject"));
    UnsafeReference = NewObject<AMyGCTest>(this, TEXT("UnsafeObject"));

    UE_LOG(LogTemp, Warning, TEXT("Created: Safe=%p, Unsafe=%p"), SafeReference, UnsafeReference);
}

void AMyGCTest::LogReferences()
{
    UE_LOG(LogTemp, Warning, TEXT("Safe: %s (%s), Unsafe: %s"),
        SafeReference ? *SafeReference->GetName() : TEXT("null"),
        IsValid(SafeReference) ? TEXT("valid") : TEXT("invalid"),
        UnsafeReference ? *UnsafeReference->GetName() : TEXT("null"));
}
