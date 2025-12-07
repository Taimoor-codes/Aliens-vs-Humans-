# Humans vs Aliens - Turn-Based Combat Game

A minimal, console-based, object-oriented C++ game implementing turn-based combat between humans and aliens.

## Important Restrictions

**MANDATORY RESTRICTIONS:**
- ❌ NO vectors
- ❌ NO lists
- ❌ NO maps
- ❌ NO queues
- ❌ NO stacks
- ❌ NO sets
- ❌ NO STL containers of any kind

**Allowed:**
- ✔ Fixed-size static arrays
- ✔ Pointers and references
- ✔ Simple structs/classes
- ✔ Basic types
- ✔ Standard headers: `<string>`, `<iostream>`, `<fstream>`, `<cstdlib>`, `<ctime>`, `<cmath>`

## Compilation

```bash
g++ -std=c++17 -O2 *.cpp -o game
```

Or on Windows:
```bash
g++ -std=c++17 -O2 *.cpp -o game.exe
```

## Running the Game

```bash
./game [--auto] [--seed N]
```

- `--auto`: Run in automatic mode (no user input required)
- `--seed N`: Set random seed to N for reproducible gameplay

## Input Files

All input files must be in the same directory as the executable:

### humans.txt
Format: `Name Type Health Stamina Shield WeaponID PowerID`
```
John Soldier 100 50 10 1 1
Jane Medic 80 40 5 2 2
```

### aliens.txt
Format: `Name Type Health AttackPower Aggression SpecialAbility`
```
Grunter Basic 60 15 5 CriticalStrike
Boss Boss 200 30 10 PoisonSpit
```

### weapons.txt
Format: `ID Name Type BaseDamage Ammo Range SpecialEffect`
```
1 Rifle Assault 25 30 100 Burn
2 Pistol Handgun 15 20 50 Shock
```

### superpowers.txt
Format: `ID Name Effect MinAmount MaxAmount`
```
1 Heal RestoreHealth 20 40
2 ShieldBoost BoostShield 10 20
```

### environment.txt
Format: `AreaName Effect Value`
```
Forest Health+ 10
Desert Health- 15
Base Stamina+ 10
```

## Game Rules

### Turn Order
Each round follows this order:
- Human[0] → Alien[0] → Human[1] → Alien[1] → ...

Dead, unconscious, or permanently dead characters are skipped.

### Combat Mechanics

**Damage Formula:**
```
actualDamage = max(0, baseDamage - target.shield)
```

**Stamina:**
- Attack costs `ceil(BaseDamage/10)` stamina
- If stamina reaches 0, human becomes unconscious immediately
- Unconscious humans must be revived in the same round or become permanently dead

**Ammo:**
- Each weapon attack uses 1 ammo
- If ammo = 0, fallback to melee attack (5 damage, no effects)

**Shield:**
- Reduces incoming damage
- Not consumed unless special effect reduces it

### Special Abilities

**Alien Specials:**
- `CriticalStrike`: 25% chance, 1.5x damage, ignores shield
- `PoisonSpit`: DoT 5 HP/round for 3 rounds
- `NeuroShock`: -20 stamina, 20% chance to stun 1 round

**Weapon Effects:**
- `Burn`: DoT 5 HP × 2 rounds
- `Shock`: -10 shield, 20% stun chance
- `Stun`: Lose next action
- `Critical`: 25% chance ×1.5 damage
- `Heal`: Restores BaseDamage HP to wielder

**Superpowers:**
- Cooldown: 3 rounds
- Random effect range used when activated
- Types: `RestoreHealth`, `BoostShield`, `Fury`, `Shockwave`

### Environment Effects

Applied at the end of each round to all alive characters:
- `Health+`: Restore health
- `Health-`: Reduce health (never below 1 HP)
- `Stamina+`: Restore stamina (humans only)
- `Ammo+`: Restore ammo (humans only)
- `FallDamage`: Damage (never below 1 HP)

### Win Conditions (ALL must be true)
1. Boss Alien (Type = "Boss") is defeated
2. ArtifactsCollected == 3
3. At least one human alive
4. Extraction successful (after round >= 6)

### Lose Conditions (ANY)
- All humans permanently dead
- Logically impossible to complete objectives

### Artifacts
- 55% chance to gain 1 artifact after winning a round
- "Humans win the round" = any alien died this round AND at least one human is alive
- Need 3 artifacts to win

### Extraction Zone
- Becomes available after 6 full rounds
- Once available and all other win conditions met, humans can choose "Extract Now"
- Extraction completes instantly → humans win

