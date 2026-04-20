// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <string>

#include "CoreMinimal.h"

#include "Components/ActorComponent.h"

#include "../Actor_Manager.h"
#include "BDI/BDIDatabase.h"

#include "Interfaces/IHttpRequest.h"

#include "BDI_Agent.generated.h"

enum class AgentID : uint8;
struct FAIStimulus;
class UBDI_Intention;
class UBDI_DesireBase;
class UBDI_Desire;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TFG2_API UBDI_Agent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBDI_Agent();

private:
	UPROPERTY(EditAnywhere, Category= "BDI", meta = (AllowPrivateAccess = "true"))
	FString agentName = TEXT("unknown");

	UPROPERTY(EditAnywhere, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	FText agentDialogue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	TArray<ABDI_Intention*> Intentions = TArray<ABDI_Intention*>();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	TArray<TSubclassOf<UBDI_Desire>> Desires = TArray<TSubclassOf<UBDI_Desire>>();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	AgentID agentID;


	std::vector<Belief> agent_beliefs = std::vector<Belief>();
	std::vector<Desire> agent_desires = std::vector<Desire>();
	std::vector<Intention> agent_intentions = std::vector<Intention>();

	UPROPERTY()
	UActor_Manager* manager;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	AgentID getAgentID();
	void setBDI(BDIDatabase* d);
	bool runAgentLoop();
	void setBDIManager(UActor_Manager* m);

	/// <summary>
	/// Busca la intencion que se desee (desde las reglas ya que hay que pasarle el struct de las reglas) y genera un objeto con el plan de la intencion
	/// para que se ejecute cuando toque
	/// </summary>
	/// <param name="i"></param>
	bool addIntention(Intention i);

	/// <summary>
	/// Esta funcion se bindea al componente de percepcion del agente, y se llama cada vez que el agente percibe otro actor con los compenentes de percepcion. Debe tener esta firma
	/// El parametro Actor es el actor que ha sido percibido o dejado de ser percibido, y el parametro Stimulus contiene informacion sobre la percepcion, como la intensidad de la se�al, la ubicacion del actor, etc.
	/// En esta funcion, el agente puede actualizar sus creencias en base a la nueva informacion recibida(de momento lo que ve)
	/// 
	/// De momento esto sustituye a la funcion de actualizar creencias llamandose en cada tick,
	/// ya que lo gestiona unreal directamente como un evento
	/// </summary>
	/// <param name="Actor">Actor percibido</param>
	/// <param name="Stimulus">Informacion del estimulo</param>
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	/*
	 Estas funciones deberian llamarse a modo de "eventos"
	 Es decir, en vez de llamarlas en cada tick comprobando si ha cambiado algo
	 se llamar�a a (por ejemplo) addBelief cuando el agente coge un arma desde el componente que haga que ha cogido un arma
	 He cogido un arma -> Se lo digo al cerebro
	 En vez de
	 �Oye tengo un arma?
	 */

	/// <summary>
	/// A�ade un belief al cerebro,
	/// son necesarios los parametros de la constructora del belief
	/// por si no existe en la base de datos
	/// </summary>
	/// <typeparam name="T">Tipo del Belief</typeparam>
	/// <typeparam name="...Args">Argumentos de la constructora del belief (sin el nombre), en caso de que no exista</typeparam>
	/// <param name="key">Nombre del belief</param>
	/// <param name="args">Argumentos de la constructora del belief (sin el nombre), en caso de que no exista</param>
	void addBelief(std::string key, BeliefType ty, AgentID w, AgentID t = AgentID::No_one, std::string o = "None")
	{
		Belief belief = manager->getDatabase()->getBelief(key);
		if (belief.type == BeliefType::None)
		{
			belief = manager->getDatabase()->createBelief(key, ty, w, t, o);
		}

		if (!hasBelief(belief.name)) {
			agent_beliefs.push_back(belief);
			// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Nueva creencia adquirida: %s"), *FString(NewBelief->name.c_str())));
		}
	}
	std::unique_ptr<Belief> getNewBelief(BeliefType ty, AgentID w, AgentID t, std::string o);
	/// <summary>
	/// Elimina un belief del cerebro, dado su nombre. Si el belief no existe, no hace nada
	/// </summary>
	/// <param name="BeliefName">Nombre del belief</param>
	void removeBelief(std::string BeliefName);
	/// <summary>
	/// Comprueba si existe un belief con el nombre especificado
	/// </summary>
	/// <param name="BeliefName">Nombre del belief</param>
	/// <returns>Devuelve true si existe un belief con ese nombre, de lo contrario devuelve false</returns>
	bool hasBelief(const std::string& BeliefName) const;

	/// <summary>
	/// A�ade un belief al cerebro,
	/// son necesarios los parametros de la constructora del belief
	/// por si no existe en la base de datos
	/// </summary>
	void addDesire(DesireType ty, AgentID w, AgentID t);
	/// <summary>
	/// Elimina un desire del cerebro, dado su nombre. Si el desire no existe, no hace nada
	/// </summary>
	/// <param name="DesireName">Nombre del desire</param>
	void removeDesire(const std::string& DesireName);
	/// <summary>
	/// Comprueba si existe un desire con el nombre especificado
	/// </summary>
	/// <param name="DesireName">Nombre del desire</param>
	/// <returns>Devuelve true si existe un desire con ese nombre, de lo contrario devuelve false</returns>
	bool hasDesire(const std::string& DesireName) const;
	
	/// <summary>
	/// procesa los eventos
	/// </summary>
	void processEvents();

	/// <summary>
	/// comprueba si este agente esta viendo al indicado
	/// </summary>
	/// <param name="id"></param>
	/// <returns></returns>
	bool isSeeingAgent(AgentID id);

	/// <summary>
	/// devuelve todos los beliefs del mismo tipo (arreglable con otra estructura de datos lolazo maximoooooooooooooo)
	/// </summary>
	/// <returns></returns>
	std::vector<Belief> getBeliefsByType(BeliefType t);
	/// <summary>
	/// Pide al llm desires segun los beliefs.\n
	/// Se conecta al servidor local del llm y ejecuta la llamada rest que le da los deseos a partir de los beliefs parseados
	/// </summary>
	void requestDesiresFromLLM();

	void checkIntentions(std::vector<Intention> new_intentions);

private:
	/// <summary>
	/// Funcion que parsea los desires que le devuelve el llm y los convierte en objetos de tipo Desire para que el agente los tenga.\n
	/// Se ejecuta cuando el servidor del llm responde a la peticion de deseos
	/// </summary>
	/// <param name="Request">La solicitud HTTP enviada al servidor del llm</param>
	/// <param name="Response">La respuesta recibida del servidor del llm</param>
	/// <param name="bWasSuccessful">Indica si la solicitud fue exitosa</param>
	void onLLMResponseReceived(FHttpRequestPtr Request, const FHttpResponsePtr Response, bool bWasSuccessful);

	/// <summary>
	/// Funcion de apoyo que parsea los beliefs a texto comun
	/// </summary>
	/// <returns>Beliefs en formato de texto</returns>
	FString beliefsToText() const;
};


