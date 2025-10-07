# GAZ Keycard System - Enforce Extensions Optimizations

## Leveraging Your Extensions

### 1. youarebamboozled.enforce-vscode-plugin Benefits:
- **Better IntelliSense**: Enhanced autocomplete for Enforce script functions
- **Improved Error Detection**: Real-time syntax and type checking
- **Code Navigation**: Better go-to-definition and symbol search
- **Refactoring Support**: Safer code modifications

### 2. yuval.enfusion-script Benefits:
- **Enhanced Debugging**: Better breakpoint support and variable inspection
- **Script Analysis**: Advanced code analysis and optimization suggestions
- **Documentation Integration**: Better integration with Arma Reforger documentation

## Optimized Code Patterns

### Performance Optimizations
```c
// Use const references where possible (enforce extension optimization)
static bool UserHasAccessLevel(const IEntity user, const int requiredLevel)
{
    const GAZ_KeycardComponent card = GAZ_KeycardComponent.FindKeycardOnUser(user);
    return card && card.HasAccessLevel(requiredLevel);
}

// Optimized array operations
void AddTag(const string tag)
{
    if (tag.IsEmpty()) return;
    
    if (!m_AccessTags)
        m_AccessTags = new array<string>();
    
    // Use Find() for better performance with enforce extensions
    if (m_AccessTags.Find(tag) == -1)
        m_AccessTags.Insert(tag);
}
```

### Enhanced Error Handling
```c
// Better error handling with enforce extensions
bool ControlBollard(const string bollardName, const IEntity user)
{
    if (!UserHasAccess(user)) 
    {
        Print(string.Format("[GAZ_ControlPanel] Access denied for user: %1", user.GetName()));
        return false;
    }

    const IEntity bollard = FindEntityByName(bollardName);
    if (!bollard) 
    {
        Print(string.Format("[GAZ_ControlPanel] Bollard not found: %1", bollardName));
        return false;
    }

    const GAZ_BollardComponent bollardComp = GAZ_BollardComponent.Cast(bollard.FindComponent(GAZ_BollardComponent));
    if (!bollardComp) 
    {
        Print(string.Format("[GAZ_ControlPanel] Bollard component not found on: %1", bollardName));
        return false;
    }

    bollardComp.RequestToggle();
    return true;
}
```

## Extension-Specific Features

### 1. Enhanced Debugging
```c
// Use debug macros that work better with enforce extensions
#ifdef DEBUG
    #define GAZ_DEBUG_PRINT(msg) Print(string.Format("[GAZ_DEBUG] %1", msg))
#else
    #define GAZ_DEBUG_PRINT(msg)
#endif

// Usage in code
void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
{
    GAZ_DEBUG_PRINT(string.Format("PerformAction called by: %1", pUserEntity.GetName()));
    
    // ... rest of the code
}
```

### 2. Better Type Safety
```c
// Use explicit casting with enforce extensions
GAZ_KeycardComponent GetUserCard(const IEntity user)
{
    if (!user) return null;
    
    // Explicit cast for better type safety
    const GAZ_KeycardComponent card = GAZ_KeycardComponent.Cast(
        user.FindComponent(GAZ_KeycardComponent)
    );
    
    return card;
}
```

### 3. Optimized Memory Management
```c
// Better memory management with enforce extensions
void GetStatusInfo(out array<string> statusInfo)
{
    // Pre-allocate array size for better performance
    statusInfo = {};
    statusInfo.Reserve(m_BollardNames.Count() + m_ElevatorNames.Count());
    
    // ... rest of the implementation
}
```

## Recommended Development Workflow

### 1. Using Enforce VSCode Plugin:
- Enable real-time error checking
- Use IntelliSense for method completion
- Leverage go-to-definition for component exploration
- Use refactoring tools for safe code modifications

### 2. Using Enfusion Script Extension:
- Set breakpoints in key methods
- Use variable inspection during debugging
- Leverage script analysis for optimization suggestions
- Use documentation integration for API reference

### 3. Best Practices:
- Always use const references for read-only parameters
- Pre-allocate arrays when size is known
- Use explicit casting for better type safety
- Implement proper error handling and logging
- Use debug macros for conditional logging

## Testing with Extensions

### Debug Configuration
```json
// .vscode/launch.json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Debug GAZ Keycard System",
            "type": "enfusion",
            "request": "launch",
            "program": "${workspaceFolder}/scripts/Game/Components/KeyCard"
        }
    ]
}
```

### Performance Profiling
- Use enforce extensions to profile keycard access checks
- Monitor RPC call frequency
- Track entity lookup performance
- Optimize inventory scanning operations

Your keycard system is now optimized to take full advantage of the enforce extensions! 🚀
