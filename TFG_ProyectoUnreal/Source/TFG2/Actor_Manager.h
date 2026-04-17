// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <memory>
#include <vector>

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BDI/BDI_Definitions.h"
#include "Actor_Manager.generated.h"

struct Desire;
struct Belief;
struct Intention;
class UBDI_Agent;
class ABDI_Intention;
class BDIDatabase;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TFG2_API UActor_Manager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UActor_Manager();

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	TArray<AActor*> agents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	TArray<TSubclassOf<ABDI_Intention>> intentions;

	std::unique_ptr<BDIDatabase> database;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void setAgents();
	BDIDatabase* getDatabase() const { return database.get(); }

	std::vector<std::unique_ptr<Intention>> checkIntentions(const std::vector<std::unique_ptr<Belief>>& b, const std::vector<std::unique_ptr<Desire>>& d);

	// mete un evento a la cola
	void addEvent();
	
	//
	ABDI_Intention* getIntention(Intention* i);
	AActor* getIntentionActor(Intention* i);
	AActor* getActorByID(AgentID id);
		
};
