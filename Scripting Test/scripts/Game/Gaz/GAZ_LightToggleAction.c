// scripts/Game/Gaz/GAZ_LightToggleAction.c
class GAZ_LightToggleAction : ScriptedUserAction
{
	override bool GetActionNameScript(out string outName)
	{
		outName = "Toggle Light";
		return true; // tell the engine to use our custom name
	}

	override bool CanBeShownScript(IEntity user)
	{
		return GetToggleComp() != null;
	}

	override bool CanBePerformedScript(IEntity user)
	{
		return GetToggleComp() != null;
	}

	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		GAZ_SimpleToggleComponent comp = GetToggleComp();
		if (comp) comp.RequestToggle(); // server-authoritative path handled by the component
	}

	protected GAZ_SimpleToggleComponent GetToggleComp()
	{
		IEntity owner = GetOwner();
		if (!owner) return null;
		return GAZ_SimpleToggleComponent.Cast(owner.FindComponent(GAZ_SimpleToggleComponent));
	}
}
