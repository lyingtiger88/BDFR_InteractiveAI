#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Personality/BDFRPersonalityTypes.h"
#include "TimerManager.h"
#include "BDFRPersonalityComponent.generated.h"

UCLASS(ClassGroup=(BDFR), meta=(BlueprintSpawnableComponent))
class BDFR_INTERACTIVEAI_API UBDFRPersonalityComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UBDFRPersonalityComponent();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="BDFR|Personality")
    TObjectPtr<UBDFRPersonalityProfile> Profile;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Personality")
    FBDFRPersonalityTraits RuntimeTraits;

    UFUNCTION(BlueprintCallable, Category="BDFR|Personality")
    void SetProfile(UBDFRPersonalityProfile* NewProfile, bool bCopyTraits = true);

    UFUNCTION(BlueprintPure, Category="BDFR|Personality")
    FBDFRPersonalityTraits GetEffectiveTraits() const;

    UFUNCTION(BlueprintCallable, Category="BDFR|Personality")
    void ApplyTemporaryModifier(FName ModifierId, const FBDFRPersonalityModifier& Modifier, float DurationSeconds);

protected:
    virtual void BeginPlay() override;

private:
    struct FBDFRActiveModifier
    {
        FName Id;
        FBDFRPersonalityModifier Traits;
        float ExpiresAt = 0.0f;
    };
    TArray<FBDFRActiveModifier> ActiveModifiers;
    FTimerHandle ModifierTimer;
    void PruneModifiers();
};
