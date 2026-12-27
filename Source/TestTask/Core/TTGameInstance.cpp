// Fill out your copyright notice in the Description page of Project Settings.


#include "TTGameInstance.h"
#include "RawInput.h"
#include "RawInputFunctionLibrary.h"
#include "IInputDeviceModule.h"
#include "IInputDevice.h"
#include "GenericPlatform/GenericApplicationMessageHandler.h"

void UTTGameInstance::Init() 
{
	Super::Init();

	FCoreDelegates::OnControllerConnectionChange.AddUObject(this, &UTTGameInstance::ListenForControllerChange);

	auto* RawInput = static_cast<IRawInput*>(static_cast<FRawInputPlugin*>(&FRawInputPlugin::Get())->GetRawInputDevice().Get());

	if (RawInput != nullptr) 
	{
		RawInput->QueryConnectedDevices();
		OnControllerConnection();
	}
}

void UTTGameInstance::ListenForControllerChange(bool isConnected, int32 useless, int32 uselessIndex)
{
	auto* RawInput = static_cast<IRawInput*>(static_cast<FRawInputPlugin*>(&FRawInputPlugin::Get())->GetRawInputDevice().Get());

	RawInput->QueryConnectedDevices();

	OnControllerConnection();
}

void UTTGameInstance::DebugRegisterDevices()
{
    const TArray<FRegisteredDeviceInfo> Devices =
        URawInputFunctionLibrary::GetRegisteredDevices();

    UE_LOG(LogTemp, Warning, TEXT("=== RAW INPUT DEVICES: %d ==="), Devices.Num());

    for (int32 Index = 0; Index < Devices.Num(); ++Index)
    {
        const FRegisteredDeviceInfo& Device = Devices[Index];

        UE_LOG(LogTemp, Warning,
            TEXT("Device[%d]: Name='%s' Handle=%d VID=0x%04X PID=0x%04X"),
            Index,
            *Device.DeviceName,
            Device.Handle,
            Device.VendorID,
            Device.ProductID);
    }
}

