// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <string>
#include <vector>
#include "BDI_Definitions.generated.h"
/**
 * 
 */

UENUM(BlueprintType)
enum class AgentID : uint8 {
	No_one,
	Me,
	Unknown,
	RuPaul,
	JYP
};

static std::string enum_to_agent(const AgentID& a) {
	switch (a) {
	case AgentID::No_one: return "No_one";
	case AgentID::Me: return "Me";
	case AgentID::Unknown: return "Unkown";
	case AgentID::RuPaul: return "RuPaul";
	case AgentID::JYP: return "JYP";
	}
	return "No_one";
};

UENUM(BlueprintType)
enum class BeliefType: uint8 {
	None,
	Has,
	Hate,
	Love,
	See,
	Dead,
	Kissed
};

static std::string enum_to_belief(const BeliefType& a) {
	switch (a) {
	case BeliefType::None: return "None";
	case BeliefType::Has: return "Has";
	case BeliefType::Hate: return "Hate";
	case BeliefType::Love: return "Love";
	case BeliefType::See: return "See";
	case BeliefType::Dead: return "Dead";
	case BeliefType::Kissed: return "Kissed";
	}
	return "None";
};

static std::string build_belief_name()
{
	return "invalid";
}

static std::string build_belief_name(BeliefType type, AgentID agent, const std::string& object)
{
	return enum_to_agent(agent) + "_" + enum_to_belief(type) + "_" + object;
}

static std::string build_belief_name(BeliefType type, AgentID agent, AgentID targetAgent)
{
	return enum_to_agent(agent) + "_" + enum_to_belief(type) + "_" + enum_to_agent(targetAgent);
}

UENUM(BlueprintType)
enum class DesireType : uint8 {
	None,
	Kill,
	Kiss
};
static std::string enum_to_desire(const DesireType& a) {
	switch (a) {
	case DesireType::None: return "None";
	case DesireType::Kiss: return "Kiss";
	case DesireType::Kill: return "Kill";
	}
	return "None";
};


UENUM(BlueprintType)
enum class IntentionType : uint8 {
	None,
	Kiss,
	Kill,
	Dance
};

static std::string enum_to_intention(const IntentionType& a) {
	switch (a) {
	case IntentionType::None: return "None";
	case IntentionType::Kiss: return "Kiss";
	case IntentionType::Kill: return "Kill";
	case IntentionType::Dance: return "Dance";
	}
	return "None";
};

static std::string build_intention_name(IntentionType type, AgentID who, AgentID target)
{
	return enum_to_agent(who) + "_" + enum_to_intention(type) + "_" + enum_to_agent(target);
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



// ------- no creo que haga falta esto
UCLASS(BlueprintType, Blueprintable)
class TFG2_API UBDI_Definitions : public UClass
{
	GENERATED_BODY()
public:
	UBDI_Definitions();
	~UBDI_Definitions();


};


