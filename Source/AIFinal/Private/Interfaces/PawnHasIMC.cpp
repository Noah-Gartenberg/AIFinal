// Fill out your copyright notice in the Description page of Project Settings.


#include "AIFinal/Public/Interfaces/PawnHasIMC.h"

#include "AIFinal.h"
#include "InputMappingContext.h"


bool IPawnHasIMC::ErrorCheck(UInputMappingContext* Context)
{
	return Context == nullptr || !Context->IsValidLowLevelFast();
}

bool IPawnHasIMC::ErrorCheck(int Priority)
{
	return Priority < 0;
}

