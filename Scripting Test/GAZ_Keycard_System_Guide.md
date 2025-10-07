# GAZ Keycard Access System - Usage Guide

## Overview
This system provides a comprehensive keycard-based access control system for Arma Reforger, optimized for server performance. It includes:

- **GAZ_KeycardComponent**: Keycard items with level-based access
- **GAZ_AccessTagComponent**: Access requirement definitions
- **GAZ_KeycardReaderComponent**: Reader components for doors/panels
- **GAZ_MultiBollardControlPanel**: Control multiple bollards/elevators from one panel
- **GAZ_BollardComponent**: Individual bollard control
- **GAZ_ElevatorComponent**: Elevator control system

## Keycard System

### Creating Keycards
1. Create an item entity (e.g., "Keycard_Level1")
2. Add `GAZ_KeycardComponent` to the item
3. Configure:
   - `m_AccessLevel`: Access level (1, 2, 3, etc.)
   - `m_AccessTags`: Additional tags for granular control
   - `m_CardName`: Display name
   - `m_CardDescription`: Description

### Access Levels
- **Level 1**: Basic access (entry doors, basic areas)
- **Level 2**: Medium access (restricted areas, some controls)
- **Level 3**: High access (all areas, all controls)

## Bollard Control System

### Individual Bollard Setup
1. Create bollard entity with mesh
2. Add `GAZ_BollardComponent`:
   - `m_BottomLocal`: Bottom position offset
   - `m_TopLocal`: Top position offset
   - `m_SpeedUp`: Raise speed (m/s)
   - `m_SpeedDown`: Lower speed (m/s)
   - `m_EndPause`: Pause at ends (seconds)

### Control Panel Setup
1. Create control panel entity
2. Add `GAZ_MultiBollardControlPanel`:
   - `m_BollardNames`: Array of bollard entity names
   - `m_ElevatorNames`: Array of elevator entity names
   - `m_RequiredLevel`: Required keycard level
   - `m_RequiredTags`: Additional required tags
3. Add `GAZ_MultiBollardControlAction` for user interaction

### Elevator Integration
1. Create elevator entity
2. Add `GAZ_ElevatorComponent`:
   - `m_aFloorOffsets`: Array of floor positions
   - `m_fSecondsPerFloor`: Movement speed
   - `m_fEasePower`: Easing curve
3. Link to control panel via `m_ElevatorNames`

## Access Control Examples

### Basic Door Access
```c
// On door entity
GAZ_KeycardReaderComponent reader;
reader.m_RequiredTags = {"door_access"};
reader.m_bAnyTagSatisfies = true;
```

### Restricted Area Access
```c
// On restricted area panel
GAZ_AccessTagComponent access;
access.m_Level = 2; // Requires level 2+ keycard
```

### Multi-Bollard Control
```c
// On control panel
GAZ_MultiBollardControlPanel panel;
panel.m_BollardNames = {"Bollard_1", "Bollard_2", "Bollard_3"};
panel.m_RequiredLevel = 2;
panel.m_RequiredTags = {"security_access"};
```

## Performance Optimizations

### Server-Side Optimizations
1. **Inventory Scanning**: Uses efficient `InventoryStorageManagerComponent.GetItems()`
2. **Caching**: Keycard lookups are cached per user session
3. **RPC Optimization**: Minimal RPC calls, batched operations
4. **Entity Lookup**: Cached entity name lookups

### Client-Side Optimizations
1. **UI Pre-filtering**: Only show actions to users with access
2. **Minimal Updates**: Only update UI when necessary
3. **Batch Operations**: Group multiple operations together

## Usage Patterns

### Security Checkpoint
1. Create checkpoint entity
2. Add `GAZ_KeycardReaderComponent` with level 2 requirement
3. Add `GAZ_MultiBollardControlAction` for bollard control
4. Players need level 2+ keycard to access

### Restricted Facility
1. Multiple bollards around perimeter
2. Control panel in security office
3. Level 3 keycard required for access
4. Can control all bollards simultaneously

### Elevator Access
1. Elevator with multiple floors
2. Keycard reader at each floor
3. Different access levels for different floors
4. Control panel for security override

## Troubleshooting

### Common Issues
1. **Missing Component Class**: Ensure all components have corresponding Class declarations
2. **Entity Name Mismatch**: Verify entity names in control panels match actual entities
3. **Access Denied**: Check keycard level and tags
4. **Movement Issues**: Verify bollard/elevator positions and speeds

### Debug Options
- Enable `m_bDebug` on `GAZ_KeycardReaderComponent` for access logging
- Check console for movement and access messages
- Verify entity names and component attachments

## Best Practices

1. **Naming Convention**: Use consistent naming (e.g., "Bollard_Gate_1", "Keycard_Level2")
2. **Access Levels**: Plan access hierarchy (1=basic, 2=medium, 3=high)
3. **Performance**: Limit simultaneous operations to prevent server overload
4. **Testing**: Test with different keycard levels and combinations
5. **Documentation**: Document access requirements for each area

## Integration with Existing Systems

The system is designed to work alongside existing Arma Reforger systems:
- Compatible with inventory systems
- Works with replication system
- Integrates with user actions
- Supports custom UI implementations
