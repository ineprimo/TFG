// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BDI_Task.h"
#include "BDI_TalkTask.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TFG2_API UBDI_TalkTask : public UActorComponent, public BDI_Task
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBDI_TalkTask();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	void OpenNative_Implementation() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
