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

UENUM(BlueprintType)
enum class DesireType : uint8 {
	None,
	Kill,
	Kiss
};

UENUM(BlueprintType)
enum class IntentionType : uint8 {
	None,
	Kiss,
	Kill
};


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