## Sample Playthrough

```
=== HUMANS VS ALIENS ===
Loading game data...
Humans: 3, Aliens: 5
Weapons: 5, Powers: 3
Environments: 2

========== ROUND 1 ==========

=== John's Turn ===
Health: 100/100 | Stamina: 50/50 | Shield: 10
Target: Grunter (HP: 60)
Actions: [1] Attack, [2] Use Power
Choice: 1
John attacks Grunter for 15 damage! (Ammo: 29/30)

Grunter attacks John for 5 damage!

...

=== End of Round 1 ===
Artifacts: 0/3
Extraction Available: No
```

## Architecture

### Class Hierarchy
- `Character` (base class)
  - `Human` (derived)
  - `Alien` (derived)

### Data Classes
- `Weapon`: Weapon properties
- `Power`: Superpower properties
- `EnvironmentArea`: Environment effect properties

### Core Engine
- `GameEngine`: Manages game state, turn order, win/lose conditions
- `Utils`: Random number generation utilities

### Fixed-Size Arrays
All collections use fixed-size arrays with count variables:
- `Human humans[MAX_HUMANS]` with `int humanCount`
- `Alien aliens[MAX_ALIENS]` with `int alienCount`
- `Weapon weapons[MAX_WEAPONS]` with `int weaponCount`
- `Power powers[MAX_POWERS]` with `int powerCount`
- `EnvironmentArea environments[MAX_ENVIRONMENTS]` with `int environmentCount`
- `DOTEffect dot[MAX_DOT_EFFECTS]` with `int dotCount` (per character)

## Notes

- All file parsing skips malformed lines with warnings
- Characters can have up to 5 active DOT effects
- The game uses pure OOP with inheritance, encapsulation, and polymorphism
- No dynamic memory allocation - all arrays are fixed-size
- Manual array management for all collections

---

## Current Game Data

### Team Composition

**Humans: 8**
- John (Soldier) - Health: 120, Stamina: 90, Shield: 50, Weapon: PulseRifle, Power: Heal
- Ava (Sniper) - Health: 80, Stamina: 70, Shield: 30, Weapon: RailGun, Power: Shockwave
- Mason (Medic) - Health: 100, Stamina: 100, Shield: 40, Weapon: MedInjector, Power: ShieldBoost
- Riley (Tank) - Health: 150, Stamina: 80, Shield: 70, Weapon: HeavyCannon, Power: Shockwave
- Noah (Soldier) - Health: 110, Stamina: 95, Shield: 40, Weapon: PlasmaCarbine, Power: Heal
- Lia (Sniper) - Health: 75, Stamina: 60, Shield: 25, Weapon: LongShot, Power: Shockwave
- Zane (Medic) - Health: 95, Stamina: 100, Shield: 35, Weapon: NanoHealer, Power: ShieldBoost
- Harper (Tank) - Health: 145, Stamina: 85, Shield: 65, Weapon: TitanBlaster, Power: Shockwave

**Aliens: 8**
- Grax (Basic) - Health: 90, Attack: 35, Aggression: 25, Special: None
- Ravor (Hunter) - Health: 110, Attack: 45, Aggression: 40, Special: CriticalStrike
- Zylox (Elite) - Health: 150, Attack: 60, Aggression: 50, Special: PoisonSpit
- **Morvax (Boss)** - Health: 200, Attack: 75, Aggression: 60, Special: NeuroShock ⚠️
- Scree (Basic) - Health: 80, Attack: 32, Aggression: 20, Special: None
- Talrex (Hunter) - Health: 120, Attack: 42, Aggression: 35, Special: CriticalStrike
- Velgor (Elite) - Health: 160, Attack: 58, Aggression: 55, Special: PoisonSpit
- **Karnox (Boss)** - Health: 190, Attack: 72, Aggression: 60, Special: NeuroShock ⚠️

**⚠️ BOSS ALIENS:** There are **2 Boss aliens** that must be defeated:
1. **Morvax** (Type: Boss, Health: 200, Attack: 75, Special: NeuroShock)
2. **Karnox** (Type: Boss, Health: 190, Attack: 72, Special: NeuroShock)

**Weapons: 8**
- PulseRifle (Energy, 35 dmg, 30 ammo, Burn effect)
- RailGun (Kinetic, 50 dmg, 10 ammo, Critical effect)
- MedInjector (Energy, 15 dmg, 5 ammo, Heal effect)
- HeavyCannon (Explosive, 45 dmg, 20 ammo, Shock effect)
- PlasmaCarbine (Energy, 40 dmg, 25 ammo, Burn effect)
- LongShot (Kinetic, 55 dmg, 8 ammo, Critical effect)
- NanoHealer (Energy, 10 dmg, 6 ammo, Heal effect)
- TitanBlaster (Explosive, 50 dmg, 15 ammo, Stun effect)

