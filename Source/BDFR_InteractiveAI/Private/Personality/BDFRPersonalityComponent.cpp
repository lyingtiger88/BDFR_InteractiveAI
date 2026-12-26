#include "Personality/BDFRPersonalityComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

UBDFRPersonalityComponent::UBDFRPersonalityComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UBDFRPersonalityComponent::BeginPlay()
{
    Super::BeginPlay();
    if (Profile) RuntimeTraits = Profile->Traits;
}

void UBDFRPersonalityComponent::SetProfile(UBDFRPersonalityProfile* NewProfile, bool bCopyTraits)
{
    Profile = NewProfile;
    if (Profile && bCopyTraits) RuntimeTraits = Profile->Traits;
}

FBDFRPersonalityTraits UBDFRPersonalityComponent::GetEffectiveTraits() const
{
    FBDFRPersonalityTraits Result = RuntimeTraits;
    for (const FBDFRActiveModifier& M : ActiveModifiers)
    {
        Result.Aggression = FMath::Clamp(Result.Aggression + M.Traits.Aggression, 0.f, 1.f);
        Result.Sociability = FMath::Clamp(Result.Sociability + M.Traits.Sociability, 0.f, 1.f);
        Result.Shyness = FMath::Clamp(Result.Shyness + M.Traits.Shyness, 0.f, 1.f);
        Result.Confidence = FMath::Clamp(Result.Confidence + M.Traits.Confidence, 0.f, 1.f);
        Result.Suspicion = FMath::Clamp(Result.Suspicion + M.Traits.Suspicion, 0.f, 1.f);
        Result.Patience = FMath::Clamp(Result.Patience + M.Traits.Patience, 0.f, 1.f);
        Result.Curiosity = FMath::Clamp(Result.Curiosity + M.Traits.Curiosity, 0.f, 1.f);
    }
    return Result;
}

void UBDFRPersonalityComponent::ApplyTemporaryModifier(FName ModifierId, const FBDFRPersonalityModifier& Modifier, float DurationSeconds)
{
    if (ModifierId.IsNone() || DurationSeconds <= 0.f || !GetWorld()) return;
    ActiveModifiers.RemoveAll([&](const FBDFRActiveModifier& M){ return M.Id == ModifierId; });
    FBDFRActiveModifier& M = ActiveModifiers.AddDefaulted_GetRef();
    M.Id = ModifierId;
    M.Traits = Modifier;
    M.ExpiresAt = GetWorld()->GetTimeSeconds() + DurationSeconds;
    GetWorld()->GetTimerManager().SetTimer(ModifierTimer, this, &UBDFRPersonalityComponent::PruneModifiers, 0.5f, true);
}

void UBDFRPersonalityComponent::PruneModifiers()
{
    if (!GetWorld()) return;
    const float Now = GetWorld()->GetTimeSeconds();
    ActiveModifiers.RemoveAll([Now](const FBDFRActiveModifier& M){ return M.ExpiresAt <= Now; });
    if (ActiveModifiers.IsEmpty()) GetWorld()->GetTimerManager().ClearTimer(ModifierTimer);
}
