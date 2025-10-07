[ComponentEditorProps(category: "GameScripted/GAZ/Sound", description: "Sound helper for bollard movement sounds")]
class GAZ_BollardSoundHelperClass : ScriptComponentClass {}

class GAZ_BollardSoundHelper : ScriptComponent
{
	[Attribute(desc: "Sound Event ID for UP movement")]  
	protected string m_sSoundEventUp = "SOUND_BOLLARD_UP";

	[Attribute(desc: "Sound Event ID for DOWN movement")]  
	protected string m_sSoundEventDown = "SOUND_BOLLARD_DOWN";

	override void OnPostInit(IEntity owner)
	{
		owner.SetFlags(EntityFlags.ACTIVE, false);
		SetEventMask(owner, EntityEvent.INIT);
	}

	override void EOnInit(IEntity owner)
	{
		if (SCR_Global.IsEditMode(owner))
			return;

		// Don't play sound on init, wait for movement trigger
	}

	// Method to play up movement sound
	void PlayUpSound()
	{
		if (m_sSoundEventUp.IsEmpty())
		{
			return;
		}

		// Use SoundComponent if available
		SoundComponent soundComponent = SoundComponent.Cast(GetOwner().FindComponent(SoundComponent));
		if (soundComponent)
		{
			soundComponent.SoundEvent(m_sSoundEventUp);
		}
	}

	// Method to play down movement sound
	void PlayDownSound()
	{
		if (m_sSoundEventDown.IsEmpty())
		{
			return;
		}

		// Use SoundComponent if available
		SoundComponent soundComponent = SoundComponent.Cast(GetOwner().FindComponent(SoundComponent));
		if (soundComponent)
		{
			soundComponent.SoundEvent(m_sSoundEventDown);
		}
	}
}
