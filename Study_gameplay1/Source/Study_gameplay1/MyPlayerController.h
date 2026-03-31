// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
/// for input ////
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
# include "InputActionValue.h"
/// /////
#include "MyPlayerController.generated.h"

// class UInputMappingContext;
// class UInputAction;

/**
 * 
 */
UCLASS()
class STUDY_GAMEPLAY1_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;

	// 控制台可调用的函数，用于模拟玩家行为
	UFUNCTION(Exec, BlueprintCallable, Category = "Player")
	void AddScore(int32 Value);

//	void SetupInputComponent() override;
//	void OnIncreaseScore();





///////////////////////// for input ////////////////////////

virtual void SetupInputComponent() override;
void OnIncreaseScore(const FInputActionValue& Value);

protected:
UPROPERTY(EditAnywhere, Category = "Input")
UInputMappingContext* IMC_Test;

UPROPERTY(EditAnywhere, Category = "Input")
UInputAction* IA_IncreaseScore;
//////////////////////////////////////////////////////////////
};
