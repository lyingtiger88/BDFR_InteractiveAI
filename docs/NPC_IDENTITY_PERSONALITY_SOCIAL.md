# NPC Identity, Personality & Social Reactions

This document describes the first C++ foundation for persistent NPC identity, reusable personality profiles, and context-aware social reactions.

## Components

- `UBDFRIdentityComponent`: stores a persistent GUID and identity record independently of the Actor lifetime. Save/load systems should serialize `FBDFRIdentityRecord` through a SaveGame object or the project's persistence layer.
- `UBDFRNameDatabase`: culture-specific first names, family names, nicknames, and a configurable family-name inheritance rule.
- `UBDFRPersonalityComponent`: owns the shared personality profile and runtime trait modifiers. Social reactions consume this same component; they do not create a second personality system.
- `UBDFRSocialReactionComponent`: evaluates gaze duration, proximity, repeated gaze, repeated jumping, and externally supplied movement-anomaly scores. It broadcasts a reaction event for the game to present through animation, dialogue, locomotion, or other project-specific systems.

## Setup

1. Add `BDFRIdentityComponent`, `BDFRPersonalityComponent`, and `BDFRSocialReactionComponent` to an NPC Blueprint or C++ character.
2. Create a `BDFRNameDatabase` Primary Data Asset and populate its culture and name arrays.
3. Call `GenerateIdentity` during NPC creation. For a child NPC, call `InitializeChildIdentity` with both parent identity records.
4. Create `BDFRPersonalityProfile` assets and assign them to the personality component.
5. Bind `OnSocialReaction` in Blueprint or C++ to the game's presentation layer.

## Gaze input contract

The plugin deliberately does not assume how a game determines the player's view target. The owning game should evaluate its camera, line of sight, and target selection, then call:

`ReportGaze(Observer, bIsLookingAtNPC, Distance, DeltaSeconds)`

Call it on a low-frequency timer (for example, 5-10 times per second), not every frame. A false gaze report resets the continuous stare timer. Repeated gaze and cooldown prevent repeated reactions from firing continuously.

The component evaluates duration, distance, repeated gaze, and personality traits. It emits one of: mutual gaze, curiosity, discomfort, verbal challenge, suspicion, creating distance, or leaving the area.

## Unusual behavior input contract

The game-specific movement recognizer reports events through `ReportRepeatedJump` and `ReportUnusualMovement`. This keeps locomotion and movement sampling outside the plugin while BDFR owns the reaction decision. A project can extend this with zigzagging, circling, crouch spam, tailing, and personal-space violations.

## Personality traits

The shared trait profile currently exposes aggression, sociability, shyness, confidence, suspicion, patience, and curiosity. Runtime modifiers can model temporary emotional changes without replacing the base profile.

## Family and heredity boundary

The identity component records parent GUIDs and supports a configurable family-name inheritance rule. It does not invent biological genetics or assume every game has a family simulation. Games with their own family/lineage rules should supply the parent records and decide the inheritance policy through their adapter or project data.

## Important integration limits

- The identity GUID is stable only if the game persists and restores the identity record. A component alone cannot guarantee persistence after an Actor is destroyed or a save is unloaded.
- Name generation uses the configured data asset. It does not guarantee global uniqueness of human-readable names; use `PersistentId` as the unique key.
- Social reactions are decisions/events, not finished animations or voiced dialogue. The game adapter presents them using the project's animation, audio, and locomotion systems.
- Gaze detection is supplied by the game. BDFR does not guess whether a player is looking at an NPC.

## Current implementation status

This is a foundational implementation. It is not yet a full generational simulation, relationship graph, dialogue system, autonomous movement controller, or automatic multi-agent anomaly recognizer. Those systems can be layered on through adapters and additional components.
