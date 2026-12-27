# BDFR Interactive AI - User Guide

Target engine: Unreal Engine 5.8.

## 1. Install the plugin

1. Copy the `BDFR_InteractiveAI` plugin folder into the host project's `Plugins` directory.
2. Regenerate project files if required by your C++ workflow.
3. Build the host project using the same Unreal Engine 5.8 installation.
4. Enable **BDFR Interactive AI** in the Unreal Plugins window and restart the editor.

Do not assume a successful GitHub commit means the plugin has compiled. Build it against the exact engine version before production use.

## 2. Add NPC components

For an NPC Blueprint or C++ character, add:
- `BDFRIdentityComponent`
- `BDFRPersonalityComponent`
- `BDFRSocialReactionComponent`

The components are independent of a specific Character class and do not require ALS.

## 3. Configure names and identity

1. Create a Primary Data Asset using `BDFRNameDatabase`.
2. Set `CultureId`, `GivenNames`, `FamilyNames`, and optional `Nicknames`.
3. Configure `bInheritFamilyNameFromParentA` for the project's naming convention.
4. Call `GenerateIdentity(Database)` when creating a new NPC.
5. For a child NPC, call `InitializeChildIdentity(Database, ParentA, ParentB)`.

Use `PersistentId` as the unique identity key. Display names are not guaranteed to be unique.

### Save and restore

Serialize `FBDFRIdentityRecord` in the game's SaveGame or persistence system. When an NPC Actor is recreated, restore the saved record with `SetIdentity`. The component does not automatically write files or preserve data after the host game discards it.

## 4. Configure personality

1. Create a Primary Data Asset based on `BDFRPersonalityProfile`.
2. Configure aggression, sociability, shyness, confidence, suspicion, patience, and curiosity.
3. Assign the asset to the NPC's `BDFRPersonalityComponent`.

Use `ApplyTemporaryModifier` for temporary states such as fear, anger, grief, or heightened alertness. Social reactions read the same effective personality traits.

## 5. Connect gaze awareness

The host game must determine whether the player's camera is actually looking at an NPC. This includes the game's own camera rules and, if required, a line-of-sight test.

Call `ReportGaze(Observer, bIsLookingAtNPC, Distance, DeltaSeconds)` on the NPC's social reaction component. A timer around 5-10 updates per second is a reasonable starting point; profile the target game and tune it.

The component evaluates continuous gaze duration, proximity, repeated gaze, and personality, then emits `OnSocialReaction`.

## 6. Connect unusual behavior

The host movement recognizer can report:
- `ReportRepeatedJump(Observer, CountInWindow)`
- `ReportUnusualMovement(Observer, AnomalyScore)`

The movement recognizer remains game-specific. It can detect zigzagging, repeated spinning, crouch spam, tailing, or personal-space violations and send a normalized anomaly score to BDFR.

## 7. Present reactions

Bind `OnSocialReaction` in the NPC Blueprint or C++ host adapter. Map the reaction enum to the host game's dialogue, facial animation, head look, gestures, locomotion, and navigation behavior.

BDFR emits decisions; it does not ship voice lines, animation montages, or an autonomous leave-area path planner in this foundation.

## 8. Open-world family and world data

A host game with a family tree or generational simulation should expose stable NPC IDs and parent/relationship/world-event data through a project adapter. A linear game can omit this integration entirely. BDFR does not read another game's private data structures automatically.

## 9. Important limitations in this foundation

- Human-readable name uniqueness is not globally enforced; use GUIDs.
- Identity persistence requires host SaveGame integration.
- Family-name inheritance is a simple configurable rule, not genetic simulation.
- Gaze observations are supplied by the host; there is no built-in player-camera detector.
- Social reaction delegates require host presentation logic for actual dialogue, animation, and movement.
- No Unreal Engine 5.8 build was run as part of the GitHub source update. Compile and test before merging or shipping.

## Related documentation

See [NPC Identity, Personality & Social Reactions](docs/NPC_IDENTITY_PERSONALITY_SOCIAL.md) and [Architecture](docs/ARCHITECTURE.md).
