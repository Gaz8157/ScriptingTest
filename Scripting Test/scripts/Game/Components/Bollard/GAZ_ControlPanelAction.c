class GAZ_ControlPanelActionClass : ScriptComponentClass {}

[ComponentEditorProps(category: "GameScripted/GAZ/Access", description: "Control panel action for bollards")]
class GAZ_ControlPanelAction : ScriptComponent
{
	override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);
		SetEventMask(owner, EntityEvent.INIT);
	}

	override void EOnInit(IEntity owner)
	{
		// Control panel initialized
	}

	// Public method to perform the control action
	void PerformAction(IEntity user)
	{
		if (!user)
		{
			return;
		}
		
		// Find the multi-bollard action component and use it
		GAZ_MultiBollardAction multiBollard = GAZ_MultiBollardAction.Cast(GetOwner().FindComponent(GAZ_MultiBollardAction));
		if (multiBollard)
		{
			multiBollard.ControlBollards(user);
		}
	}
}

