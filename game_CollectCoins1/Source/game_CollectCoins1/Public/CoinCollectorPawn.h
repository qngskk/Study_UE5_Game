// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Misc/Optional.h"
#include "GameFramework/Pawn.h"
# include "InputActionValue.h"
#include "CoinCollectorPawn.generated.h"

class UInputMappingContext;
class UInputAction;
class UCapsuleComponent;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
	class GAME_COLLECTCOINS1_API ACoinCollectorPawn : public APawn
{
	GENERATED_BODY()

	public:
		// Sets default values for this pawn's properties
		ACoinCollectorPawn();

	protected:
		// Called when the game starts or when spawned
		virtual void BeginPlay() override;

		///
		// Called to bind functionality to input
		virtual void SetupPlayerInputComponent(class UInputComponent * PlayerInputComponent) override;

		// move


	public:	
		// Called every frame
		virtual void Tick(float DeltaTime) override;
		// input
//		void HandleKeyboardInput(float DeltaTime);


		// component
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
			UCapsuleComponent * CapsuleComp;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
			UStaticMeshComponent * MeshComp;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
			USpringArmComponent * SpringArmComp;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
			UCameraComponent * CameraComp;

		// input asset


		// move speed
		UPROPERTY(EditAnywhere, Category = "Movement")
			float MoveSpeed = 600.0f;

		// 在你的类里，需要有一个移动组件
		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
			class UPawnMovementComponent* MovementComponent;

		// 1. 先在 .h 文件里声明两个函数 keyboard
		void MoveForward(float Value);
		void MoveRight(float Value);

		// mouse
		void Turn(float Value);
		void LookUp(float Value);
};
