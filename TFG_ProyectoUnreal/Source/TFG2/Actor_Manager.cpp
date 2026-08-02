// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Manager.h"

#include "HttpModule.h"
#include "UI_Text.h"
#include "BDI/BDI_Agent.h"
#include "Engine/Engine.h"
#include "BDI/BDIDatabase.h"
#include "BDI/Intentions/BDI_Intention.h"
#include "Components/WidgetComponent.h"
#include "Interfaces/IHttpResponse.h"

// Sets default values for this component's properties
UActor_Manager::UActor_Manager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	llmDoingStuff = true;
}


// Called when the game starts
void UActor_Manager::BeginPlay()
{
	Super::BeginPlay();

	database = std::make_unique<BDIDatabase>();
	database->setDatabase();
	std::vector<rule> w = database->getWorld();
	int s = w.size();
	FString omg = FString::FromInt(s);
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, omg);

	setAgents();
	resetIntentions();
	initLLM();
}



// Called every frame
void UActor_Manager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	tryNextRequest();
}

void UActor_Manager::setAgents()
{
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::FromInt(agents.Num()));


	for (int i = 0; i < agents.Num(); i++) {

		auto a = agents[i]->FindComponentByClass<UBDI_Agent>(); // ->setBDI(database);
		
		// le pasa este componente
		a->setBDIManager(this);
		a->setBDI(database.get());
	}

}

void UActor_Manager::resetIntentions()
{
	for (int i = 0; i < intentions.Num(); i++)
	{
		intentions[i].GetDefaultObject()->reset();
	}
}

void UActor_Manager::addAgentToPendingRequests(FTicket t)
{
	if (!IsValid(t.agent)) return;

	if(!t.agent->isOnResponseQueue())
	{
		t.agent->setResponseQueue(true);
		pendingTickets.HeapPush(t);
		tryNextRequest();
	}
	else
	{
		t.agent->addTicketToBuffer(t);
	}
}

void UActor_Manager::tryNextRequest()
{
	if (!llmDoingStuff && !pendingTickets.IsEmpty()) 
	{
		FTicket newTicket;
		pendingTickets.HeapPop(newTicket);

		if (IsValid(newTicket.agent))
		{
			llmDoingStuff = true;
			requestDesiresFromLLM(newTicket);
		}
	}
}
std::vector<Intention> UActor_Manager::checkIntentions(const std::vector<Belief>& b, const std::vector<Desire>& d)
{
	std::vector<Intention> sol = std::vector<Intention>();
	std::vector<Desire> des = std::vector<Desire>();

	// esto hace que pete lol
	// recorre sus deseos y busca las intenciones que cuadren segun las reglas
	for (int i = 0; i < d.size(); i++) {

		std::vector<rule> w = database->getWorld();
		int s = w.size();
		FString omg = FString::FromInt(s);
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, omg);

		rule c = w[1];

		// busca la regla
		bool found = false;
		int j = 0;

		des.push_back(d[i]);
		// w[j].has(b, des)
		while (j < w.size() && !found) {
			FString mecago = FString::FromInt(j);
			
			//UE_LOG(LogTemp, Log, TEXT("contador para el world %d, size del world %d"), j, w.size());
			c = w[j];

			if (c.has(b, des)) {
				//world[i].getRule();
				found = true;
			}
			j++;
		}

		if (found) {
			FString omg2 = FString::FromInt(j);
			//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, omg2);

			sol.push_back(w[j].getIntention());
		}
		des.clear();

		// llama al database con los beliefs y el deseo especifico y devuelve una intencion o posible intencion
		//Intention a = database->getIntention(b, d[i]);
		//sol.push_back(a);
	}

	return sol;
}

void UActor_Manager::addEvent(FBDI_UpdateEvent event)
{
	pendingEvents.push(event);
}

void UActor_Manager::addEvent(ABDI_Intention* i)
{
	FBDI_UpdateEvent event = FBDI_UpdateEvent(i->whoID, i->targetID); // { i->whoID, i->beliefs[indx].target, "None", i->beliefs[indx].type };

	for (int indx = 0; indx < i->beliefs.Num(); indx++) {

		// solo para debug
		std::string a = enum_to_string<BeliefType>(i->beliefs[indx].type);
		std::string b = enum_to_string<AgentID>(i->whoID);
		std::string c = enum_to_string<AgentID>(i->targetID);
		FString belief = FString(a.c_str());
		FString whos = FString(b.c_str());
		FString target = FString(c.c_str());

		event.beliefTypesToUpdate.Add(i->beliefs[indx].type);

		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("adding new belief where %s %s"), *target, *belief));

	}
	for (int indx = 0; indx < i->desires.Num(); indx++) {
		event.desireTypesToUpdate.Add(i->desires[indx].type);
	}


	// 
	pendingEvents.push(event);

}

std::queue<FBDI_UpdateEvent> UActor_Manager::getPendingEvents()
{
	return pendingEvents;
}

