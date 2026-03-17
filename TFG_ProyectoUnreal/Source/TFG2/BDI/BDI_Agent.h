// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"


struct FAIStimulus;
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

	/*
	 *Esta funcion se bindea al componente de percepcion del agente, y se llama cada vez que el agente percibe otro actor con los compenentes de percepcion. Debe tener esta firma
	 *El parametro Actor es el actor que ha sido percibido o dejado de ser percibido, y el parametro Stimulus contiene informacion sobre la percepcion, como la intensidad de la señal, la ubicacion del actor, etc.
	 *En esta funcion, el agente puede actualizar sus creencias en base a la nueva informacion recibida (de momento lo que ve)
	 *
	 *De momento esto sustituye a la funcion de actualizar creencias llamandose en cada tick,
	 *ya que lo gestiona unreal directamente como un evento
	 */
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	/*
	 *Estas funciones deberian llamarse a modo de "eventos"
	 *Es decir, en vez de llamarlas en cada tick comprobando si ha cambiado algo
	 *se llamaría a (por ejemplo) addBelief cuando el agente coge un arma desde el componente que haga que ha cogido un arma
	 *He cogido un arma -> Se lo digo al cerebro
	 *En vez de
	 *Oye tengo un arma?
	 */
	void addBelief(const std::shared_ptr<Belief>& NewBelief);
	void removeBelief(std::string BeliefName);
	bool hasBelief(const std::string& BeliefName) const;

	void checkIntentions(std::vector<std::shared_ptr<Intention>> new_intentions);

private:

	BDIDatabase* database;
	UActor_Manager* manager;

};
