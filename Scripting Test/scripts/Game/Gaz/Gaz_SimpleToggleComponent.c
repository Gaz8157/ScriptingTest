// scripts/Game/Gaz/GAZ_SimpleToggleComponent.c
class GAZ_SimpleToggleComponentClass : ScriptComponentClass {}

[ComponentEditorProps(category: "Gaz/Examples", description: "Blink or interactively toggle a light; server authoritative.")]
class GAZ_SimpleToggleComponent : ScriptComponent
{
	[Attribute(defvalue: "false", uiwidget: UIWidgets.CheckBox, desc: "Start toggled on?")]
	bool m_StartOn;

	[Attribute(defvalue: "1.0", uiwidget: UIWidgets.Slider, params: "0,10,0.1", desc: "Auto toggle period (sec). 0 = off")]
	float m_Period;

	protected IEntity m_Owner;
	protected float m_Accum;
	protected bool m_State;
	protected LightEntity m_Light;

	override void OnPostInit(IEntity owner)
	{
		m_Owner = owner;
		SetEventMask(owner, EntityEvent.FRAME);
		m_State = m_StartOn;

		m_Light = FindLightInHierarchy(m_Owner);
		if (m_Light) m_Light.SetEnabled(m_State);
	}

	// IMPORTANT: name MUST be exactly "timeSlice" (case sensitive)
	override void EOnFrame(IEntity owner, float timeSlice)
	{
		if (!Replication.IsServer()) return;
		if (m_Period <= 0) return;

		m_Accum += timeSlice;
		if (m_Accum >= m_Period)
		{
			m_Accum = 0;
			ApplyToggleAndBroadcast();
		}
	}

	// Public entrypoint for actions/other scripts
	void RequestToggle()
	{
		if (Replication.IsServer()) ApplyToggleAndBroadcast();
		else Rpc(Rpc_Server_RequestToggle);
	}

	// --- RPCs ---
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void Rpc_Server_RequestToggle()
	{
		ApplyToggleAndBroadcast();
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Broadcast)]
	protected void Rpc_Clients_Apply(bool on)
	{
		m_State = on;
		if (m_Light) m_Light.SetEnabled(on);
	}

	// --- internals ---
	protected void ApplyToggleAndBroadcast()
	{
		m_State = !m_State;
		if (m_Light) m_Light.SetEnabled(m_State);
		Rpc(Rpc_Clients_Apply, m_State);
	}

	protected LightEntity FindLightInHierarchy(IEntity root)
	{
		LightEntity l = LightEntity.Cast(root);
		if (l) return l;

		IEntity child = root.GetChildren();
		while (child)
		{
			l = FindLightInHierarchy(child);
			if (l) return l;
			child = child.GetSibling();
		}
		return null;
	}
}
