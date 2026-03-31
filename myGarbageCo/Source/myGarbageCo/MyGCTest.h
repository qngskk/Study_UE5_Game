// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyGCTest.generated.h"

UCLASS()
class MYGARBAGECO_API AMyGCTest : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyGCTest();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;




	////////////////////////////////
	// 被GC追踪的安全指针
	UPROPERTY()
	UObject* SafeReference;

	// 不被GC追踪的危险指针
	UObject* UnsafeReference;

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "GC Test")
	void CreateObjects();

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "GC Test")
	void LogReferences();
};
