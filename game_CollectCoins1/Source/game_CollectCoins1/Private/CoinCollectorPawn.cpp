// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinCollectorPawn.h"

# include "Components/CapsuleComponent.h"
# include "Components/StaticMeshComponent.h"
# include "GameFramework/SpringArmComponent.h"
# include "Camera/CameraComponent.h"
# include "EnhancedInputComponent.h"
# include "EnhancedInputSubsystems.h"

// for input
#include "GameFramework/PlayerController.h"
#include "GameFramework/FloatingPawnMovement.h"
// #include "Framework/Application/SlateApplication.h"

ACoinCollectorPawn::ACoinCollectorPawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	RootComponent = CapsuleComp;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(CapsuleComp);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	// mouse control
	if (SpringArmComp)
	{
		SpringArmComp->SetupAttachment(CapsuleComp);
		SpringArmComp->bUsePawnControlRotation = true;
		UE_LOG(LogTemp, Warning, TEXT("SpringArm bUsePawnControlRotation set to true"));
	}

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	if (CameraComp && SpringArmComp)
	{
		CameraComp->SetupAttachment(SpringArmComp);
	}

	// 在 CoinCollectorPawn.cpp 的构造函数里
	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
	if (MovementComponent)
	{
		MovementComponent->UpdatedComponent = RootComponent;
	}
	AutoReceiveInput = EAutoReceiveInput::Player0;		// set here ? bp class defaults.
}

// Called when the game starts or when spawned
void ACoinCollectorPawn::BeginPlay()
{
	Super::BeginPlay();

	// input subsystem set
	// 设置 Pawn 自身的控制器旋转标志（虽然弹簧臂会覆盖，但确保）
	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = true;
	bUseControllerRotationRoll = false; // 通常不需要

	// 确保弹簧臂跟随控制器旋转
	if (SpringArmComp)
	{
		SpringArmComp->bUsePawnControlRotation = true;
		UE_LOG(LogTemp, Warning, TEXT("SpringArm bUsePawnControlRotation = true"));
	}

	// 可选：锁定相机 Pitch 范围（避免翻转）
	if (CameraComp)
	{
		CameraComp->bUsePawnControlRotation = false; // 相机本身不旋转，由弹簧臂控制
	}
}

// Called every frame
void ACoinCollectorPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// 2. 在 .cpp 文件里实现它们
void ACoinCollectorPawn::MoveForward(float Value)
{
	UE_LOG(LogTemp, Warning, TEXT("MoveForward: %f"), Value);
	if (Controller != nullptr && Value != 0.0f)
	{
		// 获取控制器的旋转，并只取 Yaw 轴，这样移动方向就会跟随摄像机
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void ACoinCollectorPawn::MoveRight(float Value)
{
	UE_LOG(LogTemp, Warning, TEXT("MoveRight: %f"), Value);
	if (Controller != nullptr && Value != 0.0f)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}


void ACoinCollectorPawn::Turn(float Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Turn: %f"), Value);   // 添加调试
	if (Controller != nullptr && Value != 0.0f)
	{
		AddControllerYawInput(Value);
		UE_LOG(LogTemp, Warning, TEXT("Current Yaw: %f"), Controller->GetControlRotation().Yaw);
	}
}

void ACoinCollectorPawn::LookUp(float Value)
{
	UE_LOG(LogTemp, Warning, TEXT("LookUp: %f"), Value);
	if (Controller != nullptr && Value != 0.0f)
	{
		AddControllerPitchInput(- Value);
		UE_LOG(LogTemp, Warning, TEXT("Current Pitch: %f"), Controller->GetControlRotation().Pitch);
	}
}

// 3. 在 SetupPlayerInputComponent 里绑定它们
void ACoinCollectorPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 直接绑定 "MoveForward" 和 "MoveRight" 这两个轴映射
	// 请确保你的项目设置里已经创建了这两个轴映射 (W/S 和 A/D)
	PlayerInputComponent->BindAxis("MoveForward", this, &ACoinCollectorPawn::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ACoinCollectorPawn::MoveRight);
	// mouse
	PlayerInputComponent->BindAxis("Turn", this, &ACoinCollectorPawn::Turn);
	PlayerInputComponent->BindAxis("LookUp", this, &ACoinCollectorPawn::LookUp);
}
