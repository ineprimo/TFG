// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"


class UBDI_Intention;
class UBDI_DesireBase;
class UBDI_Desire;

#include "../Actor_Manager.h"
#include "BDIDatabase.h"
#include "BDI_Definitions.h"
#include "BDI_Agent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TFG2_API UBDI_Agent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBDI_Agent();


	UPROPERTY(EditAnywhere, Category= "BDI")
	FString agentName = TEXT("unknown");

	UPROPERTY(EditAnywhere, Category = "BDI")
	FText agentDialogue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	TArray<TSubclassOf<UBDI_Intention>> Intentions;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	TArray<TSubclassOf<UBDI_Desire>> Desires;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	TSubclassOf<UBDI_DesireBase> DesireBase;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	AgentID angentID;


	std::vector<std::shared_ptr<Belief>> agent_beliefs;
	std::vector<std::shared_ptr<Desire>> agent_desires;
	std::vector<std::shared_ptr<Intention>> agent_intentions;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void setBDI(BDIDatabase* d);
	void huh();
	bool runAgentLoop();
	void setBDIManager(UActor_Manager* m);

	void checkIntentions(std::vector<std::shared_ptr<Intention>> new_intentions);

private:

	BDIDatabase* database;
	UActor_Manager* manager;

};
