// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <string>
#include <vector>
#include "BDI_Definitions.generated.h"

class UBDI_Agent;

template<typename T>
static std::string enum_to_string(const T& a)
{
	if (const UEnum* AgentEnum = StaticEnum<T>())
	{
		FString AgentName = AgentEnum->GetNameStringByValue(static_cast<int64>(a));

		return std::string(TCHAR_TO_UTF8(*AgentName));
	}

	return "Invalid";
}

UENUM(BlueprintType)
enum class RequestType : uint8 {
	None,
	Desire,
	Intention,
	Dialogue
};

USTRUCT()
struct FTicket
{
	GENERATED_BODY()
	
	UPROPERTY()
	UBDI_Agent* agent;
	RequestType type;
	FString payloadText;

	FTicket() : agent(nullptr), type(RequestType::None), payloadText(TEXT("")) {}
	FTicket(UBDI_Agent* a, RequestType t) : agent(a), type(t), payloadText(TEXT("")) {}
	FTicket(UBDI_Agent* a, RequestType t, const FString& payload) : agent(a), type(t), payloadText(payload) {}

	bool operator<(const FTicket& Other) const
	{
		return this->type < Other.type;
	}
};

UENUM(BlueprintType)
enum class AgentID : uint8 {
	No_one,
	Me,
	Unknown,
	RuPaul,
	JYP,
	Jiafei,
	BelenEsteban
};

UENUM(BlueprintType)
enum class BeliefType: uint8 {
	None,
	Has,
	Hate,
	Love,
	See,
	Dead,
	Kissed,
	Killed,
	Is,
	Eats,
	Flies,
	Knows,
	Hurts,
	TalksTo,
	Hides,
	RunsAway,
	IsChilling,
	IsDanching
};

static std::string build_belief_name()
{
	return "invalid";
}

static std::string build_belief_name(BeliefType type, AgentID agent, const std::string& object)
{
	return enum_to_string<AgentID>(agent) + "_" + enum_to_string<BeliefType>(type) + "_" + object;
}

static std::string build_belief_name(BeliefType type, AgentID agent, AgentID targetAgent)
{
	return enum_to_string<AgentID>(agent) + "_" + enum_to_string<BeliefType>(type) + "_" + enum_to_string<AgentID>(targetAgent);
}

UENUM(BlueprintType)
enum class DesireType : uint8 {
	None,
	Kill,
	Kiss,
	Dance,
	Drink,
	Chill,
	ShowOff,
	Sing,
	AskOut,
	BeFriendsWith,
	TalkShitAbout,
	GoAway,
	Die
};

static std::string build_desire_name(DesireType type, AgentID who, AgentID target)
{
	return enum_to_string<AgentID>(who) + "_" + enum_to_string<DesireType>(type) + "_" + enum_to_string<AgentID>(target);
}

UENUM(BlueprintType)
enum class IntentionType : uint8 {
	None,
	Kiss,
	Kill,
	Dance,
	Chill,
	Deathdrop,
	Eat,
	Fight,
	KillItOnTheDanceFloor,
	Shoot,
	SpecialAtack,
	Talk,
	Die,
	Debug
};

static std::string build_intention_name(IntentionType type, AgentID who, AgentID target)
{
	return enum_to_string<AgentID>(who) + "_" + enum_to_string<IntentionType>(type) + "_" + enum_to_string<AgentID>(target);
}

struct ids {
	std::vector<std::string> beliefs_id = {
	"RuPaul has a gun",
	"JYP kissed RuPaul",
	"JYP loves RuPaul",
	"RuPaul hates JYP",
	"RuPaul killed JYP"
	};

	std::vector<std::string> desires_id = {
	"JYP wants to kiss RuPaul",
	"RuPaul wants to kill JYP"
	};

	std::vector<std::string> intentions_id = {
	"JYP kisses RuPaul",
	"RuPaul kills JYP"
	};

};


