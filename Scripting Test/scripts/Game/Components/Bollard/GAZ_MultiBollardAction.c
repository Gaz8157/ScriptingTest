class GAZ_MultiBollardActionClass : ScriptComponentClass {}

[ComponentEditorProps(category: "GameScripted/GAZ/Bollard", description: "Controls multiple bollards within range")]
class GAZ_MultiBollardAction : ScriptComponent
{
	[Attribute(desc: "Entity names of bollards to control", category: "Targets")]
	ref array<string> m_BollardNames;

	[Attribute("50.0", UIWidgets.EditBox, "Range to search for bollards (meters)", category: "Search")]
	float m_Range = 50.0;

	[Attribute("false", desc: "Enable debug logging", category: "Debug")]
	bool m_bDebug = false;

	// Cached bollard references for performance
	protected ref array<GAZ_BollardComponent> m_CachedBollards;
	protected bool m_bCacheValid = false;

	// Public method to control all bollards
	void ControlBollards(IEntity user)
	{
		if (!user) 
		{
			return;
		}

		if (m_bDebug)
		{
			Print("[GAZ_MultiBollard] Control bollards action triggered");
		}
		
		// Use cached bollards for better performance
		RefreshBollardCache();
		
		int bollardsFound = 0;
		
		for (int i = 0; i < m_CachedBollards.Count(); i++)
		{
			GAZ_BollardComponent bollard = m_CachedBollards[i];
			if (bollard && bollard.GetOwner())
			{
				// Validate user access before toggling
				if (ValidateUserAccess(bollard, user))
				{
					bollard.RequestToggle(user);
					bollardsFound++;
				}
			}
		}

		if (m_bDebug)
		{
			Print(string.Format("[GAZ_MultiBollard] Found and toggled %1 bollards", bollardsFound));
		}
	}

	// Refresh the cached bollard references
	protected void RefreshBollardCache()
	{
		if (m_bCacheValid && m_CachedBollards) return;
		
		if (!m_CachedBollards)
			m_CachedBollards = new array<GAZ_BollardComponent>();
		else
			m_CachedBollards.Clear();
		
		if (!m_BollardNames || m_BollardNames.Count() == 0)
		{
			Print("[GAZ_MultiBollard] No bollard names configured");
			return;
		}
		
		for (int i = 0; i < m_BollardNames.Count(); i++)
		{
			string bollardName = m_BollardNames[i];
			if (bollardName.IsEmpty()) continue;
			
			IEntity bollardEntity = GetGame().GetWorld().FindEntityByName(bollardName);
			if (bollardEntity)
			{
				GAZ_BollardComponent bollard = GAZ_BollardComponent.Cast(bollardEntity.FindComponent(GAZ_BollardComponent));
				if (bollard)
				{
					m_CachedBollards.Insert(bollard);
				}
				else
				{
					Print(string.Format("[GAZ_MultiBollard] Entity '%1' found but no GAZ_BollardComponent", bollardName));
				}
			}
			else
			{
				Print(string.Format("[GAZ_MultiBollard] Entity '%1' not found in world", bollardName));
			}
		}
		
		m_bCacheValid = true;
	}

	// Invalidate cache (call when bollards might have changed)
	void InvalidateCache()
	{
		m_bCacheValid = false;
	}

	// Validate user access to a specific bollard
	protected bool ValidateUserAccess(GAZ_BollardComponent bollard, IEntity user)
	{
		if (!user || !bollard) return false;
		
		// Use the bollard's own validation method
		return bollard.ValidateUserAccess(user);
	}
}