FBDI_UpdateEvent UActor_Manager::getNextEvent()
{
	if (pendingEvents.empty())
		return FBDI_UpdateEvent();

	agentsForCurrentPendingEvent++;
	FBDI_UpdateEvent event = pendingEvents.front();
	
	// si se le ha dado a todos agentes se reinicia el contador y se quita el evento 
	if (agentsForCurrentPendingEvent > agents.Num()) {
		agentsForCurrentPendingEvent = 0;
		pendingEvents.pop();
	}
	return event;
}

ABDI_Intention* UActor_Manager::getIntention(Intention i)
{
	// instancia la nueva intencion
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	FActorSpawnParameters params = FActorSpawnParameters();
	params.Template = Cast<AActor>(intentions[(int)i.type].Get());
	ABDI_Intention* intention = GetWorld()->SpawnActor<ABDI_Intention>(
		intentions[(int)i.type],
		{0,0,0},
		{0,0,0}
		);

	// settea los agentes involucrados
	intention->setAgents(i.who, i.target);

	// genera los planes
	intention->generatePlan(intention);

	//return result;
	return intention;
}

AActor* UActor_Manager::getIntentionActor(Intention i)
{
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	AActor* intention = GetWorld()->SpawnActor<AActor>(
		intentions[(int)i.type],
		{ 0,0,0 },
		{ 0,0,0 }
	);
	
	return intention;
}

AActor* UActor_Manager::getActorByID(AgentID id)
{
	if (id == AgentID::No_one || id == AgentID::Unknown || id == AgentID::Me)
		return nullptr;
	return agents[(int)id - 3];
}

TArray<FString> UActor_Manager::enumNames(const UEnum* EnumPtr)
{
	TArray<FString> Names;
	if (!EnumPtr) return Names;

	for (int32 i = 0; i < EnumPtr->NumEnums() - 1; i++)
	{
		Names.Add(EnumPtr->GetNameStringByIndex(i));
	}
	return Names;
}

void UActor_Manager::initLLM()
{
	TArray<FString> AgentNames = enumNames(StaticEnum<AgentID>());
	TArray<FString> beliefNames = enumNames(StaticEnum<BeliefType>());
	TArray<FString> desireNames = enumNames(StaticEnum<DesireType>());
	TArray<FString> intentionNames = enumNames(StaticEnum<IntentionType>());

	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());

	TArray<TSharedPtr<FJsonValue>> AgentJsonArray;
	for (FString Name : AgentNames) AgentJsonArray.Add(MakeShareable(new FJsonValueString(Name)));
	TArray<TSharedPtr<FJsonValue>> BeliefJsonArray;
	for (FString Name : beliefNames) BeliefJsonArray.Add(MakeShareable(new FJsonValueString(Name)));
	TArray<TSharedPtr<FJsonValue>> DesireJsonArray;
	for (FString Name : desireNames) DesireJsonArray.Add(MakeShareable(new FJsonValueString(Name)));
	TArray<TSharedPtr<FJsonValue>> IntentionJsonArray;
	for (FString Name : intentionNames) IntentionJsonArray.Add(MakeShareable(new FJsonValueString(Name)));

	JsonObject->SetArrayField("agent_ids", AgentJsonArray);
	JsonObject->SetArrayField("belief_types", BeliefJsonArray);
	JsonObject->SetArrayField("desire_types", DesireJsonArray);
	JsonObject->SetArrayField("intention_types", IntentionJsonArray);

	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

	FHttpModule* Http = &FHttpModule::Get();
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = Http->CreateRequest();

	Request->OnProcessRequestComplete().BindUObject(this, &UActor_Manager::onInitFinished);

	Request->SetURL(url + "/init");
	Request->SetVerb("POST");
	Request->SetHeader("Content-Type", "application/json");
	
	Request->SetContentAsString(OutputString);
	Request->ProcessRequest();
}

void UActor_Manager::onInitFinished(FHttpRequestPtr Request, const FHttpResponsePtr Response, const bool bWasSuccessful)
{
	llmDoingStuff = false;

	if (!bWasSuccessful || !Response.IsValid() || Response->GetResponseCode() != 200)
	{
		UE_LOG(LogTemp, Error, TEXT("Error conectando con el LLM"));

		return;
	}

	tryNextRequest();
}

void UActor_Manager::requestDesiresFromLLM(const FTicket& ticket)
{
	// Inicializando la llamada y el json
	FHttpModule* Http = &FHttpModule::Get();
	const TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = Http->CreateRequest();
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());

	// El agente siempre viaja
	JsonObject->SetStringField(TEXT("agent"), FString(enum_to_string(ticket.agent->getAgentID()).c_str()));

	// Segun el tipo de peticion
	switch (ticket.type)
	{
	case RequestType::Desire:
		JsonObject->SetStringField(TEXT("beliefs"), ticket.agent->beliefsToText()); // Texto comun para el llm
		Request->SetURL(url + "/evaluar_beliefs");
		break;
	case RequestType::Intention:
		JsonObject->SetStringField(TEXT("desires"), ticket.agent->desiresToText()); // Texto comun para el llm
		Request->SetURL(url + "/evaluar_desires");
		break;
	case RequestType::Dialogue:
		JsonObject->SetStringField(TEXT("prompt"), ticket.payloadText);
		JsonObject->SetStringField(TEXT("beliefs"), ticket.agent->beliefsToText());
		JsonObject->SetStringField(TEXT("desires"), ticket.agent->desiresToText());
		JsonObject->SetStringField(TEXT("intentions"), ticket.agent->intentionsToText());
		Request->SetURL(url + "/generar_respuesta");
		break;
	case RequestType::None:
		llmDoingStuff = false;
		tryNextRequest();
		return;
	default:
		break;
	}
		
	// Serializacion del json
	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

	// Cosas de la llamada http
	Request->SetTimeout(120.0f);
	Request->OnProcessRequestComplete().BindUObject(this, &UActor_Manager::onLLMResponseReceived, ticket);
	Request->SetVerb("POST");
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	Request->SetContentAsString(OutputString);
	Request->ProcessRequest();
}

