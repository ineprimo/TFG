// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI/Desires/BDI_Desire.h"

UBDI_Desire::UBDI_Desire()
{
}

UBDI_Desire::~UBDI_Desire()
{
}

bool UBDI_Desire::isEqual(DesireType_WIP d)
{
    return d == desire.type;
}
