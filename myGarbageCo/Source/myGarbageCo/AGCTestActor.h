// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AGCTestActor.generated.h"

class UUMyDataObject;

UCLASS()
class MYGARBAGECO_API AAGCTestActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAGCTestActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//////////////////////////////////////////
	// 安全引用（被 GC 追踪）
	UPROPERTY()
	UUMyDataObject* SafeRef;

	// 不安全引用（不被 GC 追踪）
	UUMyDataObject* UnsafeRef;

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "GC Test")
	void CreateObjects();

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "GC Test")
	void LogRefs();
};
