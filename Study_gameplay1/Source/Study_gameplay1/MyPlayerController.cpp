// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPlayerController.h"
#include "MyGameMode.h"
# include "MyPlayerState.h"
// #include "InputCoreTypes.h"  // 包含按键定义 old input



void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("[PlayerController] BeginPlay"));
}

void AMyPlayerController::AddScore(int32 Value)
{
    UE_LOG(LogTemp, Log, TEXT("[PlayerController] AddScore called with value %d"), Value);

    // 获取当前的 GameMode
    if (AMyGameMode* GM = Cast<AMyGameMode>(GetWorld()->GetAuthGameMode()))
    {
        GM->OnPlayerScoreChanged(Value);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("[PlayerController] Failed to get MyGameMode"));
    }

    // 与 PlayerState 通信
    if (AMyPlayerState* PS = GetPlayerState<AMyPlayerState>())
    {
        PS->AddScore(Value);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[PlayerController] Failed to get PlayerState!"));
    }
}

//void AMyPlayerController::SetupInputComponent()
//{
//    Super::SetupInputComponent();
//
//    // 绑定按键 F 到函数
//    InputComponent->BindAction("IncreaseScore", IE_Pressed, this, &AMyPlayerController::OnIncreaseScore);
//}

//void AMyPlayerController::OnIncreaseScore()
//{
//    AddScore(10);  // 每次按 F 增加 10 分
//}

void AMyPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();


    // 获取增强输入组件
    UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
    if (!EnhancedInput)
    {
        UE_LOG(LogTemp, Warning, TEXT("[PlayerController] EnhancedInputComponent not available"));
        return;
    }

    // 将映射上下文添加到本地玩家子系统
    if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
        {
            if (IMC_Test)
            {
                Subsystem->AddMappingContext(IMC_Test, 0);
                UE_LOG(LogTemp, Log, TEXT("[PlayerController] Added mapping context"));
            }
        }
    }

        if (IA_IncreaseScore)
        {
            EnhancedInput->BindAction(IA_IncreaseScore, ETriggerEvent::Started, this, &AMyPlayerController::OnIncreaseScore);
        }
}

void AMyPlayerController::OnIncreaseScore(const FInputActionValue& Value)
{
    // 这里可以获取输入值（如果是轴输入，可以获取幅度），但按键是数字型，直接调用 AddScore
    AddScore(10);
}
