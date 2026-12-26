# BDFR Interactive AI

<p align="center">
  <a href="README.md">English</a> •
  <a href="README.fa.md">فارسی</a> •
  <a href="README.ar.md">العربية</a> •
  <a href="README.ru.md">Русский</a>
</p>

Reusable, project-independent tactical and interactive AI framework for Unreal Engine 5.8.

## What it provides

BDFR is a C++ runtime plugin with Blueprint extension points for reusable NPC and enemy behavior. Its current foundation includes:

- AI perception: sight, hearing, and damage.
- Continuous awareness, suspicion, last-known-location memory, and threat confirmation.
- Health, injury, bleeding, distress calls, and nearby-AI stress response.
- Ally assessment and assistance requests.
- Gunshot/explosion acoustic events and temporary hearing impairment.
- Optional surrender, restraint, hostage, and interrogation models.
- Difficulty profiles, including hidden SAS persistent-hunt behavior.
- Indirect visual perception through shadows and reflective surfaces.
- Human footprint tracking and canine scent tracking/attention hooks.
- Generic locomotion, combat, interaction, assistance, and presentation interfaces.
- NPC identity and name data assets, shared personality profiles, and foundational social-reaction decisions.

## New: NPC identity, personality, and social reactions

The `feature/social-identity-world-integration` branch adds the first C++ foundation for:

- Persistent NPC identity records with GUIDs, names, nicknames, titles, culture IDs, parent IDs, and revision tracking.
- Culture-specific name databases and configurable family-name inheritance.
- Reusable personality profile assets with aggression, sociability, shyness, confidence, suspicion, patience, and curiosity traits.
- Temporary personality modifiers for emotional or situational changes.
- Contextual social reaction events based on gaze duration, distance, repeated staring, repeated jumping, and game-supplied movement anomaly scores.
- Blueprint events for the host game to present reactions through dialogue, animation, and locomotion.

This is a foundation, not a complete generational-life simulator or dialogue/animation package. See [NPC Identity, Personality & Social Reactions](docs/NPC_IDENTITY_PERSONALITY_SOCIAL.md).

## Design principles

- **No direct ALS dependency.** ALS, Motion Matching, Lyra, or custom locomotion connect through interfaces/adapters.
- **Project-independent core.** Game-specific weapons, missions, animation graphs, and character logic stay in the host project.
- **Component-driven behavior.** Systems are independently composable.
- **Data-driven tuning.** Use Data Assets, settings, and Gameplay Tags instead of project-specific assumptions.
- **Blueprint-friendly C++.** Runtime decisions are exposed through Blueprint-callable functions and delegates.
- **World integration through adapters.** Open-world family, relationship, heredity, and world-event data must be supplied by the host game through explicit adapters; BDFR does not assume a particular game-world schema.

## Repository guide

- [Quick Start User Guide](USER_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [NPC Identity, Personality & Social Reactions](docs/NPC_IDENTITY_PERSONALITY_SOCIAL.md)
- [Project IGI integration](docs/PROJECT_IGI_INTEGRATION.md)
- [Health, distress, and social stress](docs/HEALTH_DISTRESS_SOCIAL.md)
- [Acoustic hearing](docs/ACOUSTIC_HEARING.md)
- [Captivity and interrogation](docs/CAPTIVITY_INTERROGATION.md)
- [Difficulty system](docs/DIFFICULTY_SYSTEM.md)
- [Indirect visual perception](docs/INDIRECT_VISUAL_PERCEPTION.md)
- [Footprint and canine tracking](docs/TRACKING_CANINE_AI.md)
- [Canine attention animation](docs/CANINE_ATTENTION_ANIMATION.md)

## Unreal Engine compatibility

Target: **Unreal Engine 5.8**. The plugin is not yet declared production-ready. Build and test it against the exact engine installation used by the host project before shipping.

## Status

Version: **0.1.0 / foundation**.

The identity/personality/social-reaction work is currently on the feature branch above. It has been committed to that branch but has not yet been merged into `main`. No Unreal Engine 5.8 build has been run in this GitHub-only editing session.

## License

No license has been selected yet. All rights remain with the repository owner unless a license is added.
