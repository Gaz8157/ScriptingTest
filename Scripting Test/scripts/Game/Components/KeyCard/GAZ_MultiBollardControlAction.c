[BaseContainerProps()]
class GAZ_MultiBollardControlAction : SCR_ScriptedUserAction
{
	// Reference to the control panel component
	protected GAZ_MultiBollardControlPanel m_ControlPanel;

	// UI Configuration
	[Attribute("Control Bollards", UIWidgets.EditBox, "Action name", category: "UI")]
	string m_ActionName;

	[Attribute("Access bollard control panel", UIWidgets.EditBox, "Action description", category: "UI")]
	string m_ActionDescription;

	// ---------------------------------------------------------------------
	// UserAction overrides
	// ---------------------------------------------------------------------

	override bool GetActionNameScript(out string outName)
	{
		if (m_ActionName.IsEmpty())
			outName = "Control Bollards";
		else
			outName = m_ActionName;
		return true;
	}

	override bool CanBeShownScript(IEntity user)
	{
		// Get the control panel component if not already cached
		if (!m_ControlPanel)
		{
			IEntity owner = GetOwner();
			if (owner)
				m_ControlPanel = GAZ_MultiBollardControlPanel.Cast(owner.FindComponent(GAZ_MultiBollardControlPanel));
		}
		
		if (!m_ControlPanel) return false;
		return m_ControlPanel.UserHasAccess(user);
	}

	override bool CanBePerformedScript(IEntity user)
	{
		// Get the control panel component if not already cached
		if (!m_ControlPanel)
		{
			IEntity owner = GetOwner();
			if (owner)
				m_ControlPanel = GAZ_MultiBollardControlPanel.Cast(owner.FindComponent(GAZ_MultiBollardControlPanel));
		}
		
		if (!m_ControlPanel) return false;
		return m_ControlPanel.UserHasAccess(user);
	}

	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		// Get the control panel component if not already cached
		if (!m_ControlPanel)
		{
			m_ControlPanel = GAZ_MultiBollardControlPanel.Cast(pOwnerEntity.FindComponent(GAZ_MultiBollardControlPanel));
		}
		
		if (!m_ControlPanel) return;

		// Log action performed
		Print("[GAZ_ControlPanel] PerformAction: Control bollards action triggered");

		// For now, we'll just toggle all bollards
		// In a real implementation, you'd show a UI menu here
		m_ControlPanel.ControlAllBollards(pUserEntity);
		m_ControlPanel.ControlAllElevators(pUserEntity);
	}

	// ---------------------------------------------------------------------
	// Additional methods for UI integration
	// ---------------------------------------------------------------------

	// Get available bollards for UI
	array<string> GetAvailableBollards()
	{
		if (!m_ControlPanel) return {};
		return m_ControlPanel.GetBollardNames();
	}

	// Get available elevators for UI
	array<string> GetAvailableElevators()
	{
		if (!m_ControlPanel) return {};
		return m_ControlPanel.GetElevatorNames();
	}

	// Control specific bollard (for UI buttons)
	void ControlSpecificBollard(string bollardName, IEntity user)
	{
		if (!m_ControlPanel) return;
		m_ControlPanel.ControlBollard(bollardName, user);
	}

	// Control specific elevator (for UI buttons)
	void ControlSpecificElevator(string elevatorName, IEntity user)
	{
		if (!m_ControlPanel) return;
		m_ControlPanel.ControlElevator(elevatorName, user);
	}

	// Get status information for UI display
	void GetStatusInfo(out array<string> statusInfo)
	{
		if (!m_ControlPanel)
		{
			statusInfo = {};
			return;
		}
		m_ControlPanel.GetStatusInfo(statusInfo);
	}
}