**Superpowers: 4**
- Heal (RestoreHealth: 20-25 HP)
- ShieldBoost (BoostShield: 15-20 shield)
- Fury (ExtraAttack: 20-30 damage)
- Shockwave (AreaDamage: 15-25 damage)

**Environment Areas: 6**
- SafeZone (Health +10, Stamina +10)
- RadiationField (Health -15)
- SupplyStation (Ammo +5)
- CliffArea (FallDamage 50)
- Swamp (Stamina -5)
- Volcano (Health -30)

---

## Complete Game Flow

### Initialization Phase
1. **GameEngine** is created and initialized
2. **File Loading**: GameEngine reads all input files:
   - `humans.txt` → Creates 8 Human objects with their attributes
   - `aliens.txt` → Creates 8 Alien objects (including 2 Boss aliens)
   - `weapons.txt` → Creates 8 Weapon objects
   - `superpowers.txt` → Creates 4 Power objects
   - `environment.txt` → Creates 6 EnvironmentArea objects
3. **Random Seed**: Initialized (either from `--seed` parameter or current time)
4. **Color Support**: ANSI color codes enabled for Windows console
5. **Game State**: All counters reset (round = 0, artifacts = 0, extraction = false)

### Round Execution Flow

Each round follows this sequence:

#### 1. Round Start
- Round counter increments
- `roundWon` flag reset to false
- `alienDiedThisRound` flag reset to false
- **Track alien states**: Record which aliens are alive at round start

#### 2. Turn Order Loop
For each index pair (Human[i], Alien[i]):

**Human Turn:**
- Check if human can act (alive, not unconscious, not stunned)
- If yes:
  - Reduce stun rounds
  - Apply DOT effects
  - Reduce power cooldown
  - Display status (Health, Stamina, Shield)
  - Get lowest health alien as target
  - Present actions: [1] Attack, [2] Use Power, [3] Extract (if available)
  - Process player choice:
    - **Attack**: Calculate damage, apply stamina cost, check for unconscious, apply weapon effects
    - **Use Power**: Check cooldown, apply power effect (heal/shield/attack)
    - **Extract**: Extract entire team, skip remaining turns
- If no: Apply passive effects (stun reduction, DOT, cooldown)

**Alien Turn:**
- Check if alien can act
- If yes:
  - Reduce stun rounds
  - Apply DOT effects
  - Choose target (lowest health alive human)
  - 25% chance to use special ability, otherwise normal attack
  - Apply damage (reduced by shield)
  - Apply special effects if triggered
- If no: Apply passive effects only

**After Each Turn:**
- Check win/lose conditions
- If extraction completed, skip remaining turns

#### 3. End of Round Processing

**Process Unconscious Humans:**
- Check each unconscious human
- If health > 0: Revive them
- If health = 0: Mark as permanently dead
- Check lose condition (all humans permanently dead)

**Check Round Win:**
- Compare aliens alive at start vs. now
- If any alien died AND at least one human alive → `roundWon = true`

**Artifact Collection:**
- If round won:
  - 55% chance to collect 1 artifact (if < 3 artifacts)
  - Display artifact count
  - If already have 3, show message

**Apply Environment Effects:**
- Loop through all environment areas
- Apply effects to all alive characters:
  - Health+/Health-: Modify health (never below 1)
  - Stamina+: Restore stamina (humans only)
  - Ammo+: Restore ammo (humans only)
  - FallDamage: Apply damage (never below 1)

**Extraction Availability:**
- If round >= 6: Set `extractionAvailable = true`

**Auto-Extraction Check:**
- **Round 6**: If round won + artifacts >= 3 + all conditions met → Auto-extract entire team
- **Round 7**: If round won + artifacts >= 3 + all conditions met → Auto-extract entire team
- Display extraction status

**Win/Lose Check:**
- Check if all win conditions met → End game with victory
- Check if all humans permanently dead → End game with defeat

### Win Condition Check

All of the following must be true:
1. **Boss Defeated**: At least one alien with Type = "Boss" is not alive
   - Current bosses: Morvax and Karnox (both must be defeated)
2. **Artifacts**: `artifactsCollected >= 3`
3. **Humans Alive**: At least one human is alive and not permanently dead
4. **Extraction Completed**: `extractionCompleted == true`

