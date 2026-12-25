# Quest Chro rewards

Awards Chro for completed quests. The wallet stores the paid-quest bit and balance atomically to prevent duplicate payouts after checkpoint recovery.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Implementation

Native code computes the synchronous reward policy inside the engine wallet/checkpoint transaction. It receives quest_completed and calls the public Chro command; paid bits, rollback and character-save access remain in the host.