void UActor_Manager::onLLMResponseReceived(FHttpRequestPtr Request, const FHttpResponsePtr Response, const bool bWasSuccessful, FTicket currentTicket)
{
	// Reset
	llmDoingStuff = false;
	if (IsValid(currentTicket.agent))
	{
		currentTicket.agent->setResponseQueue(false);

		// Para tickets atrasados
		FTicket newTicket;

		if (currentTicket.agent->getTicketFromBuffer(newTicket))
		{
			addAgentToPendingRequests(newTicket);
		}
	}

	if (!bWasSuccessful || !Response.IsValid() || Response->GetResponseCode() != 200)
	{
		UE_LOG(LogTemp, Error, TEXT("Error conectando con el LLM"));
		tryNextRequest();
		return;
	}
	
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Response->GetContentAsString());

	if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
	{
		if (currentTicket.type == RequestType::Dialogue)
		{
			FString response;
			if (JsonObject->TryGetStringField(TEXT("response"), response))
				dialogueRequested(currentTicket.agent, response);
		}
		else
		{
			// LLM devuelve un desire de un tipo
			FString WhoStr, TargetStr;

			if (JsonObject->TryGetStringField(TEXT("who"), WhoStr)
				&& JsonObject->TryGetStringField(TEXT("target"), TargetStr))
			{
				// Sacamos los ids
				AgentID TargetID = AgentID::Unknown;
				AgentID WhoID = AgentID::Unknown;
				const UEnum* myEnum = StaticEnum<AgentID>();
				if (myEnum)
				{
					int64 TargetValue = myEnum->GetValueByNameString(TargetStr);
					if (TargetValue != INDEX_NONE)
					{
						TargetID = static_cast<AgentID>(TargetValue);
					}
					int64 WhoValue = myEnum->GetValueByNameString(WhoStr);
					if (WhoValue != INDEX_NONE)
					{
						WhoID = static_cast<AgentID>(WhoValue);
					}
				}

				if (currentTicket.type == RequestType::Desire)
				{
					desiresRequested(currentTicket.agent, WhoID, TargetID, JsonObject);
				}
				else
				{
					intentionsRequested(currentTicket.agent, WhoID, TargetID, JsonObject);
				}
			}
		}
	}

	// Next
	tryNextRequest();
}

void UActor_Manager::desiresRequested(UBDI_Agent* agent, AgentID who, AgentID target, const TSharedPtr<FJsonObject>& JsonObject)
{
	FString DesireStr;
	if (!JsonObject->TryGetStringField(TEXT("desire-type"), DesireStr)) return;

	DesireType DesireTy = DesireType::None;
	const UEnum* myEnum = StaticEnum<DesireType>();
	if (myEnum)
	{
		int64 DesireValue = myEnum->GetValueByNameString(DesireStr);
		if (DesireValue != INDEX_NONE)
		{
			DesireTy = static_cast<DesireType>(DesireValue);
		}
	}


	// Parseo
	agent->addDesire(DesireTy, who, target);
}

void UActor_Manager::intentionsRequested(UBDI_Agent* agent, AgentID who, AgentID target, const TSharedPtr<FJsonObject>& JsonObject)
{
	FString IntentionStr;
	if (!JsonObject->TryGetStringField(TEXT("intention-type"), IntentionStr)) return;

	IntentionType IntentionTy = IntentionType::None;
	const UEnum* myEnum = StaticEnum<IntentionType>();
	if (myEnum)
	{
		int64 IntentionValue = myEnum->GetValueByNameString(IntentionStr);
		if (IntentionValue != INDEX_NONE)
		{
			IntentionTy = static_cast<IntentionType>(IntentionValue);
		}
	}


	// Parseo
	agent->addIntention(IntentionTy, who, target);
}

void UActor_Manager::dialogueRequested(const UBDI_Agent* agent, const FString& response)
{
	UWidgetComponent* widgetComp = agent->GetOwner()->FindComponentByClass<UWidgetComponent>();
	if (widgetComp && widgetComp->GetUserWidgetObject())
	{
		UUserWidget* widget = widgetComp->GetUserWidgetObject();
		if (widget->GetClass()->ImplementsInterface(UUI_Text::StaticClass()))
		{
			IUI_Text::Execute_updateText(widget, response);
		}
	}
}



