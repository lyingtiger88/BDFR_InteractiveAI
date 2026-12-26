#include "Social/BDFRSocialReactionComponent.h"
#include "Personality/BDFRPersonalityComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"

UBDFRSocialReactionComponent::UBDFRSocialReactionComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UBDFRSocialReactionComponent::BeginPlay()
{
    Super::BeginPlay();
    Personality = GetOwner() ? GetOwner()->FindComponentByClass<UBDFRPersonalityComponent>() : nullptr;
}

void UBDFRSocialReactionComponent::ReportGaze(AActor* Observer, bool bIsLookingAtNPC, float Distance, float DeltaSeconds)
{
    if (!IsValid(Observer) || !GetWorld()) return;
    FBDFRGazeObservation& O = GazeByObserver.FindOrAdd(Observer);
    O.Observer = Observer;
    O.Distance = FMath::Max(0.f, Distance);

    if (!bIsLookingAtNPC)
    {
        if (O.bCurrentlyLooking && O.ContinuousDuration >= GazeStartThreshold) ++O.RepeatedGazeCount;
        O.bCurrentlyLooking = false;
        O.ContinuousDuration = 0.f;
        return;
    }

    O.bCurrentlyLooking = true;
    O.ContinuousDuration += FMath::Max(0.f, DeltaSeconds);
    if (O.ContinuousDuration < GazeStartThreshold) return;

    const FBDFRPersonalityTraits Traits = Personality ? Personality->GetEffectiveTraits() : FBDFRPersonalityTraits();
    const float DurationFactor = FMath::Clamp(O.ContinuousDuration / FMath::Max(0.1f, StaringThreshold), 0.f, 1.5f);
    const float ProximityFactor = O.Distance <= CloseDistance ? 1.0f : 0.0f;
    const float RepetitionFactor = FMath::Clamp(O.RepeatedGazeCount * 0.15f, 0.f, 0.6f);
    const float Discomfort = FMath::Clamp((DurationFactor * 0.55f) + (ProximityFactor * 0.2f) +
        (RepetitionFactor * 0.25f) + (Traits.Suspicion * 0.25f) + (Traits.Shyness * 0.2f) -
        (Traits.Patience * 0.2f) - (Traits.Confidence * 0.1f), 0.f, 1.f);

    if (O.ContinuousDuration < StaringThreshold)
    {
        if (O.ContinuousDuration >= GazeStartThreshold && Traits.Curiosity > 0.65f)
            EmitReaction(Observer, EBDFRSocialReaction::MutualGaze);
        return;
    }

    if (Discomfort >= 0.85f) EmitReaction(Observer, EBDFRSocialReaction::LeaveArea);
    else if (Discomfort >= 0.65f) EmitReaction(Observer, EBDFRSocialReaction::CreateDistance);
    else if (Discomfort >= 0.45f) EmitReaction(Observer, EBDFRSocialReaction::VerbalChallenge);
    else if (Discomfort >= 0.25f) EmitReaction(Observer, EBDFRSocialReaction::Uncomfortable);
    else if (Traits.Curiosity >= 0.55f) EmitReaction(Observer, EBDFRSocialReaction::Curious);
    else EmitReaction(Observer, EBDFRSocialReaction::MutualGaze);
}

void UBDFRSocialReactionComponent::ReportRepeatedJump(AActor* Observer, int32 CountInWindow)
{
    if (!IsValid(Observer)) return;
    const FBDFRPersonalityTraits Traits = Personality ? Personality->GetEffectiveTraits() : FBDFRPersonalityTraits();
    if (CountInWindow >= 4 && Traits.Curiosity > 0.6f) EmitReaction(Observer, EBDFRSocialReaction::Curious);
    else if (CountInWindow >= 6 && Traits.Suspicion > 0.5f) EmitReaction(Observer, EBDFRSocialReaction::Suspicious);
}

void UBDFRSocialReactionComponent::ReportUnusualMovement(AActor* Observer, float AnomalyScore)
{
    if (!IsValid(Observer)) return;
    const FBDFRPersonalityTraits Traits = Personality ? Personality->GetEffectiveTraits() : FBDFRPersonalityTraits();
    const float Adjusted = FMath::Clamp(AnomalyScore * (0.5f + Traits.Suspicion), 0.f, 1.f);
    if (Adjusted >= 0.8f) EmitReaction(Observer, EBDFRSocialReaction::Suspicious);
    else if (Adjusted >= 0.5f) EmitReaction(Observer, EBDFRSocialReaction::Curious);
}

void UBDFRSocialReactionComponent::EmitReaction(AActor* Observer, EBDFRSocialReaction Reaction)
{
    if (!GetWorld() || Reaction == EBDFRSocialReaction::None) return;
    const TWeakObjectPtr<AActor> Key(Observer);
    const float Now = GetWorld()->GetTimeSeconds();
    if (const float* Last = LastReactionTime.Find(Key))
        if (Now - *Last < ReactionCooldown) return;
    LastReactionTime.Add(Key, Now);
    OnSocialReaction.Broadcast(Reaction, Observer);
}