### Lose Condition Check

Any of the following:
1. **All Humans Dead**: All humans are permanently dead
2. **Impossible State**: No one can act and objectives cannot be completed

### Extraction Mechanics

**Manual Extraction:**
- Available after round 6
- Requires: Round >= 6, Boss defeated, 3 artifacts, humans alive
- When chosen: Entire team extracted immediately
- All remaining turns skipped
- Game ends with victory

**Auto-Extraction:**
- Triggers at end of Round 6 or 7
- Conditions: Round won + artifacts >= 3 + all win conditions met
- Entire team extracted automatically
- Game ends with victory

---

## Additional Features Implemented

Beyond the initial requirements, the following enhancements were added:

### 1. Color-Coded Output
- **Green**: Human attacks and outgoing damage
- **Red**: Alien attacks and incoming damage
- **Yellow**: Special abilities and weapon effects
- Makes combat easier to read and understand

### 2. Team Extraction
- When one human chooses extraction, the entire team is extracted
- No need to extract each human individually
- All remaining turns are automatically skipped

### 3. Auto-Extraction System
- Automatically extracts team at end of Round 6 or 7 if conditions are met
- Prevents unnecessary gameplay when objectives are complete
- Clear messaging about extraction status

### 4. Enhanced Artifact Tracking
- Tracks alien deaths from all sources (direct attacks, DOT, effects, environment)
- Improved feedback when artifacts are collected or rounds are won
- Shows message when round is won but no artifact found (45% chance)

### 5. Improved Game Balance
- Alien attack power increased for more challenging gameplay
- Balanced health and damage values for competitive combat
- Aliens can now realistically win if humans make mistakes

### 6. Better Win/Lose Detection
- Multiple checkpoints throughout each round
- Immediate game end when conditions are met
- Prevents infinite loops and stuck states

### 7. Safety Mechanisms
- Checks if anyone can act (prevents infinite loops)
- Tracks round wins properly (compares alien states)
- Handles edge cases (no targets, extraction timing, etc.)

---

## Code Architecture Flow

### Main Entry Point (`main.cpp`)
1. Parse command-line arguments (`--auto`, `--seed N`)
2. Initialize random number generator
3. Initialize color support for Windows console
4. Create `GameEngine` instance
5. Call `game.playGame()`

### GameEngine Class (`GameEngine.h/cpp`)

**Initialization:**
- Constructor initializes all arrays and counters
- `loadFiles()` calls individual parsers for each input file

