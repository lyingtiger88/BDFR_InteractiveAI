#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BDFRPersonalityTypes.generated.h"

USTRUCT(BlueprintType)
struct BDFR_INTERACTIVEAI_API FBDFRPersonalityTraits
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality", meta=(ClampMin="0", ClampMax="1")) float Aggression = 0.25f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality", meta=(ClampMin="0", ClampMax="1")) float Sociability = 0.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality", meta=(ClampMin="0", ClampMax="1")) float Shyness = 0.25f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality", meta=(ClampMin="0", ClampMax="1")) float Confidence = 0.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality", meta=(ClampMin="0", ClampMax="1")) float Suspicion = 0.25f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality", meta=(ClampMin="0", ClampMax="1")) float Patience = 0.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality", meta=(ClampMin="0", ClampMax="1")) float Curiosity = 0.5f;
};

USTRUCT(BlueprintType)
struct BDFR_INTERACTIVEAI_API FBDFRPersonalityModifier
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality") float Aggression = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality") float Sociability = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality") float Shyness = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality") float Confidence = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality") float Suspicion = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality") float Patience = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality") float Curiosity = 0.f;
};

UCLASS(BlueprintType)
class BDFR_INTERACTIVEAI_API UBDFRPersonalityProfile : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Personality") FName ProfileId;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Personality") FText DisplayName;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Personality") FBDFRPersonalityTraits Traits;
};
