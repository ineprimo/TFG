// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI/BDI_Event.h"

BDI_Event::BDI_Event()
{
}

BDI_Event::~BDI_Event()
{
}

FBDI_UpdateEvent::FBDI_UpdateEvent(AgentID w, AgentID t, BeliefType ty) : who(w), target(t), beliefTypesToUpdate(ty)
{
}

FBDI_UpdateEvent::FBDI_UpdateEvent() : who(AgentID::No_one), target(AgentID::No_one), beliefTypesToUpdate(BeliefType::None)
{
}
