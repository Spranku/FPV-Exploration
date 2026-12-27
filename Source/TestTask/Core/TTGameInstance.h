// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "TTGameInstance.generated.h"


/**
 * 
 */
UCLASS()
class TESTTASK_API UTTGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

	virtual void Init() override;

	UFUNCTION()
	void ListenForControllerChange(bool isConnected, int32 useless, int32 uselessIndex);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "Controller Events") 
	void OnControllerConnection();

	UFUNCTION(BlueprintCallable)
	void DebugRegisterDevices();
};
