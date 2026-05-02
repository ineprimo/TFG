// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

//#include "BDI_TaskType.h"
#include "../BDI_Event.h"
#include "BDI_Task.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class TFG2_API ABDI_Task : public AActor
{
	GENERATED_BODY()
public:
	ABDI_Task();
	~ABDI_Task();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool succesful = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool cancelled = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool ended = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool started = false;


	UPROPERTY(BlueprintReadWrite, EditInstanceOnly)
	float timer_c = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* who = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* target = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBDI_UpdateEvent event;

	UFUNCTION(BlueprintImplementableEvent)
	void ExecTask();

	UFUNCTION(BlueprintImplementableEvent)
	void resetTimer();

	bool wasSuccesfull();
	bool hasEnded();
	bool wasCancelled();

	void reset();

	void setAgents(AActor* w, AActor* t);
	void resetSuccessful();

	FBDI_UpdateEvent ThrowUpdateEvent();


};
