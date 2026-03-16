// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

class UBDI_Agent;
//class BDIDatabase;
#include "BDI/BDIDatabase.h"
#include "Actor_Manager.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TFG2_API UActor_Manager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UActor_Manager();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	TArray<AActor*> agents;

	std::unique_ptr<BDIDatabase> database;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;


public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	void setAgents();

	std::vector<std::shared_ptr<Intention>> checkIntentions(std::vector<std::shared_ptr<Belief>> b, std::vector<std::shared_ptr<Desire>> d);
		
};
