// Fill out your copyright notice in the Description page of Project Settings.


#include "AComponentTestActor.h"

// Sets default values
AAComponentTestActor::AAComponentTestActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    // 创建根组件
    RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
    RootComponent = RootScene;

    // 创建静态网格组件，附加到根
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootScene);

    // 创建另一个场景组件，附加到 MeshComp
    ChildScene = CreateDefaultSubobject<USceneComponent>(TEXT("ChildScene"));
    ChildScene->SetupAttachment(MeshComp);
}

// Called when the game starts or when spawned
void AAComponentTestActor::BeginPlay()
{
	Super::BeginPlay();
	
    UE_LOG(LogTemp, Log, TEXT("Actor BeginPlay: %s"), *GetName());
}

// Called every frame
void AAComponentTestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    // 这里可以添加每帧逻辑，但为了观察调用，可以打印一次
     static bool bOnce = true;
     if (bOnce) { UE_LOG(LogTemp, Log, TEXT("Actor Tick called")); bOnce = false; }
     
}

