// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_TalkTask.h"

// Sets default values for this component's properties
UBDI_TalkTask::UBDI_TalkTask()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBDI_TalkTask::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UBDI_TalkTask::OpenNative_Implementation()
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Purple, TEXT("DIVAAAAAAAAAAA ATEEEEEEEEEE"));

}


// Called every frame
void UBDI_TalkTask::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

