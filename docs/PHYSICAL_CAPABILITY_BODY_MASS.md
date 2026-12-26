# Physical Capability & Body Mass

This document defines a project-independent physical capability model for NPCs. It is a design contract for the next implementation block, not a claim that runtime C++ behavior is already implemented.

## Goals

NPC movement and physical interactions should reflect body build, conditioning, strength, endurance, agility, mobility, and current physical state. Body mass is one input, never a stand-alone verdict about capability.

A heavy, well-conditioned athlete may sprint, climb, jump, and recover far better than a lighter but unfit NPC. A heavier NPC with low conditioning may accelerate slowly, tire sooner, turn less sharply, and struggle with high or narrow obstacles.

## Capability profile

Use a data-driven profile, preferably a Primary Data Asset, with tunable normalized attributes:

- **Body mass / build:** mass class or mass in kilograms, body composition, and body dimensions where needed for clearance.
- **Strength:** upper-body, lower-body, and core strength; grip and pulling capacity.
- **Conditioning:** aerobic endurance, anaerobic capacity, and recovery rate.
- **Agility:** acceleration, deceleration, lateral movement, balance, and change-of-direction ability.
- **Mobility:** joint/range-of-motion limits and movement restrictions.
- **Skill:** trained ability for vaulting, climbing, jumping, crawling, and landing.

Avoid using BMI as a gameplay capability score. It does not describe strength, fitness, body composition, or skill.

## Movement consequences

The capability evaluator should provide modifiers or capability scores to the host locomotion adapter for:

- Walking and sprint speed, acceleration, braking, and stamina drain.
- Turning rate, lateral dodging, balance, and recovery after a stumble.
- Jump height/distance and landing stability.
- Vaulting, climbing, crawling, squeezing through gaps, and stepping over obstacles.
- Carrying, pushing, pulling, dragging, and lifting.
- Fatigue accumulation, heat/stress response if enabled, and recovery time.

Obstacle traversal must evaluate both obstacle geometry and the NPC's dimensions, strength, mobility, skill, and current fatigue. A narrow gap can be physically impassable regardless of strength; a high ledge may be reachable with sufficient strength and skill even for a heavy NPC.

## Runtime evaluation

1. The host game provides movement mode, available traversal action, obstacle dimensions, and locomotion capabilities through an adapter.
2. BDFR evaluates the NPC's profile plus temporary state (fatigue, injury, carried load, panic, slippery surface, etc.).
3. BDFR returns a capability result such as Allowed, AllowedWithCost, Difficult, or Impossible, plus cost/risk modifiers.
4. The host locomotion system performs the movement and reports success, failure, or interruption.
5. BDFR updates fatigue, injury risk, and recovery based on the reported outcome.

The core must not directly control a specific animation graph or depend on ALS, Motion Matching, or a host project's movement component.

## Personality and social behavior

Personality may influence willingness and decision-making, not physical facts. Confidence may make an NPC attempt a difficult vault, fear may discourage it, and aggression may encourage pursuit despite fatigue. Personality must not magically increase actual strength or fit an NPC through a gap smaller than its body dimensions.

NPCs should assess others' physical capability when relevant: choosing whether to chase, assist, carry, challenge, or avoid a physically stronger opponent. This assessment should be based on visible cues and known observations, with uncertainty rather than omniscient knowledge.

## Performance and tuning

- Evaluate only relevant traversal candidates; do not run expensive obstacle analysis for every NPC every frame.
- Cache stable profile values and update dynamic fatigue/load state at controlled intervals.
- Expose curves and thresholds to designers; avoid hard-coded assumptions that one body type always behaves the same.
- Provide Blueprint-readable capability queries and delegates for host-game integration.

## Implementation status

This is the agreed feature specification. Runtime C++ components, locomotion adapters, editor assets, and automated Unreal Engine 5.8 tests still need implementation and verification.
