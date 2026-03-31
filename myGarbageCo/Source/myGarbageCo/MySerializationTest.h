// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
# include "InputActionValue.h" // input action
#include "MySerializationTest.generated.h"


class UInputMappingContext;
class UInputAction;

UCLASS()
class MYGARBAGECO_API AMySerializationTest : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMySerializationTest();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


	////////////////////////////////////////
	// 会被自动序列化的属性
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Serialization")
	float AutoFloat;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "stats")
		float testHealth;

	UFUNCTION(BlueprintCallable, Category = "Stats")
		void TakeDamage(float DamageAmount);

	// 不会被自动序列化的属性
	float ManualFloat;

	// 重写序列化函数
	virtual void Serialize(FArchive& Ar) override;

	// input mapping
	UPROPERTY(EditAnywhere, Category = "Input")
		UInputMappingContext * InputMappingContext;
	// input action
	UPROPERTY(EditAnywhere, Category = "Input")
		UInputAction * IncreaseHealthAction;

	// input process func
	UFUNCTION()
		void OnIncreaseHealth(const FInputActionValue & Value);

};
