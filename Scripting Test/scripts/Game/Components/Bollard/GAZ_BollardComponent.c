class GAZ_BollardComponentClass : ScriptComponentClass {}

[BaseContainerProps()]
class GAZ_BollardComponent : ScriptComponent
{
	// Local offsets relative to initial placement
	[Attribute("0 0 0", UIWidgets.EditBox, "Local bottom offset from base")]
	vector m_BottomLocal;

	[Attribute("0 1.2 0", UIWidgets.EditBox, "Local top offset from base")]
	vector m_TopLocal;

	[Attribute("1.5", UIWidgets.EditBox, "Raise speed (m/s)")]
	float m_SpeedUp;

	[Attribute("1.5", UIWidgets.EditBox, "Lower speed (m/s)")]
	float m_SpeedDown;

	[Attribute("0.5", UIWidgets.EditBox, "Pause at ends (s)")]
	float m_EndPause;

	[Attribute("false", desc: "Auto-toggle between up/down positions")]
	bool m_bAutoToggle;

	[Attribute("1", UIWidgets.EditBox, "Required access level (0 = no access control)", category: "Access Control")]
	int m_RequiredAccessLevel;

	[Attribute(desc: "Required access tags (leave empty for no tag requirements)", category: "Access Control")]
	ref array<string> m_RequiredAccessTags;


	protected vector m_BaseWorld;
	protected vector m_WorldBottom;
	protected vector m_WorldTop;

	[RplProp()]
	protected float m_Progress; // 0..1 along the segment
	[RplProp()]
	protected float m_Dir = 1.0;
	protected float m_Pause;

	// Sound tracking
	protected bool m_bSoundPlayedThisMovement;

	override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);
		SetEventMask(owner, EntityEvent.INIT | EntityEvent.FRAME);
	}

	override void EOnInit(IEntity owner)
	{
		m_BaseWorld  = owner.GetOrigin();
		m_WorldBottom = m_BaseWorld + m_BottomLocal;
		m_WorldTop    = m_BaseWorld + m_TopLocal;
	}

	override void EOnFrame(IEntity owner, float timeSlice)
	{
		// Only the authority should simulate; proxies just receive replicated transform
		RplComponent rpl = RplComponent.Cast(owner.FindComponent(RplComponent));
		if (rpl && rpl.IsProxy())
		{
			// For proxies, sync position from replicated progress
			SyncPositionFromProgress();
			return;
		}

		if (m_Pause > 0)
		{
			m_Pause -= timeSlice;
			return;
		}

		float pathLen = vector.Distance(m_WorldBottom, m_WorldTop);
		if (pathLen < 0.001) return;

		// Check if we just started moving and play sound
		bool currentlyMoving = (m_Progress > 0 && m_Progress < 1);
		if (currentlyMoving && !m_bSoundPlayedThisMovement)
		{
			PlayMovementSound();
		}

		float v;
		if (m_Dir > 0)
			v = m_SpeedUp;
		else
			v = m_SpeedDown;
		float delta = (v * timeSlice) / pathLen; // normalize to [0..1]
		m_Progress = Math.Clamp(m_Progress + m_Dir * delta, 0, 1);

		vector newPos = vector.Lerp(m_WorldBottom, m_WorldTop, m_Progress);
		owner.SetOrigin(newPos);
		
		// Force replication update for network sync
		if (rpl)
		{
			Replication.BumpMe();
		}

		if (m_Progress == 0 || m_Progress == 1)
		{
			if (m_bAutoToggle)
			{
				m_Dir = -m_Dir;
				m_Pause = m_EndPause;
			}
			else
			{
				// Stop at the end position
				m_Pause = m_EndPause;
			}
		}
	}

	// Cooldown tracking to prevent excessive calls
	protected float m_LastToggleTime = 0.0;
	protected float m_ToggleCooldown = 1.0; // 1 second cooldown between toggles

	// RPC wrapper so panels can toggle from clients
	void RequestToggle(IEntity user = null)
	{
		// Check cooldown to prevent excessive calls
		float currentTime = GetGame().GetWorld().GetWorldTime();
		if (currentTime - m_LastToggleTime < m_ToggleCooldown)
		{
			return; // Still in cooldown, ignore this call
		}
		
		m_LastToggleTime = currentTime;
		// Always use RPC to ensure proper network sync
		Rpc(Rpc_Server_Toggle);
	}

	// Public method to check if bollard is moving
	bool IsMoving()
	{
		return m_Pause <= 0 && (m_Progress > 0 && m_Progress < 1);
	}

	// Public method to get current position (0 = bottom, 1 = top)
	float GetPosition()
	{
		return m_Progress;
	}

	// Public method to force position
	void SetPosition(float position)
	{
		m_Progress = Math.Clamp(position, 0, 1);
		vector newPos = vector.Lerp(m_WorldBottom, m_WorldTop, m_Progress);
		GetOwner().SetOrigin(newPos);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void Rpc_Server_Toggle()
	{
		// Server-side toggle without user validation
		// Note: User validation should be handled by the control panel/action components
		DoToggle(null);
	}

	protected void DoToggle(IEntity user = null)
	{
		// Flip direction immediately and clear pause
		m_Dir = -m_Dir;
		m_Pause = 0.0;
		
		// Reset sound tracking for new movement
		m_bSoundPlayedThisMovement = false;
	}


	// Play sound effect for movement
	protected void PlayMovementSound()
	{
		// Only play sound once per movement direction
		if (m_bSoundPlayedThisMovement)
			return;

		// Use the sound helper component
		GAZ_BollardSoundHelper soundHelper = GAZ_BollardSoundHelper.Cast(GetOwner().FindComponent(GAZ_BollardSoundHelper));
		if (soundHelper)
		{
			if (m_Dir > 0)
				soundHelper.PlayUpSound();
			else
				soundHelper.PlayDownSound();
			
			m_bSoundPlayedThisMovement = true;
		}
	}

	// Validate user access to this bollard
	bool ValidateUserAccess(IEntity user)
	{
		if (!user) return false;
		
		// No access control if level is 0
		if (m_RequiredAccessLevel <= 0) return true;
		
		// Check keycard access level
		if (!GAZ_KeycardComponent.UserHasAccessLevel(user, m_RequiredAccessLevel))
			return false;
		
		// Check required tags if any
		if (m_RequiredAccessTags && m_RequiredAccessTags.Count() > 0)
		{
			GAZ_KeycardComponent card = GAZ_KeycardComponent.FindKeycardOnUser(user);
			if (!card) return false;
			
			for (int i = 0; i < m_RequiredAccessTags.Count(); i++)
			{
				if (!card.HasTag(m_RequiredAccessTags[i]))
					return false;
			}
		}
		
		return true;
	}

	// Sync the entity position based on current progress
	protected void SyncPositionFromProgress()
	{
		IEntity owner = GetOwner();
		if (!owner) return;
		
		vector newPos = vector.Lerp(m_WorldBottom, m_WorldTop, m_Progress);
		owner.SetOrigin(newPos);
	}
}