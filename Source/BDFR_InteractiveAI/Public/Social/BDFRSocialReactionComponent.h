#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Social/BDFRSocialReactionTypes.h"
#include "BDFRSocialReactionComponent.generated.h"

class UBDFRPersonalityComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBDFROnSocialReaction, EBDFRSocialReaction, Reaction, AActor*, Observer);

UCLASS(ClassGroup=(BDFR), meta=(BlueprintSpawnableComponent))
class BDFR_INTERACTIVEAI_API UBDFRSocialReactionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UBDFRSocialReactionComponent();

    UPROPERTY(BlueprintAssignable, Category="BDFR|Social")
    FBDFROnSocialReaction OnSocialReaction;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Social|Gaze", meta=(ClampMin="0.1"))
    float GazeStartThreshold = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Social|Gaze", meta=(ClampMin="0.1"))
    float StaringThreshold = 3.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Social|Gaze", meta=(ClampMin="0.1"))
    float CloseDistance = 250.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="BDFR|Social")
    float ReactionCooldown = 5.0f;

    UFUNCTION(BlueprintCallable, Category="BDFR|Social|Gaze")
    void ReportGaze(AActor* Observer, bool bIsLookingAtNPC, float Distance, float DeltaSeconds);

    UFUNCTION(BlueprintCallable, Category="BDFR|Social")
    void ReportRepeatedJump(AActor* Observer, int32 CountInWindow);

    UFUNCTION(BlueprintCallable, Category="BDFR|Social")
    void ReportUnusualMovement(AActor* Observer, float AnomalyScore);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UBDFRPersonalityComponent> Personality;

    TMap<TWeakObjectPtr<AActor>, FBDFRGazeObservation> GazeByObserver;
    TMap<TWeakObjectPtr<AActor>, float> LastReactionTime;

    void EmitReaction(AActor* Observer, EBDFRSocialReaction Reaction);
};
