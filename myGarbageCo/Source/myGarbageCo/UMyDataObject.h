// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "UMyDataObject.generated.h"

/**
 * 
 */
UCLASS()
class MYGARBAGECO_API UUMyDataObject : public UObject
{
	GENERATED_BODY()
	

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
    int32 Score;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
    FString Name;

    // 构造函数
    UUMyDataObject();

    // 重写 FinishDestroy 以观察销毁时机
    virtual void FinishDestroy() override;
};
