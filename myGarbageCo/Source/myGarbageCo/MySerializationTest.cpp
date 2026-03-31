// Fill out your copyright notice in the Description page of Project Settings.


#include "MySerializationTest.h"

//
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Engine.h"
#include "InputMappingContext.h"
#include "InputAction.h"
//

// Sets default values
AMySerializationTest::AMySerializationTest()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;						// deepseek told it's a false.
	AutoFloat = 0.0f;
	testHealth = 3.6f;
	ManualFloat = 0.0f;

	 // 让这个 Actor 能够接收输入（重要！）
    AutoReceiveInput = EAutoReceiveInput::Player0;

}

// Called when the game starts or when spawned
void AMySerializationTest::BeginPlay()
{
	Super::BeginPlay();
	
	// 获取玩家控制器，并将输入映射上下文添加到其子系统
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            if (InputMappingContext)
            {
                Subsystem->AddMappingContext(InputMappingContext, 0);
            }
        }
    }

    // 绑定输入动作
    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
    {
        if (IncreaseHealthAction)
        {
            EnhancedInputComponent->BindAction(IncreaseHealthAction, ETriggerEvent::Started, this, &AMySerializationTest::OnIncreaseHealth);
        }
    }
}

// Called every frame
void AMySerializationTest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMySerializationTest::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    // 手动序列化一个整数数组
    TArray<int32> IntArray;
    if (Ar.IsSaving())
    {
        IntArray.Add(1);
        IntArray.Add(2);
        IntArray.Add(3);
    }
    Ar << IntArray; // 序列化数组

    if (Ar.IsLoading())
    {
        UE_LOG(LogTemp, Log, TEXT("Loaded IntArray has %d elements"), IntArray.Num());
        for (int32 Val : IntArray)
        {
            UE_LOG(LogTemp, Log, TEXT("  %d"), Val);
        }
    }
}

void AMySerializationTest::TakeDamage(float DamageAmount)
{
	// reduce health
	testHealth -= DamageAmount;

	if (testHealth < 0.0f)
		testHealth = 0.0f;

	if (GEngine)
	{
		FString DebugMessage = FString::Printf(TEXT("Took damage: %.1f, testHealth remaining: %.1f"), DamageAmount, testHealth);
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, DebugMessage);
	}

	if (testHealth <= 0.0f)
    {
        // 这里可以添加死亡后的行为，如销毁 Actor 或播放动画
        // 例如：Destroy();
        UE_LOG(LogTemp, Warning, TEXT("Actor %s has died!"), *GetName());
    }
}

void AMySerializationTest::OnIncreaseHealth(const FInputActionValue& Value)
{
    // 增加生命值
    testHealth += 10.0f;

    // 限制最大生命值（可选）
    if (testHealth > 100.0f)
        testHealth = 100.0f;

    // 打印到屏幕
    if (GEngine)
    {
        FString Message = FString::Printf(TEXT("testHealth increased: %.1f"), testHealth);
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, Message);
    }

    UE_LOG(LogTemp, Log, TEXT("testHealth increased: %.1f"), testHealth);
}
