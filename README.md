# AEGIS UE5 — Native Unreal Engine 5 Starter Architecture (Windows `.exe` Target)

C++ Unreal Engine 5.4+ starter project derived from [AEGIS](https://github.com/Mnilax/aegis) by [Mnilax](https://x.com/mnilax) (see [LICENSE](LICENSE) and [CREDITS.md](CREDITS.md)), built to compile natively into a standalone **Windows `.exe`** using **Lumen Dynamic GI & Reflections**, **Virtual Shadow Maps (VSM)**, **TSR**, **Enhanced Input**, and **Chaos Physics Destruction & NPC Ragdolls**.

> [!NOTE]
> Zero binary `.uasset` maps are required to get started: `DefaultEngine.ini` sets `AegisGameMode` globally so opening even a blank Unreal Engine level spawns the Lumen Sky Atmosphere, Volumetric Clouds, wet asphalt skyline, destructible Chaos building stacks, interactive NPC crowd, and dual-mode **Iron Man / Tony Stark** controller cleanly.

---

## Core C++ Systems (`Source/AegisUE5/`)

| Class | Purpose |
|---|---|
| `AAegisStarkCharacter` | Dual-mode hero: **Tony Stark** (GTA San Andreas-inspired directional facing `bOrientRotationToMovement`, sprint/swagger pump, landing crouch squat, fall-damage vulnerability, punches `J` & dodge `L`) + **Iron Man** (6-DOF flight/hover `F`, supersonic boost `Shift`, repulsor pulses `LMB`, beam `RMB`, shockwave `Q`). |
| `AAegisSuitProxy` | Standalone open-clamshell armor spawned on **`Y`** (`OutOfSuit`), lighting its thrusters (`Recalling`) to fly across the city back onto Tony—even catching him mid-fall (`Assembling`). |
| `AAegisNPCCharacter` | Pedestrian traits (`Commuter`, `Filmer`, `Timid`, `Social`, `Curious`) with true UE5 **Chaos Physics Ragdoll / Limb Scatter (`SetSimulatePhysics(true)`)** on fatal impacts, witness panic, and injured limp recovery. |
| `AAegisCityManager` | Procedural Dusk/Lumen environment + destructible multi-storey Chaos skyline chunks that fracture into physics debris on explosions and crush/scatter NPCs below. |
| `AAegisHUD` | Native Canvas HUD showing Armor vs. Health state, speed (KM/H), altitude (m), suit recall distance, and key bindings. |

Also included under **`Assets/GLB/`** are the AEGIS 3D `.glb` meshes (`titan.glb`, `tower.glb`, `district20.glb`, `architecture21.glb`, `vehicles21.glb`, `people21.glb`, etc.) ready to drag directly into Unreal's Content Browser (with `GLTFImporter` enabled) or pair with MetaHumans / Mixamo animations inside Blueprint subclasses of `AAegisStarkCharacter` and `AAegisNPCCharacter`.

---

## How to Build & Package `.exe` on Your Windows PC

### Prerequisites
1. **Unreal Engine 5.4** (or **5.5**) installed via Epic Games Launcher.
2. **Visual Studio 2022** with:
   - *Desktop development with C++*
   - *Game development with C++* (Unreal Engine installer component + Windows 10/11 SDK)

### Steps
1. **Clone the repository:**
   ```bat
   git clone https://github.com/harshansarvaiya/aegis-ue5.git
   cd aegis-ue5
   ```
2. **Generate Visual Studio project files:**
   - Right-click **`AegisUE5.uproject`** -> **Show more options** -> **Generate Visual Studio project files**.
3. **Compile & Run in Editor:**
   - Open **`AegisUE5.sln`** in Visual Studio 2022 -> set Solution Configuration to **`Development Editor`**, Platform **`Win64`** -> **Build (`Ctrl+Shift+B`)**.
   - Launch **`AegisUE5.uproject`** in Unreal Editor and click **Play (`Alt+P`)** on any blank or custom level!
4. **Export Standalone Windows `.exe`:**
   - Inside Unreal Editor: **Platforms -> Windows -> Package Project** -> select an output folder.
   - Wait for cooking & compilation to complete; run **`Windows/AegisUE5.exe`** cleanly standalone!

---

## Controls (Default Play)
- **WASD** + Mouse: Move & steer camera
- **Space / C / Ctrl**: Jump (Human) or Lift/Descend (Flight)
- **Shift**: Sprint (Tony Stark) / Supersonic Boost (Iron Man)
- **F**: Toggle Flight
- **Y**: Exit Suit (clamshell open + Tony steps out) / Recall & Assemble Suit (including mid-air catch!)
- **LMB / RMB**: Repulsor Pulse / Sustained Beam
- **Q**: Area Shockwave (shatters nearby towers & ragdolls NPCs)
- **J / L**: Melee Punch / Dodge
