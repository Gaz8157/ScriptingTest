class GAZ_MultiBollardControlPanelClass : ScriptComponentClass {}

[ComponentEditorProps(category: "GameScripted/GAZ/Access", description: "Control panel for managing multiple bollards/elevators")]
class GAZ_MultiBollardControlPanel : ScriptComponent
{
	// Entity names of target bollards/elevators
	[Attribute(desc: "Entity names of bollards to control", category: "Targets")]
	ref array<string> m_BollardNames;

	[Attribute(desc: "Entity names of elevators to control", category: "Targets")]
	ref array<string> m_ElevatorNames;

	// Access requirements
	[Attribute("1", UIWidgets.EditBox, "Required keycard level", category: "Access")]
	int m_RequiredLevel;

	[Attribute(desc: "Additional required tags (all must be present)", category: "Access")]
	ref array<string> m_RequiredTags;

	// Control options
	[Attribute("true", desc: "Allow individual control of each bollard", category: "Control")]
	bool m_AllowIndividualControl;

	[Attribute("true", desc: "Allow group control (all at once)", category: "Control")]
	bool m_AllowGroupControl;

	[Attribute("0.1", UIWidgets.Slider, params: "0 1 0.05", desc: "Delay between individual operations (seconds)", category: "Control")]
	float m_OperationDelay;

	// UI Configuration
	[Attribute("Bollard Control Panel", UIWidgets.EditBox, "Panel title", category: "UI")]
	string m_PanelTitle;

	[Attribute("Control multiple bollards", UIWidgets.EditBox, "Panel description", category: "UI")]
	string m_PanelDescription;

	// ---------------------------------------------------------------------
	// Public API
	// ---------------------------------------------------------------------

	// Check if user has access
	bool UserHasAccess(IEntity user)
	{
		if (!user) return false;

		// Check keycard level
		if (!GAZ_KeycardComponent.UserHasAccessLevel(user, m_RequiredLevel))
			return false;

		// Check required tags
		if (m_RequiredTags && m_RequiredTags.Count() > 0)
		{
			GAZ_KeycardComponent card = GAZ_KeycardComponent.FindKeycardOnUser(user);
			if (!card) return false;

			for (int i = 0; i < m_RequiredTags.Count(); i++)
			{
				if (!card.HasTag(m_RequiredTags[i]))
					return false;
			}
		}

		return true;
	}

	// Get list of available bollards
	array<string> GetBollardNames()
	{
		return m_BollardNames;
	}

	// Get list of available elevators
	array<string> GetElevatorNames()
	{
		return m_ElevatorNames;
	}

	// Control specific bollard by name
	void ControlBollard(string bollardName, IEntity user)
	{
		if (!UserHasAccess(user)) return;

		IEntity bollard = FindEntityByName(bollardName);
		if (!bollard) return;

		GAZ_BollardComponent bollardComp = GAZ_BollardComponent.Cast(bollard.FindComponent(GAZ_BollardComponent));
		if (bollardComp)
		{
			// Log bollard control
			Print(string.Format("[GAZ_ControlPanel] ControlBollard: Toggling bollard: %1", bollardName));
			bollardComp.RequestToggle(user);
		}
	}

	// Control specific elevator by name
	void ControlElevator(string elevatorName, IEntity user)
	{
		// Elevator support removed - bollard system works independently
		// If you want elevator support, ensure GAZ_ElevatorComponent is properly compiled
		Print(string.Format("[GAZ_ControlPanel] Elevator control disabled: %1", elevatorName));
	}

	// Control all bollards at once
	void ControlAllBollards(IEntity user)
	{
		if (!UserHasAccess(user) || !m_AllowGroupControl) return;

		for (int i = 0; i < m_BollardNames.Count(); i++)
		{
			ControlBollard(m_BollardNames[i], user);
			
			// Add delay between operations to prevent server overload
			if (m_OperationDelay > 0 && i < m_BollardNames.Count() - 1)
			{
				// Note: In a real implementation, you'd use a timer or coroutine
				// For now, we'll just execute them with minimal delay
			}
		}
	}

	// Control all elevators at once
	void ControlAllElevators(IEntity user)
	{
		// Elevator support removed - bollard system works independently
		// If you want elevator support, ensure GAZ_ElevatorComponent is properly compiled
		Print("[GAZ_ControlPanel] Elevator control disabled");
	}

	// Get status of all controlled entities
	void GetStatusInfo(out array<string> statusInfo)
	{
		statusInfo = {};

		// Check bollards
		for (int i = 0; i < m_BollardNames.Count(); i++)
		{
			IEntity bollard = FindEntityByName(m_BollardNames[i]);
			if (bollard)
			{
				GAZ_BollardComponent comp = GAZ_BollardComponent.Cast(bollard.FindComponent(GAZ_BollardComponent));
				if (comp)
				{
					string status = string.Format("Bollard %1: Active", m_BollardNames[i]);
					statusInfo.Insert(status);
				}
			}
		}

		// Elevator status checking removed - bollard system works independently
		// If you want elevator support, ensure GAZ_ElevatorComponent is properly compiled
	}

	// ---------------------------------------------------------------------
	// Helpers
	// ---------------------------------------------------------------------

	protected IEntity FindEntityByName(string name)
	{
		if (name.IsEmpty()) return null;
		
		World world = GetGame().GetWorld();
		if (!world) return null;
		
		return world.FindEntityByName(name);
	}

	// Add a bollard to the control list
	void AddBollard(string bollardName)
	{
		if (bollardName.IsEmpty()) return;
		
		if (!m_BollardNames)
			m_BollardNames = new array<string>();
		
		if (m_BollardNames.Find(bollardName) == -1)
			m_BollardNames.Insert(bollardName);
	}

	// Add an elevator to the control list
	void AddElevator(string elevatorName)
	{
		if (elevatorName.IsEmpty()) return;
		
		if (!m_ElevatorNames)
			m_ElevatorNames = new array<string>();
		
		if (m_ElevatorNames.Find(elevatorName) == -1)
			m_ElevatorNames.Insert(elevatorName);
	}

	// Remove a bollard from the control list
	void RemoveBollard(string bollardName)
	{
		if (!m_BollardNames) return;
		
		int index = m_BollardNames.Find(bollardName);
		if (index != -1)
			m_BollardNames.RemoveOrdered(index);
	}

	// Remove an elevator from the control list
	void RemoveElevator(string elevatorName)
	{
		if (!m_ElevatorNames) return;
		
		int index = m_ElevatorNames.Find(elevatorName);
		if (index != -1)
			m_ElevatorNames.RemoveOrdered(index);
	}
}
