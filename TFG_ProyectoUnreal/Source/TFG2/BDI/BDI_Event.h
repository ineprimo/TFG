// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include<vector>
#include "BDI_Definitions.h"
#include "BDIDatabase.h"
#include "CoreMinimal.h"
#include "BDI_Event.generated.h"

USTRUCT(BlueprintType, Blueprintable)
struct FBDI_UpdateEvent
{
	GENERATED_BODY()
public:
	FBDI_UpdateEvent(AgentID w, AgentID t, BeliefType ty);
	FBDI_UpdateEvent();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	AgentID who;// = AgentID::No_one;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	AgentID target = AgentID::No_one;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	FString object = "None";

	// creencias a actualizar
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	BeliefType beliefTypesToUpdate = BeliefType::None;

	// deseos a actualizar
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	//TArray<Desire> DesiresToUpdate;
};

/**
 * 
 */
class TFG2_API BDI_Event 
{
public:
	BDI_Event();

	~BDI_Event();

	std::vector<int> beliefs_updates;
};




// dudas para mañana:
// como ponemos los eventos? desde donde se editan? si se editan desde el editor de ue5 (tiene sentido en el pipeline) tienen que ser clases de ue5 (o compatibles)
// para que se pueda editar desde ahi. Si son clases de c++ tiesas (como estas) entonces como se settean los eventos de cada task? -> creo que va a ser desde UE5 y puntx
// ----> esto implica que tengo que encontrar la manera de definir qué se actualiza (agentes se ponen dinamicamente, tipos se ponen en el editor ig??? -> por cada task hay
// que settear sus eventos)

// cuando se mande el evento al manager, se actualizara solo para los agentes que esten viendo al agente que ha mandado el evento o el agente que ha sifrido el task (el evento
// tiene que guardar el who y el target y chequearlo en el update de cada agente)

// al ejecutar/actualizar con el evento, se tienen que crear o borrar beliefs/desires de cada agente