# Architecture

## Boundary

BDFR Interactive AI owns reusable AI decision-making and behavior. It must not own a host project's locomotion implementation, weapon implementation, mission rules, dialogue content, or character-specific animation graph.

```text
Host Game
├── Character / Pawn and camera
├── Locomotion / animation / audio / dialogue
├── Mission and world simulation
├── Persistence and save-game policy
└── BDFR adapters
        |
        v
BDFR Interactive AI
├── Perception and Awareness
├── Tactical Behavior
├── Health / Distress / Acoustics
├── Tracking / Canine AI
├── Identity
├── Personality
├── Social Reactions
└── Generic Interfaces and Delegates
```

## ALS integration rule

BDFR must never include ALS headers or link against the ALS module. A host project implements `IBDFRLocomotionInterface` and translates generic BDFR requests into its own locomotion operations.

## Identity and persistence boundary

`UBDFRIdentityComponent` owns the in-memory identity record and a persistent GUID. The host game's SaveGame or persistence layer is responsible for saving and restoring `FBDFRIdentityRecord`. Actor lifetime and NPC identity must remain separate: destroying and respawning an Actor must not create a new identity when a saved record exists.

The name database is data-driven. It supplies culturally appropriate name pools and a configurable family-name inheritance rule. The GUID, not the display name, is the unique key.

## Shared personality

`UBDFRPersonalityComponent` is the shared source of personality traits. Systems such as social reactions query the same effective trait set. They must not create their own parallel personality models. Temporary modifiers can represent short-lived emotional or situational changes without replacing the base profile.

## Social reactions

`UBDFRSocialReactionComponent` converts host-supplied observations into reaction decisions and broadcasts `OnSocialReaction`. It currently supports gaze duration, proximity, repeated gaze, repeated jumping, and externally computed movement anomaly scores.

The host game supplies camera/line-of-sight results and movement-recognition events. BDFR does not assume how the player camera, input, locomotion, dialogue, or animation is implemented. The host presents the resulting reaction through its own systems.

## Open-world integration

Family trees, marriage, inheritance, relationship graphs, world events, and generational simulation belong to the host world's data model. BDFR consumes them through explicit adapters and stable identity IDs. A linear game can use the same plugin without enabling a world simulation.

## Current state model

```text
Idle -> Patrol -> Observe -> Suspicious -> Investigate -> Search -> Alerted
                                                        |           |
                                                        v           v
                                                     TakeCover     Combat
```

The state enum is shared vocabulary; Behavior Trees, components, and host project code drive actual transitions.

## Next implementation blocks

1. Blackboard synchronization and Behavior Tree tasks/services.
2. Patrol routes and investigation/search.
3. Cover queries and reservation.
4. Squad knowledge.
5. Relationship/world-event adapters and richer social behavior.
6. Automated Unreal Engine 5.8 compile and functional test coverage.
