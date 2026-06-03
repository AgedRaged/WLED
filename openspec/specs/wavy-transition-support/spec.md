# Wavy Transition Support

## Purpose

Define the timing behavior for stair step transitions, including immediate first step fading and overlapping wavy transitions when pause time is shorter than fade time.

## Requirements

### Requirement: First segment fades immediately on trigger
When a trigger fires and the state machine enters `ST_UPWARDS` or `ST_DOWNWARDS`, the first segment SHALL begin fading immediately without waiting for `PauseBetweenTwoStepsMS`. The pause delay SHALL only apply between subsequent steps.

#### Scenario: Upwards trigger starts immediately
- **WHEN** a top trigger fires and the state machine enters `ST_UPWARDS`
- **THEN** the first segment (step 0) SHALL begin its fade to `_fullOnLevel` immediately, without waiting `_pauseBetweenTwoStepsMS`
- **AND** the second and subsequent steps SHALL wait `_pauseBetweenTwoStepsMS` before starting their fades

#### Scenario: Downwards trigger starts immediately
- **WHEN** a bottom trigger fires and the state machine enters `ST_DOWNWARDS`
- **THEN** the first segment (last step) SHALL begin its fade to `_fullOnLevel` immediately, without waiting `_pauseBetweenTwoStepsMS`
- **AND** the second and subsequent steps SHALL wait `_pauseBetweenTwoStepsMS` before starting their fades

### Requirement: Allow overlapping wavy transitions
The system SHALL permit `PauseBetweenTwoStepsMS` to be set to any value independent of `FadeUpTime`. When `PauseBetweenTwoStepsMS < FadeUpTime`, the fades of consecutive steps SHALL overlap, creating a wavy transition effect where a new step begins fading before the previous step has reached full brightness.

#### Scenario: Wavy transition with overlapping fades
- **WHEN** `PauseBetweenTwoStepsMS` is set to 100 and `FadeUpTime` is set to 500
- **THEN** each step SHALL start its fade 100ms after the previous step
- **AND** the fade duration for each step SHALL be 500ms, resulting in overlapping fade curves
