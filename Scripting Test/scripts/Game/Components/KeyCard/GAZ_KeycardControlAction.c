[BaseContainerProps()]
class GAZ_KeycardControlAction : SCR_ScriptedUserAction
{
	// Names of target entities in the World (set these in the editor)
	[Attribute("", UIWidgets.EditBox, "Entity Name of the Elevator root (optional)", category: "Link")]
	string m_ElevatorName;

	[Attribute("", UIWidgets.EditBox, "Entity Name of the Bollard root (optional)", category: "Link")]
	string m_BollardName;

	// Keycard requirement
	[Attribute("1", UIWidgets.EditBox, "Required keycard level", category: "Access")]
	int m_RequiredLevel;

	// --- UI label
	override bool GetActionNameScript(out string outName)
	{
		outName = "Use Control Panel";
		return true;
	}

	// Show prompt only to players who actually have the card
	override bool CanBeShownScript(IEntity user)
	{
		return GAZ_AccessTagComponent.UserHasAccess(user, m_RequiredLevel);
	}

	// Also block performing (extra safety)
	override bool CanBePerformedScript(IEntity user)
	{
		if (!GAZ_AccessTagComponent.UserHasAccess(user, m_RequiredLevel))
			return false;

		return (ResolveLinked(m_ElevatorName) || ResolveLinked(m_BollardName));
	}

	// Do the thing
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		if (!pUserEntity)
		{
			Print("[GAZ_KeycardControl] PerformAction called with null user");
			return;
		}

		Print(string.Format("[GAZ_KeycardControl] User %1 activated control panel", pUserEntity.GetName()));

		// Elevator support removed - bollard system works independently
		// If you want elevator support, ensure GAZ_ElevatorComponent is properly compiled

		IEntity bollEnt = ResolveLinked(m_BollardName);
		if (bollEnt)
		{
			GAZ_BollardComponent boll = GAZ_BollardComponent.Cast(bollEnt.FindComponent(GAZ_BollardComponent));
			if (boll) 
			{
				boll.RequestToggle(pUserEntity);
				Print(string.Format("[GAZ_KeycardControl] Toggled bollard: %1", m_BollardName));
			}
			else
			{
				Print(string.Format("[GAZ_KeycardControl] Bollard entity '%1' found but no GAZ_BollardComponent", m_BollardName));
			}
		}
	}

	protected IEntity ResolveLinked(string name)
	{
		if (name == "") return null;
		World w = GetGame().GetWorld();
		if (!w) return null;
		return w.FindEntityByName(name);
	}
}