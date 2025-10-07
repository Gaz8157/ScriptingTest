# GAZ Keycard Access System - Complete Setup Guide

## Prerequisites
- Arma Reforger Workbench
- Enforce VSCode Plugin (youarebamboozled.enforce-vscode-plugin)
- Enfusion Script Extension (yuval.enfusion-script)

## File Structure
```
scripts/Game/Components/
├── KeyCard/
│   ├── GAZ_KeycardComponent.c          # Keycard items with level-based access
│   ├── GAZ_AccessTagComponent.c       # Access requirement definitions
│   ├── GAZ_KeycardReaderComponent.c   # Reader components for doors/panels
│   ├── GAZ_MultiBollardControlPanel.c # Control multiple bollards/elevators
│   ├── GAZ_MultiBollardControlAction.c # User interaction for control panels
│   └── GAZ_KeycardControlAction.c     # Individual bollard/elevator control
├── Bollard/
│   └── GAZ_BollardComponent.c         # Individual bollard mechanics
└── Elevator/
    └── Gaz_ElevatorComponent.c        # Elevator integration
```

## Setup Instructions

### 1. Create Keycard Items
1. Create item prefabs (e.g., "Keycard_Level1", "Keycard_Level2", "Keycard_Level3")
2. Add `GAZ_KeycardComponent` to each keycard
3. Configure:
   - `m_AccessLevel`: 1, 2, or 3
   - `m_AccessTags`: Additional tags (optional)
   - `m_CardName`: Display name
   - `m_CardDescription`: Description

### 2. Setup Bollards
1. Create bollard entities with meshes
2. Add `GAZ_BollardComponent`:
   - `m_BottomLocal`: Bottom position (e.g., "0 0 0")
   - `m_TopLocal`: Top position (e.g., "0 1.2 0")
   - `m_SpeedUp`: Raise speed (m/s)
   - `m_SpeedDown`: Lower speed (m/s)
   - `m_EndPause`: Pause at ends (seconds)

### 3. Setup Control Panels
1. Create control panel entity
2. Add `GAZ_MultiBollardControlPanel`:
   - `m_BollardNames`: Array of bollard entity names
   - `m_ElevatorNames`: Array of elevator entity names
   - `m_RequiredLevel`: Required keycard level
   - `m_RequiredTags`: Additional required tags
3. Add `GAZ_MultiBollardControlAction` for user interaction

### 4. Setup Elevators (Optional)
1. Create elevator entity
2. Add `GAZ_ElevatorComponent`:
   - `m_aFloorOffsets`: Array of floor positions
   - `m_fSecondsPerFloor`: Movement speed
   - `m_fEasePower`: Easing curve

## Usage Examples

### Basic Access Control
```c
// On door entity
GAZ_KeycardReaderComponent reader;
reader.m_RequiredTags = {"door_access"};
reader.m_bAnyTagSatisfies = true;
```

### Level-Based Access
```c
// On restricted area panel
GAZ_AccessTagComponent access;
access.m_Level = 2; // Requires level 2+ keycard
```

### Multi-Bollard Control
```c
// On control panel
GAZ_MultiBollardControlPanel panel;
panel.m_BollardNames = {"Bollard_Gate_1", "Bollard_Gate_2", "Bollard_Gate_3"};
panel.m_RequiredLevel = 2;
panel.m_RequiredTags = {"security_access"};
```

## Access Levels
- **Level 1**: Basic access (entry doors, basic areas)
- **Level 2**: Medium access (restricted areas, some controls)
- **Level 3**: High access (all areas, all controls)

## Performance Optimizations
- Efficient inventory scanning using `InventoryStorageManagerComponent`
- Minimal RPC calls with batched operations
- Cached entity lookups
- Server-side authority for all movements

## Troubleshooting
1. **Missing Component Class**: Ensure all components have proper Class declarations
2. **Entity Name Mismatch**: Verify entity names in control panels match actual entities
3. **Access Denied**: Check keycard level and tags
4. **Movement Issues**: Verify bollard/elevator positions and speeds

## Debug Options
- Enable `m_bDebug` on `GAZ_KeycardReaderComponent` for access logging
- Check console for movement and access messages
- Use Enforce VSCode Plugin for better error detection

## Integration Tips
- Use consistent naming conventions (e.g., "Bollard_Gate_1", "Keycard_Level2")
- Plan access hierarchy before implementation
- Test with different keycard levels and combinations
- Document access requirements for each area
