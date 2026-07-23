// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <memory>
#include <vector>
#include <queue>

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BDI/BDI_Definitions.h"
#include "BDI/BDI_Event.h"
#include "Interfaces/IHttpRequest.h"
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

	std::queue<FBDI_UpdateEvent> pendingEvents;
	int agentsForCurrentPendingEvent = 0;

	std::unique_ptr<BDIDatabase> database;

	TArray<FTicket> pendingTickets;
	FTicket currentRequest;
	bool llmDoingStuff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "", meta = (AllowPrivateAccess = "true"))
	FString url = "http://192.168.1.131:5000";

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void setAgents();
	void resetIntentions();
	BDIDatabase* getDatabase() const { return database.get(); }
	void addAgentToPendingRequests(FTicket t);
	void tryNextRequest();

	std::vector<Intention> checkIntentions(const std::vector<Belief>& b, const std::vector<Desire>& d);

	// mete un evento a la cola
	void addEvent(FBDI_UpdateEvent event);
	void addEvent(ABDI_Intention* i);
	std::queue<FBDI_UpdateEvent> getPendingEvents();
	FBDI_UpdateEvent getNextEvent();
	
	//
	ABDI_Intention* getIntention(Intention i);
	AActor* getIntentionActor(Intention i);
	AActor* getActorByID(AgentID id);

	static TArray<FString> enumNames(const UEnum* EnumPtr);
	void initLLM();

private:
	void onInitFinished(FHttpRequestPtr Request, const FHttpResponsePtr Response, const bool bWasSuccessful);
	void requestDesiresFromLLM();
	void onLLMResponseReceived(FHttpRequestPtr Request, const FHttpResponsePtr Response, const bool bWasSuccessful);

	void desiresRequested(AgentID who, AgentID target, const TSharedPtr<FJsonObject>& JsonObject) const;
	void intentionsRequested(AgentID who, AgentID target, const TSharedPtr<FJsonObject>& JsonObject) const;
	void dialogueRequested(const FString& response) const;
};
