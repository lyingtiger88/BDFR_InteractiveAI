#pragma once

#include "CoreMinimal.h"
#include "BDFRSocialReactionTypes.generated.h"

UENUM(BlueprintType)
enum class EBDFRSocialReaction : uint8
{
    None,
    MutualGaze,
    Curious,
    Uncomfortable,
    VerbalChallenge,
    Suspicious,
    CreateDistance,
    LeaveArea
};

USTRUCT(BlueprintType)
struct BDFR_INTERACTIVEAI_API FBDFRGazeObservation
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, Category="BDFR|Social")
    TObjectPtr<AActor> Observer = nullptr;

    UPROPERTY(BlueprintReadWrite, Category="BDFR|Social")
    float Distance = 0.f;

    UPROPERTY(BlueprintReadWrite, Category="BDFR|Social")
    float ContinuousDuration = 0.f;

    UPROPERTY(BlueprintReadWrite, Category="BDFR|Social")
    int32 RepeatedGazeCount = 0;

    UPROPERTY(BlueprintReadWrite, Category="BDFR|Social")
    bool bCurrentlyLooking = false;
};