**File Parsing:**
- Each parser (`parseHumansFile`, `parseAliensFile`, etc.) reads line by line
- Skips empty lines and comments (lines starting with #)
- Parses data into appropriate objects
- Stores in fixed-size arrays with count variables
- Warns about malformed lines but continues

**Game Loop (`playGame`):**
```
while (true) {
    Check win/lose conditions
    if (win) → Display victory → break
    if (lose) → Display defeat → break
    
    playRound()
    
    Check win/lose again
    Check if anyone can act (safety)
}
```

**Round Execution (`playRound`):**
```
1. Increment round counter
2. Reset flags (roundWon, alienDiedThisRound)
3. Record alien states at start
4. Loop through turn pairs (Human[i], Alien[i])
5. Process unconscious humans
6. Check round win (compare alien states)
7. Collect artifacts (55% chance if round won)
8. Apply environment effects
9. Check extraction availability
10. Auto-extract if conditions met
11. Check win/lose conditions
```

**Character Management:**
- `getLowestHealthHuman()`: Finds alive human with lowest HP
- `getLowestHealthAlien()`: Finds alive alien with lowest HP
- `processUnconsciousHumans()`: Revives or kills unconscious humans
- `checkRoundWin()`: Determines if humans won the round

**Win/Lose Logic:**
- `extractionConditionsMet()`: Checks Boss defeated, artifacts >= 3, humans alive
- `canExtract()`: Checks if extraction is available
- `checkWin()`: All win conditions must be true
- `checkLose()`: Any lose condition triggers defeat

### Character Base Class (`Character.h/cpp`)

**Core Attributes:**
- Health, maxHealth, alive, unconscious, permanentlyDead
- DOT effects array (MAX_DOT_EFFECTS = 5)
- Stun rounds counter

**Key Methods:**
- `takeDamage()`: Reduces health, sets alive = false if health <= 0
- `heal()`: Increases health, revives if was dead
- `applyDOT()`: Applies damage over time effects, removes expired ones
- `addDOT()`: Adds new DOT effect to array
- `canAct()`: Returns true if character can take actions

### Human Class (`Human.h/cpp`)

**Additional Attributes:**
- Stamina, maxStamina, shield
- weaponID, powerID
- powerCooldown

**Key Methods:**
- `performAttack()`: Calculates damage, stamina cost, applies weapon effects
- `usePower()`: Activates superpower with cooldown check
- `useStamina()`: Reduces stamina, makes unconscious if reaches 0
- `takeTurn()`: Main turn logic, prompts user for action

**Turn Flow:**
```
1. Check if can act
2. Apply passive effects (stun, DOT, cooldown)
3. Display status
4. Get target alien
5. Show actions menu
6. Process choice:
   - Attack → performAttack()
   - Use Power → usePower()
   - Extract → attemptExtraction()
```

### Alien Class (`Alien.h/cpp`)

**Additional Attributes:**
- attackPower, aggression
- specialAbility (CriticalStrike, PoisonSpit, NeuroShock)
- shield (can be modified by effects)

**Key Methods:**
- `chooseTarget()`: Selects lowest health alive human
- `performAttack()`: Normal attack with shield reduction
- `applySpecial()`: Applies special ability effects
- `takeTurn()`: AI turn logic, chooses target and attacks

**Turn Flow:**
```
1. Check if can act
2. Apply passive effects (stun, DOT)
3. Choose target (lowest health human)
4. 25% chance to use special ability
5. Otherwise perform normal attack
6. Apply damage and effects
```

### Utility Classes

**Utils (`Utils.h/cpp`):**
- `initRandom()`: Seeds random number generator
- `randInt()`: Generates random integer in range
- `chance()`: Returns true with given percentage probability

**ColorUtils (`ColorUtils.h/cpp`):**
- `initColors()`: Enables ANSI color codes in Windows console
- Color stream manipulators: `green()`, `red()`, `yellow()`, `reset()`

**Constants (`Constants.h`):**
- Defines all MAX_* constants for array sizes
- Used throughout codebase for consistency

### Data Classes

**Weapon (`Weapon.h/cpp`):**
- Stores weapon properties (ID, name, type, damage, ammo, range, effect)
- Ammo is modified during gameplay

**Power (`Power.h/cpp`):**
- Stores superpower properties (ID, name, effect, min/max amount)
- Effect types: RestoreHealth, BoostShield, ExtraAttack, AreaDamage

**EnvironmentArea (`Environment.h/cpp`):**
- Stores environment properties (area name, effect type, value)
- Effects applied at end of each round

---

## Complete Win/Lose Conditions

### Win Conditions (ALL must be true):
1. ✅ **Boss Alien Defeated**: Both Morvax and Karnox (Type = "Boss") must be defeated
2. ✅ **Artifacts Collected**: Must have collected exactly 3 or more artifacts
3. ✅ **Humans Alive**: At least one human must be alive and not permanently dead
4. ✅ **Extraction Completed**: Extraction must be successfully completed (manual or auto)
5. ✅ **Round Requirement**: Extraction only available after round 6 or later

### Lose Conditions (ANY triggers defeat):
1. ❌ **All Humans Permanently Dead**: All humans are marked as permanently dead
2. ❌ **Impossible State**: No characters can act and objectives cannot be completed

### Extraction Requirements:
- **Round**: Must be round 6 or later
- **Boss**: At least one Boss alien (Morvax or Karnox) must be defeated
- **Artifacts**: Must have 3 or more artifacts collected
- **Humans**: At least one human must be alive

### Artifact Collection:
- **Trigger**: Round is won (any alien died this round AND at least one human alive)
- **Chance**: 55% probability to collect 1 artifact
- **Limit**: Can collect up to 3 artifacts (but can exceed 3)
- **Tracking**: Tracks alien deaths from all sources (attacks, DOT, effects, environment)

---

## Gameplay Tips

1. **Prioritize Boss Aliens**: Defeat Morvax and Karnox as soon as possible
2. **Manage Stamina**: Keep an eye on stamina - running out makes you unconscious
3. **Use Powers Wisely**: Superpowers have 3-round cooldowns, use strategically
4. **Watch Ammo**: Weapons have limited ammo, melee fallback does less damage
5. **Revive Unconscious**: Unconscious humans must be healed same round or they die permanently
6. **Collect Artifacts**: Win rounds to get artifacts (55% chance per won round)
7. **Extract When Ready**: Once all conditions are met, extraction ends the game immediately
8. **Environment Effects**: Be aware of environment effects applied at end of each round

